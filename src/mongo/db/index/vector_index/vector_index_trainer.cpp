/**
 *    Copyright (C) 2024-present MongoDB, Inc.
 *
 *    This program is free software: you can redistribute it and/or modify
 *    it under the terms of the Server Side Public License, version 1,
 *    as published by MongoDB, Inc.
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

#include "mongo/db/index/vector_index/vector_index_trainer.h"

#include "mongo/db/catalog/collection.h"
#include "mongo/db/index/vector_index_gen.h"
#include "mongo/db/index/vector_index/cluster/cluster_kmeans_trainer.h"
#include "mongo/db/index/vector_index/cluster/sliced_cluster_kmeans_trainer.h"
#include "mongo/db/index/vector_index/space/space.h"
#include "mongo/db/index/vector_index_interface.h"
#include "mongo/logv2/log.h"

namespace mongo {
namespace vector_index {

namespace {
    static const int kMaxBatchSize = 1000;
}

bool TrainContext::sampleRecords(
    size_t expectedSampleSize,
    TrainContext::SampleProcessor processor
) {
    auto cursor = createRandomCursor(expectedSampleSize);
    uassert(ErrorCodes::InternalError, "Failed to create random cursor", cursor);
    while (auto res = cursor->getNext()) {
        if (!processor(res.get())) {
            break;
        }
    }
    return cursor->isAllSample();
}

bool TrainContext::sampleRecords(
    size_t expectedSampleSize,
    TrainContext::SampleCosumer cosumer
) {
    auto cursor = createRandomCursor(expectedSampleSize);
    uassert(ErrorCodes::InternalError, "Failed to create random cursor", cursor);
    while (cursor->moveNext()) {
        if (!cosumer(cursor->popCurrent())) {
            break;
        }
    }
    return cursor->isAllSample();
}

std::unique_ptr<TrainContext::Cursor>
FullTrainContext::createCursor() {
    auto res = std::make_unique<FullCursor>(
        _interface, _collection, _quantizeRecord, _opCtx);
    uassert(ErrorCodes::InternalError, "Failed to create cursor", res);
    return res;
}

std::unique_ptr<TrainContext::RandomCursor>
FullTrainContext::createRandomCursor(
    size_t sampleSize
) {
    auto res = std::make_unique<FullRandomCursor>(
        _interface, _collection, _quantizeRecord, sampleSize, _opCtx);
    uassert(ErrorCodes::InternalError, "Failed to create random cursor", res);
    return res;
}

FullTrainContext::FullCursorBase::FullCursorBase(
    const VectorIndexInterface& interface,
    const CollectionPtr& collection,
    bool quantizeRecord,
    OperationContext* opCtx,
    bool openCursor
) : _interface(interface),
    _collection(collection),
    _quantizeRecord(quantizeRecord),
    _opCtx(opCtx) {
    if (openCursor) {
        _cursor = collection->getCursor(opCtx);
        uassert(ErrorCodes::InternalError, "Failed to create cursor", _cursor);
    }
}

bool FullTrainContext::FullCursor::moveNext() {
    while (auto record = _cursor->next()) {
        auto vec = _interface.generateVector(
            record->data.toBson(), true, _quantizeRecord);
        if (!vec.isOK()) {
            if (vec.getStatus().code() != ErrorCodes::TypeMismatch) {
                uassert(vec.getStatus().code(), vec.getStatus().reason(), false);
            }
            continue;
        }
        _record.setRecordID(std::move(record->id));
        _record.setData(std::move(vec.getValue()));
        return true;
    }
    return false;
}

FullTrainContext::FullRandomCursor::FullRandomCursor(
    const VectorIndexInterface& interface,
    const CollectionPtr& collection,
    bool quantizeRecord,
    size_t sampleSize,
    OperationContext* opCtx
) : RandomCursor(sampleSize, (size_t)(collection->getRecordStore()->numRecords(opCtx))),
    FullCursorBase(interface, collection, quantizeRecord, opCtx, false) {
    static const double kMaxSampleRatioForRandCursor = 0.05;
    static const long long kMinSampleRecords = 100;
    if (_sampleSize <= _fullSize * kMaxSampleRatioForRandCursor &&
        _fullSize > kMinSampleRecords) {
        _cursor = collection->getRecordStore()->getRandomCursor(opCtx);
    } else {
        _fillSamples();
    }
}

bool FullTrainContext::FullRandomCursor::_moveNext() {
    // try get from cursor
    if (_cursor) {
        static const int kRetry = 100;
        int tryCount = 0;
        while (auto record = _cursor->next()) {
            // check seen
            if (_seenSet.insert(record->id).second == false) {
                ++tryCount;
                if (tryCount >= kRetry) {
                    _fillSamples();
                    _cursor.release();
                    break;
                }
                continue;
            }
            tryCount = 0;
            auto vec = _interface.generateVector(
                record->data.toBson(), true, _quantizeRecord);
            if (!vec.isOK()) {
                if (vec.getStatus().code() != ErrorCodes::TypeMismatch) {
                    uassert(vec.getStatus().code(), vec.getStatus().reason(), false);
                }
                continue;
            }
            _record.setRecordID(std::move(record->id));
            _record.setData(std::move(vec.getValue()));
            return true;
        }
    }
    // try get from samples
    if (!_samples.empty()) {
        const auto& sample = _samples.top();
        auto vec = _interface.generateVector(
            std::get<2>(sample), true, _quantizeRecord);
        if (!vec.isOK()) {
            dassert(vec.getStatus().code() != ErrorCodes::TypeMismatch);
            uassert(vec.getStatus().code(), vec.getStatus().reason(), false);
        }
        _record.setRecordID(std::get<1>(sample));
        _record.setData(std::move(vec.getValue()));
        _samples.pop();
        return true;
    }
    return false;
}

void FullTrainContext::FullRandomCursor::_fillSamples() {
    PseudoRandom& prng = _opCtx->getClient()->getPrng();
    size_t sampleSize = _sampleSize - _sampled;
    auto cursor = _collection->getCursor(_opCtx);
    while (auto record = cursor->next()) {
        if (_seenSet.insert(record->id).second == false) {
            continue;
        }
        BSONObj data = record->data.toBson();
        auto res = _interface.checkVector(data);
        if (!res.isOK()) {
            if (res.code() != ErrorCodes::TypeMismatch) {
                uassert(res.code(), res.reason(), false);
            }
            continue;
        }
        double rand = prng.nextCanonicalDouble();
        if (_samples.size() < sampleSize) {
            _samples.push({rand, record->id, data.getOwned()});
        } else if (rand > std::get<0>(_samples.top())) {
            _samples.pop();
            _samples.push({rand, record->id, data.getOwned()});
        }
    }
}

SampleTrainContext::SampleTrainContext(
    const VectorIndexInterface& interface,
    const CollectionPtr& collection,
    bool quantizeRecord,
    size_t sampleSize,
    OperationContext* opCtx
) : TrainContext(interface, collection, quantizeRecord, opCtx) {
    FullTrainContext tx(_interface, _collection, quantizeRecord, _opCtx);
    tx.sampleRecords(
        sampleSize,
        [&](TrainRecord&& record) {
            if (_records.size() < sampleSize) {
                _records.push_back(std::move(record));
                return true;
            }
            return false;
        }
    );
    LOGV2_INFO(7000079,
               "Sampled records for train context",
               "index"_attr = interface.getDescriptor()->indexName(),
               "sampleSize"_attr = _records.size());
}

std::unique_ptr<TrainContext::Cursor>
SampleTrainContext::createCursor() {
    auto res = std::make_unique<SampleCursor>(_records, _opCtx);
    uassert(ErrorCodes::InternalError, "Failed to create cursor", res);
    return res;
}

std::unique_ptr<TrainContext::RandomCursor>
SampleTrainContext::createRandomCursor(
    size_t sampleSize
) {
    auto res = std::make_unique<SampleRandomCursor>(_records, sampleSize, _opCtx);
    uassert(ErrorCodes::InternalError, "Failed to create random cursor", res);
    return res;
}

bool SampleTrainContext::SampleCursor::moveNext() {
    if (_current < (int32_t)_records.size() - 1) {
        ++_current;
        return true;
    }
    return false;
}

SampleTrainContext::SampleRandomCursor::SampleRandomCursor(
    const std::vector<TrainRecord>& records,
    size_t sampleSize,
    OperationContext* opCtx
) : RandomCursor(sampleSize, records.size()),
    SampleCursorBase(records, opCtx, false) {
    if (_fullSize <= _sampleSize) {
        _current = -1;
    } else {
        PseudoRandom& prng = _opCtx->getClient()->getPrng();
        for (size_t i = 0; i < _fullSize; ++i) {
            double rand = prng.nextCanonicalDouble();
            if (_samples.size() < _sampleSize) {
                _samples.push({rand, i});
            } else if (rand > std::get<0>(_samples.top())) {
                _samples.pop();
                _samples.push({rand, i});
            }
        }
    }
}

bool SampleTrainContext::SampleRandomCursor::_moveNext() {
    if (_fullSize < _sampleSize) {
        if (_current < (int32_t)_records.size() - 1) {
            ++_current;
            return true;
        }
    } else {
        if (!_samples.empty()) {
            _current = _samples.top().second;
            _samples.pop();
            return true;
        }
    }
    return false;
}

StatusWith<size_t> VectorIndexTrainer::trainCluster(
    const VectorIndexInterface& interface,
    const CollectionPtr& collection,
    Cluster& cluster,
    size_t trainSize,
    OperationContext* opCtx
) {
    dassert(!cluster.isReady());
    size_t nList = cluster.getNumClusters();
    if (trainSize > 0 && trainSize < nList) {
        trainSize = nList;
    }
    std::unique_ptr<TrainContext> tx = createTrainContext(
        interface, collection, cluster.isQuantized(), trainSize, opCtx);
    dassert(tx);
    LOGV2_INFO(7000077,
               "Start train cluster",
               "index"_attr = interface.getDescriptor()->indexName(),
               "nList"_attr = nList,
               "trainSize"_attr = trainSize);

    // choose centroids
    size_t choosed = 0;
    bool isAllSampled = tx->sampleRecords(
        nList,
        [&](const vector_index::TrainRecordView& record) {
            if (choosed < nList) {
                cluster.setCentroid(choosed++, record.getData());
                return true;
            }
            return false;
        }
    );
    bool noNeedTrain = false;
    if (choosed == 0) {
        cluster.shrinkNumClusters(1);
        choosed = 1;
        noNeedTrain = true;
    } else if (choosed < nList) {
        cluster.shrinkNumClusters(choosed);
        noNeedTrain = true;
    } else if (isAllSampled) {
        noNeedTrain = true;
    }

    if (noNeedTrain) {
        cluster.setReady(true);
        LOGV2_INFO(7000075,
                   "End choose cluster centroids, no enough data to train centroids",
                   "index"_attr = interface.getDescriptor()->indexName(),
                   "nList"_attr = nList,
                   "choosed"_attr = choosed);
        return {choosed};
    }
    LOGV2_INFO(7000080,
               "End choose cluster centroids",
               "index"_attr = interface.getDescriptor()->indexName(),
               "nList"_attr = nList);

    // train centroids
    LOGV2_INFO(7000072,
               "Start training cluster centroids",
               "index"_attr = interface.getDescriptor()->indexName());
    ClusterKMeansTrainerOptions options;
    options._maxBatchSize = kMaxBatchSize;
    options._maxThreads = gVectorIndexBuildThreadCount.load();
    options._maxLoop = gInternalVectorTrainMaxLoop.load();
    options._name = "TrainCluster-" + interface.getDescriptor()->indexName();
    ClusterKMeansTrainer trainer(cluster, options);
    trainer.trainLoop(tx, options);
    cluster.setReady(true);
    LOGV2_INFO(7000074,
               "End training cluster",
               "index"_attr = interface.getDescriptor()->indexName());
    return {choosed};
}

StatusWith<size_t> VectorIndexTrainer::trainClusters(
    const VectorIndexInterface& interface,
    const CollectionPtr& collection,
    size_t nList,
    std::vector<std::unique_ptr<Cluster>>& clusters,
    VectorSlicer& slicer,
    size_t trainSize,
    OperationContext* opCtx
) {
    if (MONGO_unlikely(kDebugBuild)) {
        for (const auto& cluster : clusters) {
            dassert(!cluster->isReady());
            dassert(cluster->getNumClusters() == nList);
        }
    }
    if (trainSize > 0 && trainSize < nList) {
        trainSize = nList;
    }
    std::unique_ptr<TrainContext> tx = createTrainContext(
        interface, collection, false, trainSize, opCtx);
    dassert(tx);
    LOGV2_INFO(7000094,
               "Start train sliced clusters",
               "index"_attr = interface.getDescriptor()->indexName(),
               "nList"_attr = nList,
               "clusters"_attr = clusters.size(),
               "trainSize"_attr = trainSize);

    // choose centroids
    size_t choosed = 0;
    bool isAllSampled = tx->sampleRecords(
        nList,
        [&](const vector_index::TrainRecordView& record) {
            if (choosed < nList) {
                for (size_t i = 0; i < clusters.size(); ++i) {
                    auto subVec = slicer.getSlice(i, record.getData());
                    clusters[i]->setCentroid(choosed, subVec);
                }
                ++choosed;
                return true;
            }
            return false;
        }
    );
    bool noNeedTrain = false;
    if (choosed == 0) {
        for (auto& clusterPtr : clusters) {
            clusterPtr->shrinkNumClusters(1);
        }
        choosed = 1;
        noNeedTrain = true;
    } else if (choosed < nList) {
        for (auto& clusterPtr : clusters) {
            clusterPtr->shrinkNumClusters(choosed);
        }
        noNeedTrain = true;
    } else if (isAllSampled) {
        noNeedTrain = true;
    }

    if (noNeedTrain) {
        for (auto& clusterPtr : clusters) {
            clusterPtr->setReady(true);
        }
        LOGV2_INFO(7000095,
                   "End choose sliced cluster centroids, no enough data to train centroids",
                   "index"_attr = interface.getDescriptor()->indexName(),
                   "nList"_attr = nList,
                   "clusters"_attr = clusters.size(),
                   "choosed"_attr = choosed);
        return {choosed};
    }
    LOGV2_INFO(7000096,
               "End choose sliced cluster centroids",
               "index"_attr = interface.getDescriptor()->indexName(),
               "nList"_attr = nList,
               "clusters"_attr = clusters.size());

    // train centroids
    LOGV2_INFO(7000097,
               "Start training sliced clusters centroids",
               "index"_attr = interface.getDescriptor()->indexName(),
               "clusters"_attr = clusters.size());
    ClusterKMeansTrainerOptions options;
    options._maxBatchSize = kMaxBatchSize;
    options._maxThreads = gVectorIndexBuildThreadCount.load();
    options._maxLoop = gInternalVectorTrainMaxLoop.load();
    options._name = "TrainSlicedClusters-" + interface.getDescriptor()->indexName();
    SlicedClusterKMeansTrainer trainer(
        clusters,
        slicer,
        choosed,
        slicer.getDim(),
        options
    );
    trainer.trainLoop(tx, options);
    LOGV2_INFO(7000099,
               "End training sliced clusters",
               "index"_attr = interface.getDescriptor()->indexName(),
               "clusters"_attr = clusters.size());
    return {choosed};
}

std::unique_ptr<TrainContext> VectorIndexTrainer::createTrainContext(
    const VectorIndexInterface& interface,
    const CollectionPtr& collection,
    bool quantizeRecord,
    size_t trainSize,
    OperationContext* opCtx
) {
    std::unique_ptr<TrainContext> res;
    if (trainSize == 0) {
        res = std::make_unique<FullTrainContext>(
            interface, collection, quantizeRecord, opCtx);
    } else {
        res = std::make_unique<SampleTrainContext>(
            interface, collection, quantizeRecord, trainSize, opCtx);
    }
    uassert(ErrorCodes::InternalError, "Failed to create train context", res);
    return res;
}

}  // namespace vector_index
}  // namespace mongo
