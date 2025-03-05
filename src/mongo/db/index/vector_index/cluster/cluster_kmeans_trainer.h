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
#include "mongo/db/index/vector_index/cluster/cluster_trainer.h"

namespace mongo {
namespace vector_index {

class ClusterKMeansTrainerOptions : public ClusterTrainerOptions {
public:
    ClusterKMeansTrainerOptions() = default;

    int _maxLoop = 25;
    double _maxDistThreshold = 0.0001;
    double _totalDistThreshold = 0.0005;
};

class ClusterKMeansTrainerStatus {
public:
    int _loop = 0;
    double _maxDist = 0.0;
    double _totalDist = 0.0;
    size_t _sliceReady = 0;
};

class ClusterKMeansTrainTaskResult : public ClusterTrainTaskResult {
public:
    ClusterKMeansTrainTaskResult(size_t centroids, size_t dimensions)
    : _counts(ScalarType::kUint64, centroids),
      _adjusts(ScalarType::kDouble, centroids, dimensions) {
        _counts.resetZero();
        _adjusts.resetZero();
    }

    virtual ~ClusterKMeansTrainTaskResult() = default;

    virtual void merge(const ClusterTrainTaskResult& result) override;

    virtual void reset() override {
        _counts.resetZero();
        _adjusts.resetZero();
    }

    DenseVector& getCounts() {
        return _counts;
    }

    const DenseVector& getCounts() const {
        return _counts;
    }

    Matrix& getAdjusts() {
        return _adjusts;
    }

    const Matrix& getAdjusts() const {
        return _adjusts;
    }

protected:
    DenseVector _counts;
    Matrix _adjusts;
};

class ClusterKMeansTrainTask : public ClusterTrainTask {
public:
    ClusterKMeansTrainTask(
        ScalarType type,
        size_t centroids,
        size_t batch,
        size_t dimensions
    ) : ClusterTrainTask(type, batch, dimensions, _result),
        _result(centroids, dimensions) {
    }

    virtual ~ClusterKMeansTrainTask() = default;

protected:
    ClusterKMeansTrainTaskResult _result;
};

class ClusterKMeansTrainerBase {
public:
    ClusterKMeansTrainerBase(
        ClusterKMeansTrainerOptions options,
        ScalarType type,
        size_t centroids,
        size_t dimensions
    ) : _options(options),
        _nextCentroids(type, centroids, dimensions) {
    }

    virtual ~ClusterKMeansTrainerBase() = default;

    ClusterKMeansTrainerStatus getCurrentStatus() const {
        return _statusHistory.back();
    }

protected:
    ClusterKMeansTrainerOptions _options;
    Matrix _nextCentroids;
    std::vector<ClusterKMeansTrainerStatus> _statusHistory;
};

class ClusterKMeansTrainer :
    public ClusterKMeansTrainerBase,
    public ClusterTrainerInterface<ClusterKMeansTrainTask> {
    typedef ClusterKMeansTrainerBase BASE;
    typedef ClusterTrainerInterface<ClusterKMeansTrainTask> INTERFACE;
public:
    ClusterKMeansTrainer(
        Cluster& cluster,
        ClusterKMeansTrainerOptions options
    ) : BASE(
            options,
            cluster.getType(),
            cluster.getNumClusters(),
            cluster.getDim()
        ),
        INTERFACE(_result, options),
        _cluster(cluster),
        _space(*cluster.getSpace()),
        _result(cluster.getNumClusters(), cluster.getDim()) {
    }

    virtual ~ClusterKMeansTrainer() {
        // avoid pure virtual function call
        INTERFACE::_stopPool();
    }

protected:
    virtual bool _canEndLoopImpl() override {
        const ClusterKMeansTrainerStatus& status = _statusHistory.back();
        return status._maxDist < _options._maxDistThreshold ||
               status._totalDist < _options._totalDistThreshold ||
               status._loop > _options._maxLoop;
    }

    virtual void _continueLoopImpl() override {
        _cluster.setCentroids(_nextCentroids);
    }

    virtual void _endLoopImpl() override {
        _cluster.setCentroids(_nextCentroids);
    }

    virtual void _startTrainImpl() override {
        _result.reset();
        _nextCentroids.resetZero();
    }

    virtual void _endTrainImpl() override;

    virtual void _trainImpl(
        const DenseVectorView& vec,
        ClusterTrainTaskResult& result
    ) override;

    virtual std::unique_ptr<ClusterKMeansTrainTask> _createTask() override;

protected:
    Cluster& _cluster;
    SpaceInterface& _space;
    ClusterKMeansTrainTaskResult _result;
};

} // namespace vector_index
} // namespace mongo