/**
 *    Copyright (C) 2024-present SequoiaDB, Inc.
 *
 *    This program is free software: you can redistribute it and/or modify
 *    it under the terms of the Server Side Public License, version 1,
 *    as published by SequoiaDB, Inc.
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

#include "mongo/db/index/vector_index_ivf.h"

#include <boost/algorithm/hex.hpp>
#include <boost/filesystem/operations.hpp>
#include <iomanip>
#include <typeinfo>

#include "mongo/db/catalog/collection.h"
#include "mongo/db/index/vector_access_method.h"
#include "mongo/db/index/vector_index_gen.h"
#include "mongo/db/index/vector_index/cluster/cluster_kmeans_trainer.h"
#include "mongo/db/index/vector_index/space/space_interface.h"
#include "mongo/db/storage/kv/kv_engine.h"
#include "mongo/db/repl/replication_coordinator.h"
#include "mongo/logv2/log.h"


namespace mongo {

namespace {

static const long long kDefaultNProbe = 8;
static const int32_t kCentroidBegin = std::numeric_limits<int32_t>::min();
static const int32_t kCentroidEnd = kCentroidBegin + (64 * 1024 * 1024);
static const std::string kVectorIndex = "vector_index";
static const std::string kIVFExtraInfoField = "ivf";
static const std::string kNList = "nlist";

MONGO_FAIL_POINT_DEFINE(crashAfterPrepareRebuildIVF);
MONGO_FAIL_POINT_DEFINE(crashDuringRebuildIVF);

} // namespace

class VectorIndexIVF::VectorSearchContextIVF : public VectorIndexInterface::VectorSearchContext {
public:
    VectorSearchContextIVF(
        vector_index::Vector &&query,
        const VectorSearchSpec& request,
        long long limit
    )
    : VectorIndexInterface::VectorSearchContext(
        std::move(query),
        request,
        limit
    ) {
        if (request.getNprobe()) {
            _nProbe = request.getNprobe()->coerceToInt();
        }
    }

    virtual ~VectorSearchContextIVF() = default;

    int32_t getNProbe() const {
        return _nProbe;
    }

    void addFilterSet(const RecordId& loc) {
        if (_request.getFilter()) {
            _filterSet.insert(loc);
        }
    }

    bool isFiltered(const RecordId& loc) {
        if (_request.getFilter()) {
            return _filterSet.count(loc) > 0;
        }
        return false;
    }

    bool hasCandidateCentroids() const {
        return !_candidateClusters.empty();
    }

    void setCandidateCentroids(const std::vector<std::pair<int32_t, float>>&& centroids) {
        _candidateClusters = std::move(centroids);
    }

    size_t getNumCandidateCentroids() const {
        return _candidateClusters.size();
    }

    std::vector<int32_t> getFirstSearchBatch(int32_t nprobe) {
        std::vector<int32_t> res;
        for (size_t i = 0;
             i < _candidateClusters.size() && i < (size_t)nprobe;
             ++i) {
            if (_candidateClusters[i].first != -1) {
                res.push_back(_candidateClusters[i].first);
            }
        }
        std::sort(res.begin(), res.end());
        return res;
    }

    boost::optional<int32_t> getNextSearch(int32_t &probed) {
        if ((size_t)probed >= _candidateClusters.size()) {
            return boost::none;
        }
        for(; (size_t)probed < _candidateClusters.size(); ++probed) {
            if (_candidateClusters[probed].first != -1) {
                return _candidateClusters[probed].first;
            }
        }
        return boost::none;
    }

    void setClusterDone(int32_t index) {
        for (size_t i = 0; i < _candidateClusters.size(); ++i) {
            if (_candidateClusters[i].first == index) {
                _candidateClusters[i].first = -1;
                break;
            }
        }
    }

protected:
    int32_t _nProbe = kDefaultNProbe;
    RecordIdSet _filterSet;
    std::vector<std::pair<int32_t, float>> _candidateClusters;
};

class VectorIndexIVF::IndexExtraValidateResultIVF : public IndexExtraValidateResult {
public:
    IndexExtraValidateResultIVF(size_t numClusters) {
        _stats = std::make_unique<vector_index::ClusterStats[]>(numClusters);
        uassert(ErrorCodes::InternalError, "Failed to allocate cluster stats", _stats);
    }

    virtual ~IndexExtraValidateResultIVF() = default;

    void onInsert(size_t index) {
        _stats[index].numPoints++;
    }

    void onDelete(size_t index) {
        _stats[index].numPoints--;
    }

public:
    std::unique_ptr<vector_index::ClusterStats[]> _stats;
};

VectorIndexIVF::VectorIndexIVF(const IndexCatalogEntry* entry,
                               const VectorSearchDefinition& definition)
    : VectorIndexInterface(entry, definition) {
    IVFOptions options;
    if (definition.getIvfOptions()) {
        options = definition.getIvfOptions().get();
    }
    _nList = options.getNlist();
    _cluster = std::make_unique<vector_index::Cluster>(_space.get(), _nList, true);
    uassert(ErrorCodes::InternalError, "failed to create cluster", _cluster);
}

VectorIndexIVF::~VectorIndexIVF() {
}

Status VectorIndexIVF::insert(
    OperationContext* opCtx,
    const CollectionPtr& collection,
    const vector_index::Vector &vec,
    const RecordId& loc,
    const InsertDeleteOptions& options
) {
    MONGO_UNIMPLEMENTED
}

Status VectorIndexIVF::insertForRebuild(
    OperationContext* opCtx,
    const vector_index::Vector &vec,
    const RecordId& loc,
    bool replaceOnDuplicated
) {
    MONGO_UNIMPLEMENTED
}

Status VectorIndexIVF::optimizeForRebuild(OperationContext* opCtx) {
    MONGO_UNIMPLEMENTED
}

void VectorIndexIVF::remove(
    OperationContext* opCtx,
    const CollectionPtr& collection,
    const RecordId& loc,
    const InsertDeleteOptions& options
) {
    MONGO_UNIMPLEMENTED
}

Status VectorIndexIVF::update(
    OperationContext* opCtx,
    const CollectionPtr& collection,
    const vector_index::Vector &vec,
    const RecordId& loc,
    const InsertDeleteOptions& options
) {
    MONGO_UNIMPLEMENTED
}

std::unique_ptr<VectorIndexInterface::VectorSearchContext>
VectorIndexIVF::createSearchContext(
    vector_index::Vector &&query,
    const VectorSearchSpec& request,
    long long limit
) {
    std::unique_ptr<VectorSearchContext> res(
        new VectorSearchContextIVF(std::move(query), request, limit)
    );
    uassert(ErrorCodes::InternalError,
            str::stream() << "Out of memory while creating IVF search context",
            res);
    return res;
}

VectorIndexInterface::SearchResult
VectorIndexIVF::search(
    OperationContext* opCtx,
    VectorIndexInterface::VectorSearchContext& context,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    auto& ivfContext = dynamic_cast<VectorSearchContextIVF&>(context);
    size_t limit = ivfContext.getRuntimeLimit();
    int32_t nprobe = ivfContext.getNProbe();
    // extract mode
    if (context.isExtract()) {
        nprobe = _nList;
    }
    if (!ivfContext.hasCandidateCentroids()) {
        ivfContext.setCandidateCentroids(std::move(
            _cluster->getClustersByDist(context.getQueryVector())
        ));
    }
    auto firstBatch = ivfContext.getFirstSearchBatch(nprobe);
    std::priority_queue<std::pair<float, RecordId>> res;
    if (!firstBatch.empty()) {
        for (auto centroid : firstBatch) {
            size_t searched = _searchCluster(
                opCtx,
                ivfContext,
                centroid,
                limit,
                res,
                interface
            );
            if (searched == 0) {
                ivfContext.setClusterDone(centroid);
            }
        }
    }
    while (res.size() < limit) {
        auto next = ivfContext.getNextSearch(nprobe);
        if (!next) {
            break;
        }
        auto centroid = *next;
        size_t searched = _searchCluster(
                opCtx,
                ivfContext,
                centroid,
                limit,
                res,
                interface
        );
        if (searched == 0) {
            ivfContext.setClusterDone(centroid);
        }
    }

    VectorIndexInterface::SearchResult result;
    while (res.size() > 0) {
        auto r = res.top();
        float dist = r.first;
        // normalize distance to score
        result.push({_space->toScore(dist), r.second});
        ivfContext.addFilterSet(r.second);
        res.pop();
    }

    return result;
}

void VectorIndexIVF::doGetKeys(
    OperationContext* opCtx,
    const CollectionPtr& collection,
    SharedBufferFragmentBuilder& pooledBufferBuilder,
    const BSONObj& obj,
    SortedDataIndexAccessMethod::GetKeysContext context,
    KeyStringSet* keys,
    KeyStringSet* multikeyMetadataKeys,
    MultikeyPaths* multikeyPaths,
    boost::optional<RecordId> id
) {
    auto vec = generateVector(obj);
    if (!vec.isOK()) {
        if (vec.getStatus().code() == ErrorCodes::TypeMismatch) {
            return;
        }
        uassert(
            vec.getStatus().code(),
            str::stream() << "Failed to get vector from BSON object: " << vec.getStatus().reason(),
            false
        );
    }
    auto& data = vec.getValue();
    auto res = _cluster->getNearest(data);
    size_t idx = res.first;
    float dist = res.second;
    KeyString::PooledBuilder keyString(
        pooledBufferBuilder,
        KeyString::Version::kLatestVersion,
        Ordering::allAscending()
    );
    keyString.appendNumberInt(idx);
    if (id) {
        keyString.appendRecordId(*id);
    } else {
        keyString.appendRecordId(RecordId::minLong());
    }
    // only adding keys requires extra info
    if (context == SortedDataIndexAccessMethod::GetKeysContext::kAddingKeys) {
        keyString.appendExtraInfo(data.getRawData(), data.getDataSize());
        if (opCtx->recoveryUnit()->inUnitOfWork()) {
            // register rollback action
            opCtx->recoveryUnit()->onRollback(
                [this, idx, dist] {
                    _cluster->onDelete(idx, dist);
                    ++_innerVersion;
                }
            );
        }
        _cluster->onInsert(idx, dist);
        ++_innerVersion;
    } else if (context == SortedDataIndexAccessMethod::GetKeysContext::kRemovingKeys) {
        if (opCtx->recoveryUnit()->inUnitOfWork()) {
            // register rollback action
            opCtx->recoveryUnit()->onRollback(
                [this, idx, dist] {
                    _cluster->onInsert(idx, dist);
                    ++_innerVersion;
                }
            );
        }
        _cluster->onDelete(idx, dist);
        ++_innerVersion;
    }
    keys->insert(keyString.release());
    if (MONGO_unlikely(crashDuringRebuildIVF.shouldFail())) {
        invariant(false, "crashDuringRebuildIVF fail point");
    }
}

void VectorIndexIVF::save(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    (void)_updateCentroids(opCtx, interface);
}

void VectorIndexIVF::saveStats(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    (void)_updateCentroids(opCtx, interface);
}

Status VectorIndexIVF::loadMetadata(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    auto engine = opCtx->getServiceContext()->getStorageEngine();
    auto ident = _entry->getIdent();
    auto res = engine->getEngine()->getExtraInfoFromIdentMetadata(opCtx, ident, kVectorIndex);
    if (!res.isOK()) {
        return res.getStatus();
    }
    auto& ivfAny = res.getValue()[kIVFExtraInfoField];
    if (ivfAny.type() != typeid(std::map<std::string, std::any>)) {
        return Status(ErrorCodes::InternalError,
                      str::stream() << "Invalid type of " << kIVFExtraInfoField);
    }
    auto ivfExtraInfo = std::any_cast<std::map<std::string, std::any>>(ivfAny);
    auto valueRes = _getStringFromAnyMap(ivfExtraInfo, kNList);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    size_t nlist = std::stoul(valueRes.getValue());
    _cluster->reset(nlist);
    Status status = _loadCentroids(opCtx, interface);
    if (!status.isOK()) {
        return status;
    }
    LOGV2_INFO(7000070,
               "Finished to load IVF index metadata",
               "index"_attr = _entry->descriptor()->indexName(),
               "nlist"_attr = nlist);
    return Status::OK();
}

Status VectorIndexIVF::loadCache(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    return Status::OK();
}

void VectorIndexIVF::truncate(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    interface->truncateAll(opCtx).ignore();
    _cluster->reset(_nList);
}

Status VectorIndexIVF::prepareRebuild(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface,
    const CollectionPtr& collection
) {
    LOGV2_INFO(7000071,
               "Start prepare IVF index rebuild",
               "index"_attr = _entry->descriptor()->indexName());
    // reset cluster
    _cluster->reset(_nList);
    // create train context
    std::unique_ptr<TrainContext> tx;
    if (_definition.getIvfOptions() &&
        _definition.getIvfOptions()->getTrainSize() > 0) {
        size_t trainSize = _definition.getIvfOptions()->getTrainSize();
        if (trainSize < _nList) {
            trainSize = _nList;
        }
        tx = _createSampleTrainContext(collection, trainSize, opCtx);
        LOGV2_INFO(7000077,
                   "Prepare IVF index rebuild with sample train context",
                   "index"_attr = _entry->descriptor()->indexName(),
                   "nList"_attr = _nList,
                   "trainSize"_attr = trainSize);
    } else {
        tx = _createFullTrainContext(collection, opCtx);
        LOGV2_INFO(7000078,
                   "Prepare IVF index rebuild with full scan train context",
                   "index"_attr = _entry->descriptor()->indexName(),
                   "nList"_attr = _nList);
    }
    dassert(tx);
    // choose centroids
    bool noNeedTrain = _initCentroids(*tx);
    if (noNeedTrain) {
        LOGV2_INFO(7000075,
                   "End prepare IVF index rebuild, no enough data to train centroids",
                   "index"_attr = _entry->descriptor()->indexName(),
                   "nList"_attr = _nList,
                   "numClusters"_attr = _cluster->getNumClusters());
        _saveMetadata(opCtx);
        return _saveCentroids(opCtx, interface);
    }
    // train centroids
    _trainCentroids(*tx);
    LOGV2_INFO(7000076,
               "End prepare IVF index rebuild",
               "index"_attr = _entry->descriptor()->indexName());
    _saveMetadata(opCtx);
    return _saveCentroids(opCtx, interface);
}

bool VectorIndexIVF::isCacheEmpty() const {
    return false;
}

void VectorIndexIVF::getStats(OperationContext* opCtx, MutableDocument& res) {
    try {
        BSONObjBuilder builder;
        _cluster->dumpStats(builder);
        res["ivfStats"] = Value(builder.obj());
    } catch (std::exception &e) {
        LOGV2_ERROR(7000086,
                    "Failed to get IVF index stats, unexpected error: {exception}",
                    "exception"_attr = e.what());
    }
}

bool VectorIndexIVF::validateExtraKey(
    const KeyString::Value& keyString,
    IndexExtraValidateResult* result,
    bool firstPass
) const {
    auto checkRes = _checkCentroid(keyString);
    if (!checkRes.isOK()) {
        LOGV2_INFO(7000081,
                   "Invalid centroid key string",
                   "index"_attr = _entry->descriptor()->indexName(),
                   "keyString"_attr = keyString.toString(),
                   "status"_attr = checkRes.getStatus());
        return false;
    }
    if (nullptr != checkRes.getValue().second) {
        return true;
    }
    auto validateResult = dynamic_cast<IndexExtraValidateResultIVF*>(result);
    if (validateResult) {
        size_t index = checkRes.getValue().first;
        if (firstPass) {
            validateResult->onInsert(index);
        } else {
            validateResult->onDelete(index);
        }
    }
    return false;
}

void VectorIndexIVF::repairExtraKey(
    OperationContext* opCtx,
    IndexExtraValidateResult* result
) {
    auto validateResult = dynamic_cast<IndexExtraValidateResultIVF*>(result);
    if (!validateResult) {
        return;
    }
    for (size_t i = 0; i < _cluster->getNumClusters(); ++i) {
        _cluster->onRepair(i, validateResult->_stats[i]);
    }
    ++_innerVersion;
    LOGV2_INFO(7000091,
               "Repaired IVF index centroids stats",
               "index"_attr = _entry->descriptor()->indexName());
}

std::unique_ptr<IndexExtraValidateResult>
VectorIndexIVF::createExtraValidateResult() const {
    auto res = std::make_unique<IndexExtraValidateResultIVF>(_cluster->getNumClusters());
    uassert(ErrorCodes::InternalError, "Failed to create extra validate result", res);
    return res;
}

bool VectorIndexIVF::_initCentroids(TrainContext& context) {
    dassert(!(_cluster->isReady()));
    size_t choosed = 0;
    bool isAllSampled = context.sampleRecords(
        _nList,
        [&](const TrainRecordView& record) {
            if (choosed < _nList) {
                _cluster->setCentroid(choosed++, record.getData());
                return true;
            }
            return false;
        }
    );
    bool noNeedTrain = false;
    if (choosed == 0) {
        _cluster->shrinkNumClusters(1);
        noNeedTrain = true;
    } else if (choosed < _cluster->getNumClusters()) {
        _cluster->shrinkNumClusters(choosed);
        noNeedTrain = true;
    } else if (isAllSampled) {
        noNeedTrain = true;
    }
    LOGV2_INFO(7000080,
               "End choose IVF centroids",
               "index"_attr = _entry->descriptor()->indexName(),
               "numClusters"_attr = _cluster->getNumClusters());
    return noNeedTrain;
}

void VectorIndexIVF::_trainCentroids(TrainContext& context) {
    dassert(!(_cluster->isReady()));
    LOGV2_INFO(7000072,
               "Start training centroids for IVF index",
               "index"_attr = _entry->descriptor()->indexName());
    static const int kMaxBatchSize = 1000;
    vector_index::ClusterKMeansTrainerOptions options;
    options._maxBatchSize = kMaxBatchSize;
    options._maxThreads = gVectorIndexBuildThreadCount.load();
    vector_index::ClusterKMeansTrainer trainer(*_cluster, options);
    while (true) {
        context.getOpCtx()->checkForInterrupt();
        trainer.startTrain();
        {
            int count = 0;
            auto cursor = context.createCursor();
            while (auto record = cursor->getNext()) {
                // check interrupt
                ++count;
                if (count % kMaxBatchSize == 0) {
                    context.getOpCtx()->checkForInterrupt();
                    count = 0;
                }
                trainer.trainParallel(record->getData());
            }
        }
        trainer.endTrain();
        if (trainer.canEndLoop()) {
            trainer.endLoop();
            break;
        }
        auto status = trainer.getCurrentStatus();
        LOGV2_INFO(7000073,
                   "End loop training centroids for IVF index",
                   "index"_attr = _entry->descriptor()->indexName(),
                   "loop"_attr = status._loop,
                   "maxDist"_attr = status._maxDist,
                   "totalDist"_attr = status._totalDist);
        trainer.continueLoop();
    }
    LOGV2_INFO(7000074,
               "End training centroids for IVF index",
               "index"_attr = _entry->descriptor()->indexName());
}

void VectorIndexIVF::_saveMetadata(OperationContext* opCtx) {
    std::map<std::string, std::any> extraInfoMap;
    std::map<std::string, std::any> ivfExtraInfo;
    ivfExtraInfo[kNList] = std::to_string(_cluster->getNumClusters());
    extraInfoMap[kIVFExtraInfoField] = ivfExtraInfo;

    auto engine = opCtx->getServiceContext()->getStorageEngine();
    auto ident = _entry->getIdent();
    engine->getEngine()->alterIdentMetadata(opCtx, ident, _descriptor, kVectorIndex, extraInfoMap, false);
}

Status VectorIndexIVF::_saveCentroids(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    dassert(!_cluster->isReady());
    auto bulkBuilder = interface->makeBulkBuilder(opCtx, true);
    SharedBufferFragmentBuilder pooledBuilder(KeyString::HeapBuilder::kHeapAllocatorDefaultBytes);
    for (size_t i = 0; i < _cluster->getNumClusters(); ++i) {
        KeyString::PooledBuilder keyString(
            pooledBuilder,
            KeyString::Version::kLatestVersion,
            Ordering::allAscending()
        );
        keyString.appendNumberInt(kCentroidBegin + static_cast<int32_t>(i));
        // fake record ID
        keyString.appendRecordId(RecordId(i + 1));
        keyString.appendExtraInfo(
            _cluster->getCentroidRawData(i),
            _cluster->getCentroidSize()
        );
        uint64_t numPoints = _cluster->getStats(i).numPoints.load();
        keyString.appendExtraInfo(&numPoints, sizeof(numPoints));
        Status status = bulkBuilder->addKey(keyString.release());
        if (!status.isOK()) {
            return status;
        }
    }
    _cluster->setReady(true);
    LOGV2_INFO(7000087,
               "Saved IVF index centroids",
               "index"_attr = _entry->descriptor()->indexName(),
               "nList"_attr = _nList,
               "numClusters"_attr = _cluster->getNumClusters());
    if (MONGO_unlikely(crashAfterPrepareRebuildIVF.shouldFail())) {
        invariant(false, "crashAfterPrepareRebuildIVF fail point");
    }
    return Status::OK();
}

Status VectorIndexIVF::_updateCentroids(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    if (!(_cluster->isReady())) {
        return Status::OK();
    }
    uint64_t savingVersion = _innerVersion.load();
    if (_savedVersion == savingVersion) {
        LOGV2_DEBUG(7000090,
                    2,
                    "Skipped update IVF index centroids stats",
                    "index"_attr = _entry->descriptor()->indexName(),
                    "version"_attr = savingVersion);
        return Status::OK();
    }
    std::unique_lock<std::mutex> lock(_clusterMutex);
    // recheck
    savingVersion = _innerVersion.load();
    if (_savedVersion == savingVersion) {
        LOGV2_DEBUG(7000092,
                    2,
                    "Skipped update IVF index centroids stats",
                    "index"_attr = _entry->descriptor()->indexName(),
                    "version"_attr = savingVersion);
        return Status::OK();
    }
    auto bulkBuilder = interface->makeBulkBuilder(opCtx, true);
    SharedBufferFragmentBuilder pooledBuilder(KeyString::HeapBuilder::kHeapAllocatorDefaultBytes);
    size_t saved = 0;
    for (size_t i = 0; i < _cluster->getNumClusters(); ++i) {
        vector_index::ClusterVersionedStats& stats = _cluster->getStats(i);
        uint32_t saving = stats.version.load();
        if (stats.savedVersion == saving) {
            continue;
        }
        KeyString::PooledBuilder keyString(
            pooledBuilder,
            KeyString::Version::kLatestVersion,
            Ordering::allAscending()
        );
        keyString.appendNumberInt(kCentroidBegin + static_cast<int32_t>(i));
        // fake record ID
        keyString.appendRecordId(RecordId(i + 1));
        keyString.appendExtraInfo(
            _cluster->getCentroidRawData(i),
            _cluster->getCentroidSize()
        );
        uint64_t numPoints = stats.numPoints.load();
        keyString.appendExtraInfo(&numPoints, sizeof(numPoints));

        Status status = bulkBuilder->updateKey(keyString.release());
        if (!status.isOK()) {
            return status;
        }
        stats.savedVersion = saving;
        ++saved;
    }
    LOGV2_DEBUG(7000089,
                2,
                "Updated IVF index centroids stats",
                "index"_attr = _entry->descriptor()->indexName(),
                "version"_attr = savingVersion,
                "savedCentroids"_attr = saved);
    _savedVersion = savingVersion;
    return Status::OK();
}

Status VectorIndexIVF::_loadCentroids(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    dassert(!(_cluster->isReady()));
    BufBuilder keyBuffer;
    auto cursor = interface->newCursor(opCtx, true);
    cursor->setEndPosition(BSON("" << kCentroidEnd), false);
    // move to first
    auto keyStringVersion = interface->getKeyStringVersion();
    KeyString::Builder firstKeyStringBuilder(
            keyStringVersion,
            BSON("" << kCentroidBegin),
            Ordering::allAscending(),
            KeyString::Discriminator::kExclusiveBefore
    );
    auto firstKeyString = firstKeyStringBuilder.getValueCopy();
    size_t count = 0;
    auto res = cursor->seekForKeyString(firstKeyString);
    while (res) {
        // check prefix and extract index of centroid
        auto checkRes = _checkCentroid(res->keyString);
        if (!checkRes.isOK()) {
            return checkRes.getStatus();
        }
        int32_t index = checkRes.getValue().first;
        const void* extraInfo = checkRes.getValue().second;
        if (nullptr == extraInfo) {
            break;
        }
        _cluster->setCentroidRawData(index, extraInfo);
        uint64_t numPoints = *((const uint64_t*)((const char*)extraInfo + _cluster->getCentroidSize()));
        _cluster->getStats(index).numPoints.store(numPoints);
        ++count;
        res = cursor->nextKeyString();
    }
    if (count != _cluster->getNumClusters()) {
        return Status(
            ErrorCodes::InternalError,
            str::stream() << "Invalid number of centroids " << count
                          << ", expecting " << _cluster->getNumClusters()
        );
    }
    _cluster->setReady(true);
    LOGV2_INFO(7000088,
               "Loaded IVF index centroids",
               "index"_attr = _entry->descriptor()->indexName(),
               "nList"_attr = _nList,
               "numClusters"_attr = _cluster->getNumClusters());
    return Status::OK();
}

StatusWith<VectorIndexIVF::CentroidVector>
VectorIndexIVF::_checkCentroid(const KeyString::Value& keyString) const {
    BSONObjBuilder keyBuilder;
    KeyString::toBsonSafe(
        keyString.getBuffer(),
        keyString.getSize(),
        Ordering::allAscending(),
        keyString.getTypeBits(),
        keyBuilder
    );
    auto bsonKey = keyBuilder.done();
    int32_t index = bsonKey.firstElement().numberInt();
    if (index >= 0) {
        return {std::make_pair(index, nullptr)};
    }
    index -= kCentroidBegin;
    if (index >= (int32_t)(_cluster->getNumClusters())) {
        return Status(
            ErrorCodes::InternalError,
            str::stream() << "Invalid index of centroids " << index
                          << ", expecting less than " << _cluster->getNumClusters()
        );
    }
    // get value of centroid
    auto extraInfo = keyString.getExtraInfo();
    if (extraInfo.remaining() != _cluster->getCentroidSize() + sizeof(uint64_t)) {
        return Status(
            ErrorCodes::InternalError,
            str::stream() << "Invalid size of centroid " << extraInfo.remaining()
                          << ", expecting " << (_cluster->getCentroidSize() + sizeof(uint64_t))
        );
    }
    return {std::make_pair(index, extraInfo.pos())};
}

size_t VectorIndexIVF::_searchCluster(
    OperationContext* opCtx,
    VectorSearchContextIVF& context,
    int32_t index,
    size_t limit,
    std::priority_queue<std::pair<float, RecordId>>& res,
    const std::unique_ptr<SortedDataInterface> &interface
) const {
    size_t searched = 0;
    auto cursor = interface->newCursor(opCtx, true);
    cursor->setEndPosition(BSON("" << index + 1), false);
    // move to first
    auto keyStringVersion = interface->getKeyStringVersion();
    KeyString::Builder firstKeyStringBuilder(
            keyStringVersion,
            BSON("" << index),
            Ordering::allAscending(),
            KeyString::Discriminator::kExclusiveBefore
    );
    auto firstKeyString = firstKeyStringBuilder.getValueCopy();
    float lowBound = std::numeric_limits<float>::max();
    BufBuilder keyBuffer;
    auto ks = cursor->seekForKeyString(firstKeyString);
    while (ks) {
        auto& keyString = ks->keyString;
        if (!context.isFiltered(ks->loc)) {
            auto extraInfo = keyString.getExtraInfo();
            float dist = _space->calcDist(
                extraInfo.pos(),
                context.getQueryVector().getRawData()
            );
            if (dist < lowBound) {
                res.push({dist, ks->loc});
                if (res.size() > limit) {
                    res.pop();
                    lowBound = res.top().first;
                }
            }
            ++searched;
        }
        // move to next
        ks = cursor->nextKeyString();
    }
    return searched;
}

}  // namespace mongo
