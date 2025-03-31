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

#define MONGO_LOGV2_DEFAULT_COMPONENT ::mongo::logv2::LogComponent::kVectorIndex

#include "mongo/db/index/vector_index/cluster/cluster_kmeans_trainer.h"
#include "mongo/logv2/log.h"

namespace mongo {
namespace vector_index {

void ClusterKMeansTrainTaskResult::merge(const ClusterTrainTaskResult& result) {
    const ClusterKMeansTrainTaskResult& kmeansResult =
        dynamic_cast<const ClusterKMeansTrainTaskResult&>(result);
    for (size_t i = 0; i < _counts.getDim(); ++i) {
        _counts.getScalarAsRef<uint64_t>(i) += kmeansResult._counts.getScalarAs<uint64_t>(i);
        double* adjust = _adjusts.getRowAs<double>(i);
        const double* otherAdjust = kmeansResult._adjusts.getRowAs<double>(i);
        for (size_t j = 0; j < _adjusts.getCols(); ++j) {
            adjust[j] += otherAdjust[j];
        }
    }
}

void ClusterKMeansTrainer::_endTrainImpl() {
    for (size_t i = 0; i < _cluster.getNumClusters(); ++i) {
        uint64_t count = _result.getCounts().getScalarAs<uint64_t>(i);
        if (count > 0) {
            DenseVectorView nextCentroid = _nextCentroids.getRowAsVector(i);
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
        float dist = _space.calculateSimilarity(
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
    LOGV2_INFO(7000073,
                "End loop training",
                "trainTask"_attr = _options._name,
                "loop"_attr = status._loop,
                "maxDist"_attr = status._maxDist,
                "totalDist"_attr = status._totalDist);
}

void ClusterKMeansTrainer::_trainImpl(
    const DenseVectorView& vec,
    ClusterTrainTaskResult& result
) {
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

std::unique_ptr<ClusterKMeansTrainTask> ClusterKMeansTrainer::_createTask() {
    return std::make_unique<ClusterKMeansTrainTask>(
        _cluster.getType(),
        _cluster.getNumClusters(),
        _options._maxBatchSize,
        _cluster.getDim()
    );
}

} // namespace vector_index
} // namespace mongo