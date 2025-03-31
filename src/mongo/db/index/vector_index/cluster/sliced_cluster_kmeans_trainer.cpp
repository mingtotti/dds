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

#include "mongo/db/index/vector_index/cluster/sliced_cluster_kmeans_trainer.h"
#include "mongo/logv2/log.h"

namespace mongo {
namespace vector_index {

void SlicedClusterKMeansTrainTaskResult::merge(const ClusterTrainTaskResult& result) {
    const SlicedClusterKMeansTrainTaskResult& kmeansResult =
        dynamic_cast<const SlicedClusterKMeansTrainTaskResult&>(result);
    for (size_t i = 0; i < _counts.getRows(); ++i) {
        uint64_t* count = _counts.getRowAs<uint64_t>(i);
        const uint64_t* otherCount = kmeansResult._counts.getRowAs<uint64_t>(i);
        for (size_t j = 0; j < _counts.getCols(); ++j) {
            count[j] += otherCount[j];
        }
    }
    for (size_t i = 0; i < _adjusts.getRows(); ++i) {
        double* adjust = _adjusts.getRowAs<double>(i);
        const double* otherAdjust = kmeansResult._adjusts.getRowAs<double>(i);
        for (size_t j = 0; j < _adjusts.getCols(); ++j) {
            adjust[j] += otherAdjust[j];
        }
    }
}

void SlicedClusterKMeansTrainer::_endTrainImpl() {
    ClusterKMeansTrainerStatus status;
    for (size_t i = 0; i < _clusters.size(); ++i) {
        auto& cluster = _clusters[i];
        if (cluster->isReady()) {
            ++status._sliceReady;
            continue;
        }
        auto countVec = _result.getCounts().getRowAsVector(i);
        for (size_t j = 0; j < cluster->getNumClusters(); ++j) {
            uint64_t count = countVec.getScalarAs<uint64_t>(j);
            if (count > 0) {
                DenseVectorView nextCentroid = _nextCentroids.getRowAsVector(j);
                const double* adjust =
                    _slicer.getSlice(
                        i,
                        _result.getAdjusts().getRowAsVector(j)
                    ).getDataAs<double>();
                auto nextCentSlice = _slicer.getSlice(
                    i,
                    _nextCentroids.getRowAsVector(j)
                );
                switch (nextCentroid.getType()) {
                    case ScalarType::kFloat:
                        for (size_t k = 0; k < cluster->getDim(); ++k) {
                            nextCentSlice.setScalarAs<float>(k, static_cast<float>(adjust[k] / count));
                        }
                        break;
                    case ScalarType::kInt8:
                        for (size_t k = 0; k < cluster->getDim(); ++k) {
                            double value = std::round(adjust[k] / count);
                            if (value > 127.0) {
                                value = 127.0;
                            } else if (value < -127.0) {
                                value = -127.0;
                            }
                            nextCentSlice.setScalarAs<int8_t>(k, static_cast<int8_t>(value));
                        }
                        break;
                    default:
                        MONGO_UNIMPLEMENTED
                        break;
                }
            } else {
                _slicer.getSlice(
                    i,
                    _nextCentroids.getRowAsVector(j)
                ).copyRawData(cluster->getCentroidRawData(j));
            }
        }
        double maxDist = 0.0;
        double totalDist = 0.0;
        for (size_t j = 0; j < cluster->getNumClusters(); ++j) {
            auto nextCentSlice = _slicer.getSlice(i, _nextCentroids.getRowAsVector(j));
            float dist = cluster->getSpace()->calculateSimilarity(
                cluster->getCentroid(j),
                nextCentSlice
            );
            cluster->setCentroid(j, nextCentSlice);
            if (dist > maxDist) {
                maxDist = dist;
            }
            totalDist += dist;
        }
        if (maxDist < _options._maxDistThreshold ||
            totalDist < _options._totalDistThreshold) {
            cluster->setReady(true);
            ++status._sliceReady;
            ++_readyCount;
        }
        if (maxDist > status._maxDist) {
            status._maxDist = maxDist;
        }
        status._totalDist += totalDist;
    }

    status._loop = _statusHistory.size();
    _statusHistory.push_back(status);
    LOGV2_INFO(7000098,
                "End loop training",
                "trainTask"_attr = _options._name,
                "loop"_attr = status._loop,
                "maxDist"_attr = status._maxDist,
                "totalDist"_attr = status._totalDist,
                "ready"_attr = status._sliceReady);
}

void SlicedClusterKMeansTrainer::_trainImpl(
    const DenseVectorView& vec,
    ClusterTrainTaskResult& result
) {
    SlicedClusterKMeansTrainTaskResult& kmeansResult =
            dynamic_cast<SlicedClusterKMeansTrainTaskResult&>(result);
    for (size_t i = 0; i < _clusters.size(); ++i) {
        auto& clusterPtr = _clusters[i];
        if (clusterPtr->isReady()) {
            continue;
        }
        DenseVectorView newVec = _slicer.getSlice(i, vec);
        auto [nearest, dist] = clusterPtr->getNearest(newVec);
        DenseVectorView adjustVec = _slicer.getSlice(i, kmeansResult.getAdjusts().getRowAsVector(nearest));
        switch (newVec.getType()) {
            case ScalarType::kFloat:
                for (size_t j = 0; j < clusterPtr->getDim(); ++j) {
                    adjustVec.getScalarAsRef<double>(j) += newVec.getScalarAs<float>(j);
                }
                break;
            case ScalarType::kInt8:
                for (size_t j = 0; j < clusterPtr->getDim(); ++j) {
                    adjustVec.getScalarAsRef<double>(j) += newVec.getScalarAs<int8_t>(j);
                }
                break;
            default:
                MONGO_UNIMPLEMENTED
                break;
        }
        ++(kmeansResult.getCounts().getRowAsVector(i).getScalarAsRef<uint64_t>(nearest));
    }
}

std::unique_ptr<SlicedClusterKMeansTrainTask> SlicedClusterKMeansTrainer::_createTask() {
    return std::make_unique<SlicedClusterKMeansTrainTask>(
        _clusters[0]->getType(),
        _centroids,
        _options._maxBatchSize,
        _dimensions,
        _clusters.size()
    );
}

void SlicedClusterKMeansTrainer::_advanceCentroids() {
    for (size_t i = 0; i < _clusters.size(); ++i) {
        auto& clusterPtr = _clusters[i];
        if (clusterPtr->isReady()) {
            continue;
        }
        for (size_t j = 0; j < clusterPtr->getNumClusters(); ++j) {
            DenseVectorView vec = _nextCentroids.getRowAsVector(j);
            DenseVectorView newVec = _slicer.getSlice(i, vec);
            clusterPtr->setCentroid(j, newVec);
        }
    }
}

} // namespace vector_index
} // namespace mongo