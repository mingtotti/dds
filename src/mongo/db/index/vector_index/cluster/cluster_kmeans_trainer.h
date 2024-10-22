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
};

class ClusterKMeansTrainTaskResult : public ClusterTrainTaskResult {
public:
    ClusterKMeansTrainTaskResult(size_t numClusters, size_t dim)
    : _counts(ScalarType::kUint64, numClusters),
      _adjusts(ScalarType::kDouble, numClusters, dim) {
        _counts.resetZero();
        _adjusts.resetZero();
    }

    virtual ~ClusterKMeansTrainTaskResult() = default;

    virtual void merge(const ClusterTrainTaskResult& result) override {
        const ClusterKMeansTrainTaskResult& kmeansResult = dynamic_cast<const ClusterKMeansTrainTaskResult&>(result);
        for (size_t i = 0; i < _counts.getDim(); ++i) {
            _counts.getScalarAsRef<uint64_t>(i) += kmeansResult._counts.getScalarAs<uint64_t>(i);
            double* adjust = _adjusts.getRowAs<double>(i);
            const double* otherAdjust = kmeansResult._adjusts.getRowAs<double>(i);
            for (size_t j = 0; j < _adjusts.getCols(); ++j) {
                adjust[j] += otherAdjust[j];
            }
        }
    }

    virtual void reset() override {
        _counts.resetZero();
        _adjusts.resetZero();
    }

    Vector& getCounts() {
        return _counts;
    }

    const Vector& getCounts() const {
        return _counts;
    }

    Matrix& getAdjusts() {
        return _adjusts;
    }

    const Matrix& getAdjusts() const {
        return _adjusts;
    }

protected:
    Vector _counts;
    Matrix _adjusts;
};

class ClusterKMeansTrainTask : public ClusterTrainTask {
public:
    ClusterKMeansTrainTask(
        ScalarType type,
        size_t clusterNum,
        size_t batch,
        size_t dim
    ) : ClusterTrainTask(type, batch, dim, _result),
        _result(clusterNum, dim) {
    }

    virtual ~ClusterKMeansTrainTask() = default;

protected:
    ClusterKMeansTrainTaskResult _result;
};

class ClusterKMeansTrainer : public ClusterTrainerInterface<ClusterKMeansTrainTask> {
    typedef ClusterTrainerInterface<ClusterKMeansTrainTask> BASE;
    using BASE::_cluster;
    using BASE::_space;
public:
    ClusterKMeansTrainer(
        Cluster& cluster,
        ClusterKMeansTrainerOptions options
    ) : BASE(cluster, _result, options),
        _options(options),
        _result(cluster.getNumClusters(), cluster.getDim()),
        _nextCentroids(cluster.getType(), cluster.getNumClusters(), cluster.getDim()) {
    }

    virtual ~ClusterKMeansTrainer() {
        // avoid pure virtual function call
        BASE::_stopPool();
    }

    ClusterKMeansTrainerStatus getCurrentStatus() const {
        return _statusHistory.back();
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

    virtual void _endTrainImpl() override {
        for (size_t i = 0; i < _cluster.getNumClusters(); ++i) {
            uint64_t count = _result.getCounts().getScalarAs<uint64_t>(i);
            if (count > 0) {
                VectorView nextCentroid = _nextCentroids.getRowAsVector(i);
                const double* adjust = _result.getAdjusts().getRowAs<double>(i);
                switch (nextCentroid.getType()) {
                    case ScalarType::kFloat:
                        for (size_t j = 0; j < _cluster.getDim(); ++j) {
                            nextCentroid.setScalarAs<float>(j, static_cast<float>(adjust[j] / count));
                        }
                        break;
                    case ScalarType::kInt8:
                        for (size_t j = 0; j < _cluster.getDim(); ++j) {
                            double value = std::round(adjust[j] / count);
                            if (value > 127.0) {
                                value = 127.0;
                            } else if (value < -127.0) {
                                value = -127.0;
                            }
                            nextCentroid.setScalarAs<int8_t>(j, static_cast<int8_t>(value));
                        }
                        break;
                    default:
                        MONGO_UNIMPLEMENTED
                        break;
                }
            } else {
                _nextCentroids.setRawRow(i, _cluster.getCentroidRawData(i));
            }
        }

        ClusterKMeansTrainerStatus status;
        for (size_t i = 0; i < _cluster.getNumClusters(); ++i) {
            float dist = _space.calcDist(
                _cluster.getCentroidRawData(i),
                _nextCentroids.getRawRow(i)
            );
            if (dist > status._maxDist) {
                status._maxDist = dist;
            }
            status._totalDist += dist;
        }
        status._loop = _statusHistory.size();
        _statusHistory.push_back(status);
    }

    virtual void _trainImpl(
        const VectorView& vec,
        ClusterTrainTaskResult& result
    ) override {
        ClusterKMeansTrainTaskResult& kmeansResult =
                dynamic_cast<ClusterKMeansTrainTaskResult&>(result);
        auto [nearest, dist] = _cluster.getNearest(vec);
        double* adjust = kmeansResult.getAdjusts().getRowAs<double>(nearest);
        switch (vec.getType()) {
            case ScalarType::kFloat:
                for (size_t i = 0; i < _cluster.getDim(); ++i) {
                    adjust[i] += vec.getScalarAs<float>(i);
                }
                break;
            case ScalarType::kInt8:
                for (size_t i = 0; i < _cluster.getDim(); ++i) {
                    adjust[i] += vec.getScalarAs<int8_t>(i);
                }
                break;
            default:
                MONGO_UNIMPLEMENTED
                break;
        }
        ++(kmeansResult.getCounts().getScalarAsRef<uint64_t>(nearest));
    }

    virtual std::unique_ptr<ClusterKMeansTrainTask> _createTask() override {
        return std::make_unique<ClusterKMeansTrainTask>(
            _cluster.getType(),
            _cluster.getNumClusters(),
            _options._maxBatchSize,
            _cluster.getDim()
        );
    }

protected:
    ClusterKMeansTrainerOptions _options;
    ClusterKMeansTrainTaskResult _result;
    Matrix _nextCentroids;
    std::vector<ClusterKMeansTrainerStatus> _statusHistory;
};

} // namespace vector_index
} // namespace mongo