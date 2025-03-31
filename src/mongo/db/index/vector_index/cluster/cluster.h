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

#include "mongo/base/error_codes.h"
#include "mongo/db/index/vector_index/space/space.h"
#include "mongo/db/index/vector_index/util/vector.h"
#include "mongo/db/index/vector_index/util/matrix.h"
#include "mongo/util/assert_util.h"
#include "mongo/util/histogram.h"
#include <memory>
#include <mutex>
#include <shared_mutex>

namespace mongo {
namespace vector_index {

struct ClusterStats {
    ClusterStats() = default;
    uint64_t numPoints = 0;
};

struct ClusterVersionedStats {
    ClusterVersionedStats() = default;
    std::atomic<uint64_t> numPoints = 0;

    // version for stats
    uint32_t savedVersion = 0;
    std::atomic<uint32_t> version = 0;
};

struct ClusterInitContext {
    size_t initedCentroids = 0;
};

class Cluster {
public:
    Cluster(
        SpaceInterface* space,
        size_t numClusters,
        bool needStats
    ) : _space(space),
        _numClusters(numClusters),
        _quantized(true),
        _centroids(space->getType(), numClusters, space->getDim()),
        _isReady(false) {
        if (needStats) {
            _stats = std::make_unique<ClusterVersionedStats[]>(_numClusters);
            uassert(ErrorCodes::InternalError, "Failed to allocate cluster stats", _stats);
        }
    }

    Cluster(
        VectorSimilarityEnum similarity,
        size_t dimemsion,
        size_t numClusters,
        VectorHardwareSupport support,
        bool needStats
    ) : _space(nullptr),
        _numClusters(numClusters),
        _quantized(false),
        _centroids(ScalarType::kFloat, numClusters, dimemsion),
        _isReady(false) {
        _onwedSpace = SpaceFactory::createSpaceF32(
            similarity,
            dimemsion,
            support
        );
        uassert(ErrorCodes::InternalError, "Failed to create similarity space", _onwedSpace);
        _space = _onwedSpace.get();
        if (needStats) {
            _stats = std::make_unique<ClusterVersionedStats[]>(_numClusters);
            uassert(ErrorCodes::InternalError, "Failed to allocate cluster stats", _stats);
        }
    }

    ~Cluster() = default;

    ScalarType getType() const {
        return _space->getType();
    }

    size_t getNumClusters() const {
        return _numClusters;
    }

    bool isQuantized() const {
        return _quantized;
    }

    size_t getDim() const {
        return _space->getDim();
    }

    size_t getCentroidSize() const {
        return _space->getDataSize();
    }

    SpaceInterface* getSpace() {
        return _space;
    }

    bool isReady() const {
        return _isReady;
    }

    void setReady(bool ready) {
        _isReady = ready;
    }

    void* getCentroidRawData(size_t index) {
        return _centroids.getRawRow(index);
    }

    DenseVectorView getCentroid(size_t index) {
        return _centroids.getRowAsVector(index);
    }

    void setCentroidRawData(size_t index, const void* centroid) {
        _centroids.setRawRow(index, centroid);
    }

    void setCentroid(size_t index, const DenseVectorView& vector) {
        _centroids.setRowAsVector(index, vector);
    }

    void reset(size_t numClusters) {
        _centroids.reset(numClusters, _space->getDim());
        if (_stats) {
            if (numClusters != _numClusters) {
                auto newStats = std::make_unique<ClusterVersionedStats[]>(numClusters);
                uassert(ErrorCodes::InternalError, "Failed to allocate cluster stats", newStats);
                _stats = std::move(newStats);
            } else {
                for (size_t i = 0; i < numClusters; ++i) {
                    _stats[i].numPoints.store(0);
                    ++_stats[i].version;
                }
            }
        }
        _numClusters = numClusters;
        _isReady = false;
    }

    void setCentroids(const Matrix& centroids) {
        _centroids.copy(centroids);
    }

    std::pair<int32_t, float> getNearest(const DenseVectorView& vec) {
        dassert(vec.getType() == _space->getType());
        dassert(vec.getDim() == _space->getDim());
        int32_t nearest = 0;
        float minDist = _space->calculateSimilarity(vec.getRawData(), _centroids.getRawRow(0));
        for (size_t i = 1; i < _numClusters; ++i) {
            float dist = _space->calculateSimilarity(vec.getRawData(), _centroids.getRawRow(i));
            if (dist < minDist) {
                minDist = dist;
                nearest = (int32_t)i;
            }
        }
        return std::make_pair(nearest, minDist);
    }

    std::vector<std::pair<int32_t, float>> getClustersByDist(const DenseVectorView& vec) {
        dassert(vec.getType() == _space->getType());
        dassert(vec.getDim() == _space->getDim());
        std::vector<std::pair<int32_t, float>> result;
        result.reserve(_numClusters);
        for (size_t i = 0; i < _numClusters; ++i) {
            float dist = _space->calculateSimilarity(vec.getRawData(), _centroids.getRawRow(i));
            result.push_back(std::make_pair((int32_t)i, dist));
        }
        std::sort(result.begin(), result.end(), [](const std::pair<size_t, float>& a, const std::pair<size_t, float>& b) {
            return a.second < b.second;
        });
        return result;
    }

    void shrinkNumClusters(size_t newNumClusters) {
        uassert(ErrorCodes::InternalError, "Invalid new number of clusters", newNumClusters <= _numClusters);
        _centroids.resize(newNumClusters, _space->getDim());
        _numClusters = newNumClusters;
        if (_stats) {
            std::unique_ptr<ClusterVersionedStats[]> newStats = std::make_unique<ClusterVersionedStats[]>(_numClusters);
            uassert(ErrorCodes::InternalError, "Failed to allocate cluster stats", newStats);
            _stats = std::move(newStats);
        }
    }

    ClusterVersionedStats& getStats(size_t index) {
        dassert(index < _numClusters);
        if (_stats) {
            return _stats[index];
        }
        static ClusterVersionedStats dummy;
        return dummy;
    }

    void onRepair(size_t index, const ClusterStats& stats) {
        if (_stats) {
            dassert(index < _numClusters);
            _stats[index].numPoints.store(stats.numPoints);
            ++_stats[index].version;
        }
    }

    void onInsert(size_t index, float dist) {
        if (_stats) {
            dassert(index < _numClusters);
            ++_stats[index].numPoints;
            ++_stats[index].version;
        }
    }

    void onDelete(size_t index, float dist) {
        if (_stats) {
            dassert(index < _numClusters);
            uint64_t v = 0;
            auto& av = _stats[index].numPoints;
            do {
                v = av.load();
            } while (v > 0 && !(av.compare_exchange_weak(v, v - 1)));
            ++_stats[index].version;
        }
    }

    void dumpStats(BSONObjBuilder& builder) {
        builder.append("nlist", static_cast<long long>(_numClusters));
        if (_stats) {
            uint64_t minSize = std::numeric_limits<uint64_t>::max();
            uint64_t maxSize = std::numeric_limits<uint64_t>::min();
            uint64_t totalSize = 0;
            for (size_t i = 0; i < _numClusters; ++i) {
                uint64_t numPoints = _stats[i].numPoints.load();
                minSize = std::min(minSize, numPoints);
                maxSize = std::max(maxSize, numPoints);
                totalSize += numPoints;
            }
            if (totalSize > 0) {
                builder.append("minClusterSize", static_cast<long long>(minSize));
                builder.append("maxClusterSize", static_cast<long long>(maxSize));
                builder.append("avgClusterSize", static_cast<double>(totalSize) / (_numClusters > 0 ? _numClusters : 1));
            } else {
                builder.append("minClusterSize", 0LL);
                builder.append("maxClusterSize", 0LL);
                builder.append("avgClusterSize", 0.0);
            }
            builder.append("totalRecords", (long long)totalSize);
            std::vector<uint64_t> steps;
            if (maxSize - minSize > 5) {
                uint64_t step = (maxSize - minSize) / 5;
                steps = {
                    0,
                    minSize + step,
                    minSize + 2 * step,
                    minSize + 3 * step,
                    minSize + 4 * step,
                };
            } else if (minSize > 0)  {
                if (maxSize > minSize) {
                    steps = {0, (minSize + 1) / 2, (minSize + maxSize + 1) / 2, maxSize * 2};
                } else {
                    steps = {0, (minSize + 1) / 2, maxSize * 2};
                }
            } else {
                if (maxSize > minSize) {
                    steps = {0, (maxSize + 1) / 2};
                } else {
                    steps = {0};
                }
            }
            Histogram<uint64_t> hist(steps);
            for (size_t i = 0; i < _numClusters; ++i) {
                hist.increment(_stats[i].numPoints.load());
            }
            histogram_detail::appendHistogramAsArray(
                hist, "clusterSizeHistogram", false, builder);
        }
    }

protected:
    SpaceInterface* _space;
    std::unique_ptr<SpaceInterface> _onwedSpace;
    size_t _numClusters;
    bool _quantized;
    Matrix _centroids;
    bool _isReady = false;
    std::unique_ptr<ClusterVersionedStats[]> _stats;
};

} // namespace vector_index
} // namespace mongo