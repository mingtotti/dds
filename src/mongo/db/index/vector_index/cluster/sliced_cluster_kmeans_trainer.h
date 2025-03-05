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

#include "mongo/db/index/vector_index/cluster/cluster_kmeans_trainer.h"
#include "mongo/db/index/vector_index/util/vector_slicer.h"

namespace mongo {
namespace vector_index {

class SlicedClusterKMeansTrainTaskResult : public ClusterTrainTaskResult {
public:
    SlicedClusterKMeansTrainTaskResult(
        size_t centroids,
        size_t dimensions,
        size_t slices
    ) : _counts(ScalarType::kUint64, slices, centroids),
        _adjusts(ScalarType::kDouble, centroids, dimensions) {
        _counts.resetZero();
        _adjusts.resetZero();
    }

    virtual ~SlicedClusterKMeansTrainTaskResult() = default;

    virtual void merge(const ClusterTrainTaskResult& result) override;

    virtual void reset() override {
        _counts.resetZero();
        _adjusts.resetZero();
    }

    Matrix& getCounts() {
        return _counts;
    }

    const Matrix& getCounts() const {
        return _counts;
    }

    Matrix& getAdjusts() {
        return _adjusts;
    }

    const Matrix& getAdjusts() const {
        return _adjusts;
    }

protected:
    Matrix _counts;
    Matrix _adjusts;
};

class SlicedClusterKMeansTrainTask : public ClusterTrainTask {
public:
    SlicedClusterKMeansTrainTask(
        ScalarType type,
        size_t centroids,
        size_t batch,
        size_t dimensions,
        size_t slices
    ) : ClusterTrainTask(type, batch, dimensions, _result),
        _result(centroids, dimensions, slices) {
    }

    virtual ~SlicedClusterKMeansTrainTask() = default;

protected:
    SlicedClusterKMeansTrainTaskResult _result;
};

class SlicedClusterKMeansTrainer :
    public ClusterKMeansTrainerBase,
    public ClusterTrainerInterface<SlicedClusterKMeansTrainTask> {
    typedef ClusterKMeansTrainerBase BASE;
    typedef ClusterTrainerInterface<SlicedClusterKMeansTrainTask> INTERFACE;
public:
    SlicedClusterKMeansTrainer(
        std::vector<std::unique_ptr<Cluster>>& clusters,
        VectorSlicer& slicer,
        size_t centroids,
        size_t dimensions,
        ClusterKMeansTrainerOptions options
    ) : BASE(options, clusters[0]->getType(), centroids, dimensions),
        INTERFACE(_result, options),
        _clusters(clusters),
        _slicer(slicer),
        _centroids(centroids),
        _dimensions(dimensions),
        _readyCount(0),
        _result(centroids, dimensions, clusters.size()) {
        dassert(clusters.size() == slicer.getSlices());
    }

    ~SlicedClusterKMeansTrainer() {
        // avoid pure virtual function call
        INTERFACE::_stopPool();
    }
protected:
    virtual bool _canEndLoopImpl() override {
        const ClusterKMeansTrainerStatus& status = _statusHistory.back();
        return _readyCount >= _clusters.size() ||
               status._loop > _options._maxLoop;
    }

    virtual void _continueLoopImpl() override {
        _advanceCentroids();
    }

    virtual void _endLoopImpl() override {
        _advanceCentroids();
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

    virtual std::unique_ptr<SlicedClusterKMeansTrainTask> _createTask() override;

    void _advanceCentroids();

protected:
    std::vector<std::unique_ptr<Cluster>>& _clusters;
    VectorSlicer& _slicer;
    size_t _centroids;
    size_t _dimensions;
    size_t _readyCount = 0;
    SlicedClusterKMeansTrainTaskResult _result;
};

} // namespace vector_index
} // namespace mongo