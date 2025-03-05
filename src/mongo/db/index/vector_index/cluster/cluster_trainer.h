/**
 *    Copyright (C) 2023-present SequoaDB, Inc.
 *
 *    This program is free software: you can redistribute it and/or modify
 *    it under the terms of the Server Side Public License, version 1,
 *    as published by SequoaDB, Inc.
 *
 *    This program is distributed in the hope that it will be useful,
 *    but WITHOUT ANY WARRANTY; without even the implied warranty of
 *    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *    Server Side Public License for more details.
 *
 *    You should have received a copy of the Server Side Public License
 *    along with this program. If not, see
 *    <http://www.mongodb.com/licensing/server-side-public-license>.
 *
 *    As a special exception, the copyright holders give permission to link the
 *    code of portions of this program with the OpenSSL library under certain
 *    conditions as described in each individual source file and distribute
 *    linked combinations including the program with the OpenSSL library. You
 *    must comply with the Server Side Public License in all respects for
 *    all of the code used other than as permitted herein. If you modify file(s)
 *    with this exception, you may extend this exception to your version of the
 *    file(s), but you are not obligated to do so. If you do not wish to do so,
 *    delete this exception statement from your version. If you delete this
 *    exception statement from all source files in the program, then also delete
 *    it in the license file.
 */

#pragma once

#include "mongo/db/index/vector_index/cluster/cluster.h"
#include "mongo/db/index/vector_index/vector_index_trainer.h"

#include "mongo/db/client.h"
#include "mongo/util/concurrency/thread_pool.h"

namespace mongo {
namespace vector_index {

class ClusterTrainerOptions {
public:
    ClusterTrainerOptions() = default;

    int _maxThreads = 1;
    int _maxBatchSize = 1000;
    std::string _name;
};

class ClusterTrainTaskResult {
public:
    ClusterTrainTaskResult() = default;

    virtual ~ClusterTrainTaskResult() = default;

    virtual void merge(const ClusterTrainTaskResult& result) = 0;
    virtual void reset() = 0;
};

class ClusterTrainTask {
public:
    ClusterTrainTask(
        ScalarType type,
        size_t batch,
        size_t dim,
        ClusterTrainTaskResult& result
    ) : _numData(0),
        _datas(type, batch, dim),
        _result(result) {
    }

    ~ClusterTrainTask() = default;

    bool isReady() const {
        return _datas.getRows() <= _numData;
    }

    bool hasData() const {
        return _numData > 0;
    }

    void addData(const DenseVectorView& vec) {
        _datas.setRowAsVector(_numData, vec);
        ++_numData;
    }

    void reset() {
        _numData = 0;
        _result.reset();
    }

    Matrix& getDatas() {
        return _datas;
    }

    ClusterTrainTaskResult& getResult() {
        return _result;
    }

    size_t getNumData() const {
        return _numData;
    }

protected:
    size_t _numData = 0;
    Matrix _datas;
    ClusterTrainTaskResult& _result;
};

template<typename TASK>
class ClusterTrainerInterface {
public:
    ClusterTrainerInterface(
        ClusterTrainTaskResult& result,
        const ClusterTrainerOptions& options
    ) : _result(result),
        _onGoingTasks(0),
        _threadPool(_getThreadPoolOptions(options._maxThreads)) {
    }

    virtual ~ClusterTrainerInterface() {
        dassert(!_threadPoolStarted);
        _stopPool();
    }

    bool canEndLoop() {
        return _canEndLoopImpl();
    }

    void continueLoop() {
        _continueLoopImpl();
    }

    void endLoop() {
        _stopPool();
        _endLoopImpl();
    }

    void startTrain() {
        _startPool();
        _startTrainImpl();
    }

    void endTrain() {
        if (_task && _task->hasData()) {
            _trainTaskParallel(_task);
        }
        _waitPool();
        _endTrainImpl();
    }

    void train(const DenseVectorView& vec) {
        _waitPool();
        _trainImpl(vec, _result);
    }

    void trainParallel(const DenseVectorView& vec) {
        _startPool();
        if (!_task) {
            _task = _createTask();
            uassert(ErrorCodes::InternalError, "failed to create task", _task);
        }
        _task->addData(vec);
        if (_task->isReady()) {
            _trainTaskParallel(_task);
        }
    }

    void trainLoop(
        std::unique_ptr<TrainContext>& trainContext,
        const ClusterTrainerOptions& options
    ) {
        while (true) {
            trainContext->getOpCtx()->checkForInterrupt();
            startTrain();
            {
                int count = 0;
                auto cursor = trainContext->createCursor();
                while (auto record = cursor->getNext()) {
                    // check interrupt
                    ++count;
                    if (count % options._maxBatchSize == 0) {
                        trainContext->getOpCtx()->checkForInterrupt();
                        count = 0;
                    }
                    trainParallel(record->getData());
                }
            }
            endTrain();
            if (canEndLoop()) {
                endLoop();
                break;
            }
            continueLoop();
        }
    }

protected:
    virtual bool _canEndLoopImpl() = 0;
    virtual void _continueLoopImpl() = 0;
    virtual void _endLoopImpl() = 0;

    virtual void _startTrainImpl() = 0;
    virtual void _endTrainImpl() = 0;
    virtual void _trainImpl(
        const DenseVectorView& vec,
        ClusterTrainTaskResult& result
    ) = 0;

    virtual std::unique_ptr<TASK> _createTask() = 0;

    void _trainTaskParallel(std::unique_ptr<TASK>& task) {
        if (_threadPoolStarted &&
            (size_t)(_onGoingTasks.load()) < _threadPool.getStats().options.maxThreads) {
            ++_onGoingTasks;
            _threadPool.schedule([
                this,
                task = std::move(task)
            ](Status status) mutable {
                _trainTask(task);
                --_onGoingTasks;
            });
        } else {
            _trainTask(task);
            task->reset();
        }
    }

    void _trainTask(std::unique_ptr<TASK>& task) {
        for (size_t i = 0; i < task->getNumData(); ++i) {
            _trainImpl(task->getDatas().getRowAsVector(i), task->getResult());
        }
        std::unique_lock<std::mutex> lock(_mutex);
        _result.merge(task->getResult());
    }

    void _waitPool() {
        static const int kWaitJobSec = 1;
        if (_threadPoolStarted) {
            while (_onGoingTasks > 0) {
                _threadPool.waitForIdle(kWaitJobSec);
            }
        }
    }

    void _startPool() {
        if (!_threadPoolStarted) {
            _threadPool.startup();
            _threadPoolStarted = true;
        }
    }

    void _stopPool() {
        if (_threadPoolStarted) {
            _threadPool.shutdown();
            _threadPool.join();
            _threadPoolStarted = false;
        }
    }

    ThreadPool::Options _getThreadPoolOptions(int maxThreads) {
        ThreadPool::Options options;
        options.poolName = "VectorIndexClustering";
        options.maxThreads = maxThreads;
        options.onCreateThread = [](const std::string& threadName) {
            Client::initThread(threadName.c_str());
        };
        return options;
    }

protected:
    std::mutex _mutex;
    std::unique_ptr<TASK> _task;
    ClusterTrainTaskResult& _result;
    bool _threadPoolStarted = false;
    std::atomic<int32_t> _onGoingTasks;
    ThreadPool _threadPool;
};

} // namespace vector_index
} // namespace mongo