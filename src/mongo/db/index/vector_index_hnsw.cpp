/**
 *    Copyright (C) 2024-present SequoiaDB Ltd.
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

#include "mongo/db/index/vector_index_hnsw.h"

#include <boost/filesystem/operations.hpp>
#include <iomanip>
#include <typeinfo>

#include "mongo/db/index/vector_index/space/space_interface.h"
#include "mongo/db/index/vector_access_method.h"
#include "mongo/db/index/vector_index_gen.h"
#include "mongo/db/storage/kv/kv_engine.h"
#include "mongo/db/repl/replication_coordinator.h"
#include "mongo/logv2/log.h"


namespace mongo {

namespace {
// Define failpoint for HNSWIndex insert, remove and update operations
MONGO_FAIL_POINT_DEFINE(afterInsertHNSWVectorIndex);
MONGO_FAIL_POINT_DEFINE(afterRemoveHNSWVectorIndex);
MONGO_FAIL_POINT_DEFINE(afterUpdateHNSWVectorIndex);
MONGO_FAIL_POINT_DEFINE(crashAfterPrepareRebuildHNSW);
MONGO_FAIL_POINT_DEFINE(crashDuringRebuildHNSW);
MONGO_FAIL_POINT_DEFINE(useHNSWStorageFormat0);
MONGO_FAIL_POINT_DEFINE(hangMonitorFlushCache);

struct ChangeForOneIndex {
    VectorIndexHNSW::HNSWNodeIDSet _createdNodeIDSet;
    VectorIndexHNSW::HNSWNodeIDSet _deletedNodeIDSet;
    VectorIndexHNSW::HNSWNodeIDMap _updatedNodeIDMap;
};

static const std::string kOplogTimestamp = "oplog_timestamp";
static const std::string kInnerVersion = "inner_version";
static const std::string kStorageInfo = "duration_info";
static const std::string kStorageFormat = "storage_format";
static const std::string kDurationVersion = "duration_version";
static const std::string kDurationCount = "duration_count";
static const std::string kHNSWExtraInfoField = "hnsw";
static const std::string kOffsetLevel0 = "offset_level_0";
static const std::string kMaxElements = "max_elements";
static const std::string kCurElementCount = "cur_element_count";
static const std::string kSizeDataPerElement = "size_data_per_element";
static const std::string kLabelOffset = "label_offset";
static const std::string kOffsetData = "offset_data";
static const std::string kMaxLevel = "max_level";
static const std::string kEnterpointNode = "enterpoint_node";
static const std::string kMaxM = "max_m";
static const std::string kMaxM0 = "max_m_0";
static const std::string kM = "m";
static const std::string kMult = "mult";
static const std::string kEfConstruction = "ef_construction";

static const int32_t kVectorPrefixKey = 0;
static const int32_t kLinksPrefixKey = 1;

static const VectorIndexHNSW::HNSWNodeIDSet kEmptyNodeIDSet;
static const ChangeForOneIndex kEmptyChange;

inline std::map<std::string, std::any>
buildIndexMetadata(std::unique_ptr<VectorIndexHNSW::HNSWIndex>& index) {
    std::map<std::string, std::any> hnswExtraInfo;
    hnswExtraInfo[kOffsetLevel0] = std::to_string(index->level0_offset_);
    hnswExtraInfo[kMaxElements] = std::to_string(index->max_elements_);
    hnswExtraInfo[kCurElementCount] = std::to_string(index->cur_element_count_);
    hnswExtraInfo[kSizeDataPerElement] = std::to_string(index->size_data_per_element_);
    hnswExtraInfo[kLabelOffset] = std::to_string(index->label_offset_);
    hnswExtraInfo[kOffsetData] = std::to_string(index->data_offset_);
    hnswExtraInfo[kMaxLevel] = std::to_string(index->maxlevel_);
    hnswExtraInfo[kEnterpointNode] = std::to_string(index->enterpoint_node_);
    hnswExtraInfo[kMaxM] = std::to_string(index->maxM_);
    hnswExtraInfo[kMaxM0] = std::to_string(index->maxM0_);
    hnswExtraInfo[kM] = std::to_string(index->M_);
    hnswExtraInfo[kMult] = std::to_string(index->mult_);
    hnswExtraInfo[kEfConstruction] = std::to_string(index->ef_construction_);
    return hnswExtraInfo;
}

} // namespace

class VectorIndexHNSW::VectorSearchContextHNSW : public VectorIndexInterface::VectorSearchContext {
public:
    VectorSearchContextHNSW(
        vector_index::Vector &&query,
        const VectorSearchSpec& request,
        long long limit
    )
    : VectorIndexInterface::VectorSearchContext(
        std::move(query),
        request,
        limit
    ) {
        _candidates = limit;
        if (request.getNumCandidates()) {
            _candidates = std::max<long long>(
                    _candidates,
                    request.getNumCandidates()->coerceToLong()
            );
        }
    }

    virtual ~VectorSearchContextHNSW() = default;

    long long getCandidates() const {
        return _candidates;
    }

    void addFilterSet(hnswlib::labeltype label) {
        if (_request.getFilter()) {
            _filter.addFilteredLabel(label);
        }
    }

    hnswlib::BaseFilterFunctor* getFilter() {
        if (_request.getFilter()) {
            return &_filter;
        }
        return nullptr;
    }

protected:
    long long _candidates = 0;
    hnswlib::LabelFilterFunctor _filter;
};

// Pending changes for vector search index
class VectorIndexHNSW::VectorIndexHNSWChange : public RecoveryUnit::Change {
public:
    void commit(boost::optional<Timestamp> commitTime) override {
        // get current timestamp if not given
        if (!commitTime) {
            commitTime = Timestamp(hnswlib::kMinTimestamp);
        }
        Timestamp ts = commitTime.get();
        for (auto& [entry, change] : _changes) {
            auto am = entry->accessMethod();
            auto vecAM = dynamic_cast<VectorAccessMethod*>(am);
            if (!vecAM) {
                continue;
            }
            auto indexPtr = vecAM->getInterface();
            auto indexHNSW = dynamic_cast<VectorIndexHNSW*>(indexPtr.get());
            if (!indexHNSW) {
                continue;
            }
            indexHNSW->commitForCreatedIDSet(change._createdNodeIDSet, ts);
            indexHNSW->commitForDeletedIDSet(change._deletedNodeIDSet, ts);
            ++indexHNSW->_innerVersion;
        }
        _changes.clear();
    }

    void rollback() override {
        for (auto& [entry, change] : _changes) {
            auto am = entry->accessMethod();
            auto vecAM = dynamic_cast<VectorAccessMethod*>(am);
            if (!vecAM) {
                continue;
            }
            auto indexPtr = vecAM->getInterface();
            auto indexHNSW = dynamic_cast<VectorIndexHNSW*>(indexPtr.get());
            if (!indexHNSW) {
                continue;
            }
            indexHNSW->rollbackForCreatedIDSet(change._createdNodeIDSet);
            indexHNSW->rollbackForDeletedIDSet(change._deletedNodeIDSet);
            indexHNSW->rollbackForUpdatedIDMap(change._updatedNodeIDMap);
            ++indexHNSW->_innerVersion;
        }
        _changes.clear();
    }

    void addCreatedNodeID(const IndexCatalogEntry *entry, hnswlib::tableint nodeID) {
        auto& change = _getChangeForIndex(entry);
        change._createdNodeIDSet.insert(nodeID);
    }

    void addDeletedNodeID(const IndexCatalogEntry *entry, hnswlib::tableint nodeID) {
        auto& change = _getChangeForIndex(entry);
        change._deletedNodeIDSet.insert(nodeID);
    }

    void addUpdatedNodeID(const IndexCatalogEntry *entry,
                          hnswlib::labeltype label,
                          hnswlib::tableint oldNodeID,
                          hnswlib::tableint newNodeID) {
        auto& change = _getChangeForIndex(entry);
        change._deletedNodeIDSet.insert(oldNodeID);
        change._createdNodeIDSet.insert(newNodeID);
        change._updatedNodeIDMap.insert(std::make_pair(label, oldNodeID));
    }

    const ChangeForOneIndex& getChangeForIndex(const IndexCatalogEntry* entry) {
        auto iter = _changes.find(entry);
        if (iter != _changes.end()) {
            return iter->second;
        }
        return kEmptyChange;
    }

private:
    ChangeForOneIndex& _getChangeForIndex(const IndexCatalogEntry* entry) {
        auto iter = _changes.find(entry);
        if (iter == _changes.end()) {
            iter = _changes.insert(std::make_pair(entry, ChangeForOneIndex())).first;
        }
        return iter->second;
    }

private:
    std::map<const IndexCatalogEntry*, ChangeForOneIndex> _changes;
};

VectorIndexHNSW::VectorIndexHNSW(const IndexCatalogEntry* entry,
                                 const VectorSearchDefinition& definition)
: VectorIndexInterface(entry, definition) {
    auto index = _createIndex(definition);
    uassert(ErrorCodes::InternalError, "Out of memory while building hnsw index", index);
    _index.swap(index);
}

VectorIndexHNSW::~VectorIndexHNSW() {
}

Status VectorIndexHNSW::insert(
    OperationContext* opCtx,
    const CollectionPtr& collection,
    const vector_index::Vector &vec,
    const RecordId& loc,
    const InsertDeleteOptions& options,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    bool isRUActive = opCtx->recoveryUnit()->isActive();
    hnswlib::timestamp createdTS = isRUActive ? hnswlib::kInvalidTimestamp : hnswlib::kMinTimestamp;
    std::shared_lock<std::shared_mutex> sLock(_writeLock);
    auto nodeIDRes = _insert(vec, loc, sLock, false, createdTS);
    if (!nodeIDRes.isOK()) {
        return nodeIDRes.getStatus();
    }
    hnswlib::tableint nodeID = nodeIDRes.getValue();
    if (isRUActive) {
        auto change = opCtx->recoveryUnit()->getUniqueChange<VectorIndexHNSWChange>();
        invariant(change);
        change->addCreatedNodeID(_entry, nodeID);
    }
    auto res = _insertVectorToDisk(opCtx, loc, nodeID, interface);
    if (!res.isOK()) {
        return res;
    }
    if (_indexType == IndexType::INDEX_SPARSE_VECTOR) {
        vector_index::SparseVectorView sparseView(vec);
        uint32_t maxDim = sparseView.getMaxDim();
        uint32_t nonZeroDim = sparseView.getNonZeroDim();
        _sparseVectorStats.onInsert(maxDim, nonZeroDim);
        if (isRUActive) {
            opCtx->recoveryUnit()->onRollback(
                [this, maxDim, nonZeroDim]() {
                    _sparseVectorStats.onDelete(maxDim, nonZeroDim);
                }
            );
        }
    }

    if (MONGO_unlikely(afterInsertHNSWVectorIndex.shouldFail())) {
        return Status(ErrorCodes::InternalError,
                      "FailPoint on afterInsertHNSWVectorIndex");
    }
    return Status::OK();
}

Status VectorIndexHNSW::insertForRebuild(
    OperationContext* opCtx,
    const vector_index::Vector &vec,
    const RecordId& loc,
    bool replaceOnDuplicated,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    std::shared_lock<std::shared_mutex> sLock(_writeLock);
    auto nodeIDRes = _insert(vec, loc, sLock, replaceOnDuplicated, hnswlib::kMinTimestamp);
    if (!nodeIDRes.isOK()) {
        return nodeIDRes.getStatus();
    }
    hnswlib::tableint nodeID = nodeIDRes.getValue();
    if (MONGO_unlikely(crashDuringRebuildHNSW.shouldFail())) {
        invariant(false, "crashDuringRebuildHNSW fail point");
    }
    auto res = _insertVectorToDisk(opCtx, loc, nodeID, interface);
    if (!res.isOK()) {
        return res;
    }
    if (_indexType == IndexType::INDEX_SPARSE_VECTOR) {
        vector_index::SparseVectorView sparseView(vec);
        uint32_t maxDim = sparseView.getMaxDim();
        uint32_t nonZeroDim = sparseView.getNonZeroDim();
        _sparseVectorStats.onInsert(maxDim, nonZeroDim);
    }
    return Status::OK();
}

Status VectorIndexHNSW::optimizeForRebuild(OperationContext* opCtx) {
    std::unique_lock<std::timed_mutex> lk(_metadataLock);
    std::unique_lock<std::shared_mutex> lockWrite(_writeLock);
    std::unique_lock<std::shared_mutex> lockRead(_readLock);
    _index->repairUnreachable();
    return Status::OK();
}

Status VectorIndexHNSW::commitRebuild(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    std::unique_lock<std::timed_mutex> lk(_metadataLock);
    std::unique_lock<std::shared_mutex> lockWrite(_writeLock);
    std::unique_lock<std::shared_mutex> lockRead(_readLock);

    LOGV2_INFO(
        7000306,
        "Begin to commit rebuild HNSW index",
        "index"_attr = _entry->descriptor()->indexName(),
        "storageFormat"_attr = _index->storage_format_
    );

    DurationContext durationContext = _getOrCreateDurationContext(true, true);
    IndexCacheFlushStats stats;

    switch (_index->storage_format_) {
        case HNSWIndex::kStorageV0: {
            Status status = _saveDataV0(opCtx, interface, _index, stats);
            if (!status.isOK()) {
                return status;
            }
            break;
        }
        case HNSWIndex::kStorageV1: {
            Status status = _saveIncrementalV1(
                opCtx, interface, _index, durationContext, 0, stats);
            if (!status.isOK()) {
                uasserted(ErrorCodes::InternalError, status.reason());
            }
            if (!durationContext.isFinished()) {
                return Status(
                    ErrorCodes::InternalError,
                    "Should finish duration context after save incremental"
                );
            }
            break;
        }
        default: {
            return Status(
                ErrorCodes::InternalError,
                str::stream()
                    << "Invalid storage version: "
                    << _index->storage_format_
            );
        }
    }

    _commitDurationContext(opCtx, durationContext);
    _serviceActived = true;

    LOGV2_INFO(
        7000307,
        "HNSW index service is actived after rebuild commit",
        "index"_attr = _entry->descriptor()->indexName(),
        "storageFormat"_attr = _index->storage_format_,
        "durationVersion"_attr = _index->duration_version_,
        "durationCount"_attr = _index->duration_count_,
        "currentVersion"_attr = _index->current_version_,
        "oplogTimestamp"_attr = _oplogTimestamp
    );

    return Status::OK();
}

void VectorIndexHNSW::remove(
    OperationContext* opCtx,
    const CollectionPtr& collection,
    const RecordId& loc,
    const InsertDeleteOptions& options,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    bool isRUActive = opCtx->recoveryUnit()->isActive();
    hnswlib::timestamp deletedTS = isRUActive ? hnswlib::kInvalidTimestamp : hnswlib::kMinTimestamp;
    std::shared_lock<std::shared_mutex> slock(_writeLock);
    hnswlib::tableint nodeID = _index->getLabelManager().getInternalId(loc.getLong());
    _index->removePoint(nodeID, deletedTS);
    if (isRUActive) {
        auto change = opCtx->recoveryUnit()->getUniqueChange<VectorIndexHNSWChange>();
        invariant(change);
        change->addDeletedNodeID(_entry, nodeID);
    }
    Status status = _updateVectorToDisk(opCtx, loc, nodeID, interface);
    if (!status.isOK()) {
        return;
    }
    if (_indexType == IndexType::INDEX_SPARSE_VECTOR) {
        vector_index::SparseVectorView sparseView(
            _space->getType(), _index->getDataByInternalId(nodeID));
        uint32_t maxDim = sparseView.getMaxDim();
        uint32_t nonZeroDim = sparseView.getNonZeroDim();
        _sparseVectorStats.onDelete(maxDim, nonZeroDim);
        if (isRUActive) {
            opCtx->recoveryUnit()->onRollback(
                [this, maxDim, nonZeroDim]() {
                    _sparseVectorStats.onInsert(maxDim, nonZeroDim);
                }
            );
        }
    }
    ++_innerVersion;
    if (MONGO_unlikely(afterRemoveHNSWVectorIndex.shouldFail())) {
        uassert(ErrorCodes::InternalError,
                "FailPoint on afterRemoveHNSWVectorIndex", false);
    }
}

Status VectorIndexHNSW::update(
    OperationContext* opCtx,
    const CollectionPtr& collection,
    const vector_index::Vector &vec,
    const RecordId& loc,
    const InsertDeleteOptions& options,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    const auto& [createdIDSet, deletedIDSet] = _getChangedNodeIDSet(opCtx);
    bool inplaceUpdate = false;
    hnswlib::tableint deletedNodeID = 0, createdNodeID = 0;
    bool isRUActive = opCtx->recoveryUnit()->isActive();
    hnswlib::timestamp createdTS = isRUActive ? hnswlib::kInvalidTimestamp : hnswlib::kMinTimestamp;
    hnswlib::timestamp deletedTS = isRUActive ? hnswlib::kInvalidTimestamp : hnswlib::kMinTimestamp;
    uint32_t oldMaxDim = 0, oldNonZeroDim = 0;
    std::shared_lock<std::shared_mutex> sLock(_writeLock);
    while (true) {
        try {
            deletedNodeID = _index->getLabelManager().getInternalId(loc.getLong());
            if (_indexType == IndexType::INDEX_SPARSE_VECTOR) {
                vector_index::SparseVectorView sparseView(
                    _space->getType(),
                    _index->getDataByInternalId(deletedNodeID));
                oldMaxDim = sparseView.getMaxDim();
                oldNonZeroDim = sparseView.getNonZeroDim();
            }
            if (isRUActive && createdIDSet.count(deletedNodeID) > 0) {
                // node is created by current recovery unit
                if (_index->replacePoint(vector_index::VectorView(vec), loc.getLong())) {
                    inplaceUpdate = true;
                }
            }
            if (!inplaceUpdate) {
                createdNodeID = _index->addPoint(vector_index::VectorView(vec), loc.getLong(), createdTS);
                _index->removePoint(deletedNodeID, deletedTS);
            }
        } catch (HNSWIndex::resize_error& e) {
            sLock.unlock();
            Status status = _resize(e.cur_max_elements_);
            if (!status.isOK()) {
                return status;
            }
            sLock.lock();
            continue;
        } catch (vector_index::VectorIndexAllocError& e) {
            if (e._limitReached) {
                return Status(
                    ErrorCodes::ExceededMemoryLimit,
                    "Failed to update HNSW index, reached vector index cache limit"
                );
            } else {
                return Status(
                    ErrorCodes::InternalError,
                    "Failed to update HNSW index, out of memory"
                );
            }
        }
        break;
    }
    if (!inplaceUpdate) {
        if (isRUActive) {
            auto change = opCtx->recoveryUnit()->getUniqueChange<VectorIndexHNSWChange>();
            invariant(change);
            change->addUpdatedNodeID(_entry, loc.getLong(), deletedNodeID, createdNodeID);
        }
        Status status = _insertVectorToDisk(opCtx, loc, createdNodeID, interface);
        if (!status.isOK()) {
            return status;
        }
        status = _updateVectorToDisk(opCtx, loc, deletedNodeID, interface);
        if (!status.isOK()) {
            return status;
        }
    } else {
        Status status = _updateVectorToDisk(opCtx, loc, deletedNodeID, interface);
        if (!status.isOK()) {
            return status;
        }
    }
    if (_indexType == IndexType::INDEX_SPARSE_VECTOR) {
        vector_index::SparseVectorView sparseView(vec);
        uint32_t newMaxDim = sparseView.getMaxDim();
        uint32_t newNonZeroDim = sparseView.getNonZeroDim();
        _sparseVectorStats.onUpdate(
            oldMaxDim, newMaxDim, oldNonZeroDim, newNonZeroDim);
        if (isRUActive) {
            opCtx->recoveryUnit()->onRollback(
                [this, oldMaxDim, newMaxDim, oldNonZeroDim, newNonZeroDim]() {
                    _sparseVectorStats.onUpdate(
                        newMaxDim, oldMaxDim, newNonZeroDim, oldNonZeroDim);
                }
            );
        }
    }
    ++_innerVersion;
    if (MONGO_unlikely(afterUpdateHNSWVectorIndex.shouldFail())) {
        return Status(ErrorCodes::InternalError,
                      "FailPoint on afterUpdateHNSWVectorIndex");
    }
    return Status::OK();
}

std::unique_ptr<VectorIndexInterface::VectorSearchContext>
VectorIndexHNSW::createSearchContext(
    vector_index::Vector &&query,
    const VectorSearchSpec& request,
    long long limit
) {
    std::unique_ptr<VectorSearchContext> res;
    if (_quantizer) {
        dassert(_indexType == IndexType::INDEX_VECTOR);
        dassert(_definition.getNumDimensions());
        vector_index::DenseVector denseQuery(
            std::move(query), _definition.getNumDimensions().get_value_or(1));
        _quantizer->encode(denseQuery);
        res = std::make_unique<VectorSearchContextHNSW>(
            std::move(denseQuery), request, limit);
    } else {
        res = std::make_unique<VectorSearchContextHNSW>(
            std::move(query), request, limit);
    }
    uassert(ErrorCodes::InternalError,
        str::stream() << "Out of memory while creating HNSW search context",
        res);
    return res;
}

VectorIndexInterface::SearchResult
VectorIndexHNSW::search(
    OperationContext* opCtx,
    VectorIndexInterface::VectorSearchContext& context,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    auto& hnswContext = dynamic_cast<VectorSearchContextHNSW&>(context);
    size_t limit = hnswContext.getRuntimeLimit();
    size_t candidates = hnswContext.getCandidates();

    const auto& [createdIDSet, deletedIDSet] = _getChangedNodeIDSet(opCtx);
    auto ts = opCtx->recoveryUnit()->getPointInTimeReadTimestamp(opCtx);
    hnswlib::timestamp readTs = hnswlib::kMaxTimestamp;
    if (ts) {
        readTs = ts->asULL() ;
    }

    std::priority_queue<std::tuple<float, hnswlib::labeltype>> res;
    {
        std::shared_lock<std::shared_mutex> lock(_readLock);
        if (hnswContext.isExtract()) {
            // use brute force search, no need to use candidates
            res = _index->searchKnnBF(
                context.getQueryVectorView(),
                limit,
                createdIDSet,
                deletedIDSet,
                readTs,
                hnswContext.getFilter()
            );
        } else {
            res = _index->searchKnn(
                context.getQueryVectorView(),
                candidates,
                createdIDSet,
                deletedIDSet,
                readTs,
                hnswContext.getFilter()
            );
        }
    }

    VectorIndexInterface::SearchResult result;
    while (res.size() > 0) {
        auto r = res.top();
        float dist = std::get<0>(r);
        hnswlib::labeltype label = std::get<1>(r);
        // normalize distance to score
        result.push({_space->toScore(dist), RecordId(label)});
        hnswContext.addFilterSet(label);
        res.pop();
    }

    return result;
}

bool VectorIndexHNSW::flushCache(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface,
    bool isMonitorClient,
    size_t batchSize,
    IndexCacheFlushStats& flushStats
) {
    if (MONGO_unlikely(isMonitorClient)) {
        if (MONGO_unlikely(hangMonitorFlushCache.shouldFail())) {
            LOGV2_INFO(
                7000383,
                "hangMonitorFlushCache",
                "indexName"_attr = _entry->descriptor()->indexName()
            );
            hangMonitorFlushCache.pauseWhileSet(opCtx);
        }
    }
    bool restart = false;
    std::unique_lock<std::timed_mutex> lk(_metadataLock, std::defer_lock);
    if (isMonitorClient) {
        // try lock for one second
        if (!lk.try_lock_for(std::chrono::seconds(1))) {
            return false;
        }
    } else {
        invariant(0 == batchSize);
        restart = true;
        lk.lock();
    }
    // disallow write, but allow read during save
    std::unique_lock<std::shared_mutex> lockWrite(_writeLock);
    std::shared_lock<std::shared_mutex> sharedLockWrite(_writeLock, std::defer_lock);
    std::shared_lock<std::shared_mutex> lockRead(_readLock);

    DurationContext durationContext = _getOrCreateDurationContext(restart);
    if (!durationContext.hasChanges()) {
        _commitDurationContext(opCtx, durationContext);
        LOGV2_DEBUG(
            7000347,
            1,
            "Skip flush unchanged HNSW index cache",
            "index"_attr = _entry->descriptor()->indexName(),
            "definition"_attr = _entry->descriptor()->getVectorSearchDefinition(),
           "oplog timestamp"_attr = _oplogTimestamp
        );
        return true;
    }
    LOGV2_DEBUG(
        7000348,
        1,
        "Begin to flush HNSW index cache",
        "index"_attr = _entry->descriptor()->indexName(),
        "storageFormat"_attr = _index->storage_format_
    );

    bool isFinished = false;
    switch (_index->storage_format_) {
        case HNSWIndex::kStorageV0: {
            if (!isMonitorClient || _serviceActived) {
                Status status = _saveDataV0(opCtx, interface, _index, flushStats);
                if (!status.isOK()) {
                    uasserted(ErrorCodes::InternalError, status.reason());
                }
            }
            durationContext.setFinished();
            break;
        }
        case HNSWIndex::kStorageV1: {
            lockWrite.unlock();
            sharedLockWrite.lock();
            Status status = _saveIncrementalV1(
                opCtx, interface, _index, durationContext, batchSize, flushStats);
            if (!status.isOK()) {
                uasserted(ErrorCodes::InternalError, status.reason());
            }
            break;
        }
        default: {
            uasserted(ErrorCodes::InternalError,
                      str::stream() << "Invalid storage version: "
                                    << _index->storage_format_);
        }
    }

    if (durationContext.isFinished()) {
        _commitDurationContext(opCtx, durationContext);
        isFinished = true;
    } else {
        _pauseDurationContext(durationContext);
        isFinished = false;
    }

    LOGV2_DEBUG(
        7000349,
        2,
        "Finished to flush HNSW index cache",
        "index"_attr = _entry->descriptor()->indexName(),
        "storageFormat"_attr = _index->storage_format_,
        "durationVersion"_attr = _index->duration_version_,
        "durationCount"_attr = _index->duration_count_,
        "currentVersion"_attr = _index->current_version_,
        "oplogTimestamp"_attr = _oplogTimestamp,
        "targetCount"_attr = durationContext._targetCount,
        "finishedCount"_attr = isFinished ? durationContext._targetCount : durationContext._pausedCount,
        "finished"_attr = isFinished
    );

    return isFinished;
}

StatusWith<VectorIndexInterface::VectorIndexMetadataDigest>
VectorIndexHNSW::_loadMetadataImpl(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface,
    std::map<std::string, std::any>& quantizerInfo
) {
    std::unique_lock<std::timed_mutex> lk(_metadataLock);
    std::unique_lock<std::shared_mutex> lockWrite(_writeLock);
    std::unique_lock<std::shared_mutex> lockRead(_readLock);
    _index->clear();
    // load metadata
    auto res = _loadMetadata(opCtx);
    if (!res.isOK()) {
        return res.getStatus();
    }
    quantizerInfo = _quantizerInfo;
    return res;
}

Status VectorIndexHNSW::loadCache(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    std::unique_lock<std::timed_mutex> lk(_metadataLock);
    std::unique_lock<std::shared_mutex> lockWrite(_writeLock);
    std::unique_lock<std::shared_mutex> lockRead(_readLock);

    switch (_index->storage_format_) {
        case HNSWIndex::kStorageV0: {
            Status status = _loadDataV0(opCtx, interface);
            if (!status.isOK()) {
                return status;
            }
            break;
        }
        case HNSWIndex::kStorageV1: {
            Status status = _loadDataV1(opCtx, interface);
            if (!status.isOK()) {
                return status;
            }
            break;
        }
        default: {
            return Status(
                ErrorCodes::InternalError,
                str::stream() << "Invalid storage version: " << _index->storage_format_
            );
        }
    }
    _serviceActived = true;
    LOGV2_INFO(
        7000051,
        "HNSW index service is actived after cache loaded",
        "index"_attr = _entry->descriptor()->indexName()
    );
    return Status::OK();
}

void VectorIndexHNSW::_truncateImpl(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    std::unique_lock<std::timed_mutex> lk(_metadataLock);
    std::unique_lock<std::shared_mutex> lockWrite(_writeLock);
    std::unique_lock<std::shared_mutex> lockRead(_readLock);
    auto index = _createIndex(_definition);
    uassert(ErrorCodes::InternalError, "Out of memory while building hnsw index", index);
    _index.swap(index);
    ++_innerVersion;
}

Status VectorIndexHNSW::_prepareAsEmptyImpl(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface>& interface,
    const CollectionPtr& collection) {
    std::unique_lock<std::timed_mutex> lk(_metadataLock);
    std::unique_lock<std::shared_mutex> lockWrite(_writeLock);
    std::unique_lock<std::shared_mutex> lockRead(_readLock);
    _serviceActived = true;
    LOGV2_INFO(
        7000309,
        "HNSW index service is actived with empty collection",
        "index"_attr = _entry->descriptor()->indexName()
    );
    return Status::OK();
}

Status VectorIndexHNSW::_prepareRebuildImpl(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface>& interface,
    const CollectionPtr& collection) {
    if (MONGO_unlikely(crashAfterPrepareRebuildHNSW.shouldFail())) {
        invariant(false, "crashAfterPrepareRebuildHNSW fail point");
    }
    return Status::OK();
}

Status VectorIndexHNSW::_prepareFromMetadataImpl(
    OperationContext* opCtx,
    const VectorIndexMetadata& metadata
) {
    if (metadata.getIndexMetadata()) {
        return Status(ErrorCodes::InternalError, "Index metadata is not empty");
    }
    return Status::OK();
}

Status VectorIndexHNSW::_prepareFromMetadataImpl(
    OperationContext* opCtx,
    const VectorIndexCentroid& centroid,
    vector_index::ClusterInitContext& context
) {
    return Status(
        ErrorCodes::InternalError,
        "HNSW index does not support centroid data"
    );
}

Status VectorIndexHNSW::_prepareFromMetadataImplDone(
    OperationContext* opCtx,
    const VectorIndexMetadata& metadata,
    const vector_index::ClusterInitContext& context
) {
    if (context.initedCentroids > 0) {
        return Status(
            ErrorCodes::InternalError,
            "HNSW index does not support centroid data"
        );
    }
    return Status::OK();
}

Status VectorIndexHNSW::_saveMetadataImpl(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface>& interface,
    const CollectionPtr& collection,
    const std::map<std::string, std::any>& quantizerInfo
) {
    std::unique_lock<std::timed_mutex> lk(_metadataLock);
    std::unique_lock<std::shared_mutex> lockWrite(_writeLock);
    std::unique_lock<std::shared_mutex> lockRead(_readLock);
    _quantizerInfo = quantizerInfo;
    if (_index->storage_format_ == HNSWIndex::kStorageV1) {
        {
            std::shared_lock<std::shared_mutex> dcLock(_durationContextLock);
            if (_durationContext) {
                return Status(
                    ErrorCodes::InternalError,
                    "Duration context is not committed"
                );
            }
        }
        DurationContext durationContext = _getOrCreateDurationContext();
        _commitDurationContext(opCtx, durationContext);
    }
    return Status::OK();
}

bool VectorIndexHNSW::isCacheEmpty() const {
    return _index->getCurrentElementCount() == 0;
}

void VectorIndexHNSW::_getStatsImpl(
    OperationContext* opCtx,
    MutableDocument& res,
    bool diagnostic
) {
    auto durationContextSnapshot = _getDurationContextSnapshot();
    std::shared_lock<std::shared_mutex> lockRead(_readLock);
    try {
        BSONObjBuilder builder;
        _buildIndexStats(builder, _index, durationContextSnapshot, diagnostic);
        res["hnswStats"] = Value(builder.obj());
    } catch (std::exception &e) {
        LOGV2_ERROR(5000003,
                    "Failed to get HNSW index stats, unexpected error: {exception}",
                    "exception"_attr = e.what());
    }
}

bool VectorIndexHNSW::_validateExtraKeyImpl(
    const KeyString::Value& keyString,
    IndexExtraValidateResult* result,
    bool firstPass
) const {
    bool res = false;
    switch (_index->storage_format_) {
        case HNSWIndex::kStorageV0:
            res = _validateExtraKeyV0(keyString, result, firstPass);
            break;
        case HNSWIndex::kStorageV1:
            res = _validateExtraKeyV1(keyString, result, firstPass);
            break;
        default:
            break;
    }
    return res;
}

bool VectorIndexHNSW::_validateExtraKeyV0(
    const KeyString::Value& keyString,
    IndexExtraValidateResult* result,
    bool firstPass
) const {
    invariant(_index->storage_format_ == HNSWIndex::kStorageV0);
    BSONObjBuilder keyBuilder;
    KeyString::toBsonSafe(keyString.getBuffer(),
                          keyString.getSize(),
                          Ordering::allAscending(),
                          keyString.getTypeBits(),
                          keyBuilder);
    auto bsonKey = keyBuilder.done();
    hnswlib::tableint id = static_cast<hnswlib::tableint>(bsonKey.firstElement()._numberLong());
    if (id >= _index->getMaxElements()) {
        LOGV2_INFO(7000082,
                   "Invalid id for HNSW index",
                   "index"_attr = _entry->descriptor()->indexName(),
                   "storageFormat"_attr = _index->storage_format_,
                   "keyString"_attr = keyString.toString(),
                   "id"_attr = id);
        return false;
    }

    // get data
    auto reader = keyString.getExtraInfo();

    // load data at level 0
    auto resL0 = reader.skipNoThrow(_index->size_data_per_element_);
    if (!resL0.isOK()) {
        LOGV2_INFO(7000083,
                   "Invalid level 0 data for HNSW index",
                   "index"_attr = _entry->descriptor()->indexName(),
                   "storageFormat"_attr = _index->storage_format_,
                   "keyString"_attr = keyString.toString(),
                   "status"_attr = resL0.getStatus());
        return false;
    }

    // load data at other levels
    auto resLLS = reader.readNoThrow<unsigned int>();
    if (!resLLS.isOK()) {
        LOGV2_INFO(7000084,
                   "Invalid link list size for HNSW index",
                   "index"_attr = _entry->descriptor()->indexName(),
                   "storageFormat"_attr = _index->storage_format_,
                   "keyString"_attr = keyString.toString(),
                   "status"_attr = resLLS.getStatus());
        return false;
    }
    unsigned int linkListSize = resLLS.getValue();
    auto resLL = reader.skipNoThrow(linkListSize);
    if (!resLL.isOK()) {
        LOGV2_INFO(7000085,
                   "Invalid link list data for HNSW index",
                   "index"_attr = _entry->descriptor()->indexName(),
                   "storageFormat"_attr = _index->storage_format_,
                   "keyString"_attr = keyString.toString(),
                   "status"_attr = resLL.getStatus());
        return false;
    }
    if (!reader.atEof()) {
        LOGV2_INFO(7000339,
                   "Invalid extra data for HNSW index, unexpected extra data",
                   "index"_attr = _entry->descriptor()->indexName(),
                   "storageFormat"_attr = _index->storage_format_,
                   "keyString"_attr = keyString.toString());
        return false;
    }
    return true;
}

bool VectorIndexHNSW::_validateExtraKeyV1(
    const KeyString::Value& keyString,
    IndexExtraValidateResult* result,
    bool firstPass
) const {
    invariant(_index->storage_format_ == HNSWIndex::kStorageV1);
    BSONObjBuilder keyBuilder;
    KeyString::toBsonSafe(keyString.getBuffer(),
                          keyString.getSize(),
                          Ordering::allAscending(),
                          keyString.getTypeBits(),
                          keyBuilder);
    auto bsonKey = keyBuilder.done();
    BSONObjIterator iter(bsonKey);
    BSONElement ele = iter.next();
    int32_t keyPrefix = ele._numberInt();
    if (keyPrefix != kVectorPrefixKey && keyPrefix != kLinksPrefixKey) {
        LOGV2_INFO(7000319,
                   "Invalid key prefix for HNSW index",
                   "index"_attr = _entry->descriptor()->indexName(),
                   "storageFormat"_attr = _index->storage_format_,
                   "keyString"_attr = keyString.toString(),
                   "keyPrefix"_attr = keyPrefix);
        return false;
    }
    ele = iter.next();
    hnswlib::tableint id = static_cast<hnswlib::tableint>(ele._numberLong());
    if (id >= _index->getMaxElements()) {
        LOGV2_INFO(7000320,
                   "Invalid id for HNSW index",
                   "index"_attr = _entry->descriptor()->indexName(),
                   "storageFormat"_attr = _index->storage_format_,
                   "keyString"_attr = keyString.toString(),
                   "id"_attr = id);
        return false;
    }
    switch (keyPrefix) {
        case kVectorPrefixKey: {
            if (_indexType == IndexType::INDEX_SPARSE_VECTOR) {
                return _validateExtraKeySparseVectorV1(keyString, id, result, firstPass);
            }
            return _validateExtraKeyVectorV1(keyString, id, result, firstPass);
        }
        case kLinksPrefixKey: {
            return _validateExtraKeyLinksV1(keyString, id, result, firstPass);
        }
        default: {
            break;
        }
    }
    return false;
}

bool VectorIndexHNSW::_validateExtraKeyVectorV1(
    const KeyString::Value& keyString,
    hnswlib::tableint nodeID,
    IndexExtraValidateResult* result,
    bool firstPass
) const {
    invariant(_indexType == IndexType::INDEX_VECTOR);
    invariant(_index->storage_format_ == HNSWIndex::kStorageV1);

    // get data
    auto reader = keyString.getExtraInfo();

    // load vector data
    auto resL0 = reader.skipNoThrow(_index->size_vector_per_element_);
    if (!resL0.isOK()) {
        LOGV2_INFO(7000321,
                   "Invalid vector data for HNSW index",
                   "index"_attr = _entry->descriptor()->indexName(),
                   "storageFormat"_attr = _index->storage_format_,
                   "keyString"_attr = keyString.toString(),
                   "status"_attr = resL0.getStatus());
        return false;
    }

    if (!reader.atEof()) {
        LOGV2_INFO(7000340,
                   "Invalid vector data for HNSW index, unexpected extra data",
                   "index"_attr = _entry->descriptor()->indexName(),
                   "storageFormat"_attr = _index->storage_format_,
                   "keyString"_attr = keyString.toString());
        return false;
    }

    return true;
}

bool VectorIndexHNSW::_validateExtraKeySparseVectorV1(
    const KeyString::Value& keyString,
    hnswlib::tableint nodeID,
    IndexExtraValidateResult* result,
    bool firstPass
) const {
    invariant(_indexType == IndexType::INDEX_SPARSE_VECTOR);
    invariant(_index->storage_format_ == HNSWIndex::kStorageV1);

    // get data
    auto reader = keyString.getExtraInfo();

    // load sparse vector data
    auto resL0 = reader.skipNoThrow(_index->data_offset_);
    if (!resL0.isOK()) {
        LOGV2_INFO(7000343,
                   "Invalid sparse vector data for HNSW index",
                   "index"_attr = _entry->descriptor()->indexName(),
                   "storageFormat"_attr = _index->storage_format_,
                   "keyString"_attr = keyString.toString(),
                   "status"_attr = resL0.getStatus());
        return false;
    }
    // get non-zero dimension
    if (reader.remaining() < sizeof(uint32_t)) {
        LOGV2_INFO(7000344,
                   "Invalid sparse vector data for HNSW index",
                   "index"_attr = _entry->descriptor()->indexName(),
                   "storageFormat"_attr = _index->storage_format_,
                   "keyString"_attr = keyString.toString());
        return false;
    }
    size_t dataSize = vector_index::SparseVectorView::calcDataSize(_space->getType(), reader.pos());
    auto resData = reader.skipNoThrow(dataSize);
    if (!resData.isOK()) {
        LOGV2_INFO(7000345,
                    "Invalid sparse vector data for HNSW index",
                    "index"_attr = _entry->descriptor()->indexName(),
                    "storageFormat"_attr = _index->storage_format_,
                    "keyString"_attr = keyString.toString(),
                    "status"_attr = resData.getStatus());
        return false;
    }

    if (!reader.atEof()) {
        LOGV2_INFO(7000342,
                   "Invalid sparse vector data for HNSW index, unexpected extra data",
                   "index"_attr = _entry->descriptor()->indexName(),
                   "storageFormat"_attr = _index->storage_format_,
                   "keyString"_attr = keyString.toString());
        return false;
    }

    return true;
}

bool VectorIndexHNSW::_validateExtraKeyLinksV1(
    const KeyString::Value& keyString,
    hnswlib::tableint nodeID,
    IndexExtraValidateResult* result,
    bool firstPass
) const {
    invariant(_index->storage_format_ == HNSWIndex::kStorageV1);

    // get data
    auto reader = keyString.getExtraInfo();

    // load data at level 0
    auto resL0 = reader.skipNoThrow(_index->links_level0_with_version_size_);
    if (!resL0.isOK()) {
        LOGV2_INFO(7000322,
                   "Invalid level 0 data for HNSW index",
                   "index"_attr = _entry->descriptor()->indexName(),
                   "storageFormat"_attr = _index->storage_format_,
                   "keyString"_attr = keyString.toString(),
                   "status"_attr = resL0.getStatus());
        return false;
    }

    uint16_t levels = _index->getLevel(nodeID);
    size_t linkListSize = _index->size_links_per_element_ * levels;
    auto resLL = reader.skipNoThrow(linkListSize);
    if (!resLL.isOK()) {
        LOGV2_INFO(7000323,
                   "Invalid link list data for HNSW index",
                   "index"_attr = _entry->descriptor()->indexName(),
                   "storageFormat"_attr = _index->storage_format_,
                   "keyString"_attr = keyString.toString(),
                   "status"_attr = resLL.getStatus());
        return false;
    }
    if (!reader.atEof()) {
        LOGV2_INFO(7000341,
                   "Invalid link list data for HNSW index, unexpected extra data",
                   "index"_attr = _entry->descriptor()->indexName(),
                   "storageFormat"_attr = _index->storage_format_,
                   "keyString"_attr = keyString.toString());
        return false;
    }
    return true;
}

void VectorIndexHNSW::fullValidate(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface,
    int64_t* numKeys,
    IndexValidateResults* fullResults
) {
    // disallow write
    std::unique_lock<std::shared_mutex> lockRead(_writeLock);
    VectorIndexInterface::fullValidate(opCtx, interface, numKeys, fullResults);
}

void VectorIndexHNSW::close(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    {
        std::unique_lock<std::shared_mutex> dcLock(_durationContextLock);
        _durationContext = boost::none;
    }
    std::unique_lock<std::timed_mutex> lk(_metadataLock);
    std::unique_lock<std::shared_mutex> lockWrite(_writeLock);
    std::unique_lock<std::shared_mutex> lockRead(_readLock);
    _index->clear();
    _serviceActived = false;
    LOGV2_INFO(
        7000314,
        "HNSW index service is deactived",
        "index"_attr = _entry->descriptor()->indexName()
    );
}

void VectorIndexHNSW::commitForCreatedIDSet(const HNSWNodeIDSet& createdIDSet,
                                            const Timestamp& ts) {
    std::shared_lock<std::shared_mutex> sLock(_writeLock);
    hnswlib::timestamp t = ts.asULL();
    for (auto nodeID : createdIDSet) {
        _index->setCreatedTS(nodeID, t);
    }
}

void VectorIndexHNSW::commitForDeletedIDSet(const HNSWNodeIDSet& deletedSet,
                                            const Timestamp& ts) {
    std::shared_lock<std::shared_mutex> sLock(_writeLock);
    hnswlib::timestamp t = ts.asULL();
    for (auto nodeID : deletedSet) {
        _index->setDeletedTS(nodeID, t);
    }
}

void VectorIndexHNSW::rollbackForCreatedIDSet(const HNSWNodeIDSet& createdIDSet) {
    std::shared_lock<std::shared_mutex> sLock(_writeLock);
    for (auto nodeID : createdIDSet) {
        _index->markRolledback(nodeID);
    }
}

void VectorIndexHNSW::rollbackForDeletedIDSet(const HNSWNodeIDSet& deletedSet) {
    std::shared_lock<std::shared_mutex> sLock(_writeLock);
    for (auto nodeID : deletedSet) {
        _index->unmarkDeleted(nodeID);
    }
}

void VectorIndexHNSW::rollbackForUpdatedIDMap(const HNSWNodeIDMap& updatedIDMap) {
    std::shared_lock<std::shared_mutex> sLock(_writeLock);
    for (auto [label, nodeID] : updatedIDMap) {
        _index->getLabelManager().setLabel(label, nodeID);
    }
}

std::tuple<const VectorIndexHNSW::HNSWNodeIDSet&, const VectorIndexHNSW::HNSWNodeIDSet&>
VectorIndexHNSW::_getChangedNodeIDSet(OperationContext* opCtx) {
    VectorIndexHNSWChange* change = opCtx->recoveryUnit()->getUniqueChange<VectorIndexHNSWChange>();
    if (change) {
        auto& changeForIndex = change->getChangeForIndex(_entry);
        return std::make_tuple(std::cref(changeForIndex._createdNodeIDSet),
                               std::cref(changeForIndex._createdNodeIDSet));
    }
    return std::make_tuple(std::cref(kEmptyNodeIDSet), std::cref(kEmptyNodeIDSet));
}

std::unique_ptr<VectorIndexHNSW::HNSWIndex>
VectorIndexHNSW::_createIndex(const VectorSearchDefinition& definition) {
    std::unique_ptr<VectorIndexHNSW::HNSWIndex> res;
    // Start to build hnsw index
    // Maximum number of elements, should be known beforehand
    int max_elements = 32;
    // Tightly connected with internal dimensionality of the data
    // strongly affects the memory consumption
    HNSWOptions options;
    if (definition.getHnswOptions()) {
        options = definition.getHnswOptions().value();
    }
    int M = options.getM();
    // Controls index search speed/build speed tradeoff
    int ef_construction = options.getEfConstruction();

    uint32_t storageVersion = HNSWIndex::kStorageV1;
    if (MONGO_unlikely(useHNSWStorageFormat0.shouldFail())) {
        if (_indexType == IndexType::INDEX_VECTOR) {
            LOGV2_INFO(
                7000326,
                "Use HNSW storage format 0",
                "index"_attr = _entry->descriptor()->indexName()
            );
            storageVersion = HNSWIndex::kStorageV0;
        }
    }
    try {
        // Initialize index
        res = std::make_unique<HNSWIndex>(
            _space.get(),
            _indexType == IndexType::INDEX_SPARSE_VECTOR,
            max_elements,
            M,
            ef_construction,
            storageVersion
        );
    } catch (vector_index::VectorIndexAllocError& e) {
        if (e._limitReached) {
            // reached vector index cache limit
            uassert(
                ErrorCodes::ExceededMemoryLimit,
                "Failed to build HNSW index, reached vector index cache limit",
                false
            );
        } else {
            uassert(
                ErrorCodes::InternalError,
                "Failed to build HNSW index, out of memory",
                false
            );
        }
    }
    return res;
}

void VectorIndexHNSW::_saveIndexMetadata(
    OperationContext* opCtx,
    uint64_t innerVersion,
    hnswlib::tableint durationVersion,
    hnswlib::tableint durationCount
) {
    auto engine = opCtx->getServiceContext()->getStorageEngine();
    auto ident = _entry->getIdent();

    std::map<std::string, std::any> extraInfoMap;
    // index metadata
    extraInfoMap[kHNSWExtraInfoField] = buildIndexMetadata(_index);

    // storage info
    switch (_index->storage_format_) {
        case HNSWIndex::kStorageV0:
            _buildStorageInfoV0(opCtx, extraInfoMap, innerVersion);
            break;
        case HNSWIndex::kStorageV1:
            _buildStorageInfoV1(opCtx, extraInfoMap, innerVersion, durationVersion, durationCount);
            break;
        default:
            invariant(false, "Invalid storage version");
    }

    // quantizer info
    if (!_quantizerInfo.empty()) {
        extraInfoMap[kQuantizerField] = _quantizerInfo;
    }

    engine->getEngine()->alterIdentMetadata(
        opCtx,
        ident,
        _entry->descriptor(),
        kVectorIndexField,
        extraInfoMap,
        false
    );
    LOGV2_INFO(
        7000324,
        "Saved metadata for HNSW index",
        "index"_attr = _entry->descriptor()->indexName(),
        "storageFormat"_attr = _index->storage_format_,
        "innerVersion"_attr = innerVersion,
        "durationVersion"_attr = durationVersion,
        "durationCount"_attr = durationCount
    );
}

void VectorIndexHNSW::_buildStorageInfoV0(
    OperationContext* opCtx,
    std::map<std::string, std::any>& extraInfoMap,
    uint64_t innerVersion
) {
    extraInfoMap[kInnerVersion] = std::to_string(innerVersion);
    _oplogTimestamp = _acquireOplogTimestamp(opCtx);
    extraInfoMap[kOplogTimestamp] = std::to_string(_oplogTimestamp.asULL());
}

void VectorIndexHNSW::_buildStorageInfoV1(
    OperationContext* opCtx,
    std::map<std::string, std::any>& extraInfoMap,
    uint64_t innerVersion,
    hnswlib::tableint durationVersion,
    hnswlib::tableint durationCount
) {
    std::map<std::string, std::any> storageInfo;
    storageInfo[kStorageFormat] = std::to_string(_index->storage_format_);
    storageInfo[kDurationVersion] = std::to_string(durationVersion);
    storageInfo[kDurationCount] = std::to_string(durationCount);
    storageInfo[kInnerVersion] = std::to_string(innerVersion);
    _oplogTimestamp = _acquireOplogTimestamp(opCtx);
    storageInfo[kOplogTimestamp] = std::to_string(_oplogTimestamp.asULL());
    extraInfoMap[kStorageInfo] = std::move(storageInfo);
}

Timestamp VectorIndexHNSW::_acquireOplogTimestamp(OperationContext* opCtx) {
    auto replCoord = repl::ReplicationCoordinator::get(opCtx);
    auto myLastCommittedOpTime = replCoord->getLastCommittedOpTime();
    if (0 != myLastCommittedOpTime.getTimestamp().asULL()) {
        return myLastCommittedOpTime.getTimestamp();
    }
    return Timestamp(0);
}

StatusWith<VectorIndexInterface::VectorIndexMetadataDigest>
VectorIndexHNSW::_loadMetadata(OperationContext* opCtx) {
    auto engine = opCtx->getServiceContext()->getStorageEngine();
    auto ident = _entry->getIdent();
    auto res = engine->getEngine()->getExtraInfoFromIdentMetadata(opCtx, ident, kVectorIndexField);
    if (!res.isOK()) {
        return res.getStatus();
    }
    auto& metadata = res.getValue();

    auto& hnswAny = metadata[kHNSWExtraInfoField];
    if (hnswAny.type() != typeid(std::map<std::string, std::any>)){
        return Status(
            ErrorCodes::InternalError,
            str::stream() << "Invalid type of " << kHNSWExtraInfoField
        );
    }
    auto hnswExtraInfo = std::any_cast<std::map<std::string, std::any>>(hnswAny);
    Status status = _loadIndexMetadata(hnswExtraInfo, _index);
    if (!status.isOK()) {
        return status;
    }

    if (metadata.count(kStorageInfo)) {
        status = _loadStorageInfoV1(metadata);
        if (!status.isOK()) {
            return status;
        }
    } else {
        status = _loadStorageInfoV0(metadata);
        if (!status.isOK()) {
            return status;
        }
    }

    _index->postLoadMetadata();
    LOGV2_INFO(
        7000302,
        "Loaded HNSW index metadata",
        "storageFormat"_attr = _index->storage_format_,
        "durationVersion"_attr = _index->duration_version_,
        "durationCount"_attr = _index->duration_count_,
        "maxElements"_attr = _index->getMaxElements(),
        "curElementCount"_attr = _index->getCurrentElementCount(),
        "maxLevel"_attr = _index->getMaxLevel()
    );

    // quantizer info
    if (res.getValue().count(kQuantizerField) > 0) {
        auto& quantizerAny = res.getValue()[kQuantizerField];
        if (quantizerAny.type() != typeid(std::map<std::string, std::any>)){
            return Status(
                ErrorCodes::InternalError,
                str::stream() << "Invalid type of " << kQuantizerField
            );
        }
        _quantizerInfo = std::any_cast<std::map<std::string, std::any>>(quantizerAny);
    }

    VectorIndexMetadataDigest digest;
    digest._savedPoint = _oplogTimestamp;
    digest._hasDurability = _index->storage_format_ > HNSWIndex::kStorageV0;
    return {digest};
}

Status VectorIndexHNSW::_loadIndexMetadata(
    const std::map<std::string, std::any>& hnswExtraInfo,
    std::unique_ptr<VectorIndexHNSW::HNSWIndex>& index
) {
    auto valueRes = getStringFromAnyMap(hnswExtraInfo, kOffsetLevel0);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }

    valueRes = getStringFromAnyMap(hnswExtraInfo, kMaxElements);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }

    valueRes = getStringFromAnyMap(hnswExtraInfo, kCurElementCount);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    index->cur_element_count_ = std::stoul(valueRes.getValue());

    valueRes = getStringFromAnyMap(hnswExtraInfo, kSizeDataPerElement);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }

    valueRes = getStringFromAnyMap(hnswExtraInfo, kLabelOffset);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }

    valueRes = getStringFromAnyMap(hnswExtraInfo, kOffsetData);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }

    valueRes = getStringFromAnyMap(hnswExtraInfo, kMaxLevel);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }

    valueRes = getStringFromAnyMap(hnswExtraInfo, kEnterpointNode);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    index->enterpoint_node_ = std::stoul(valueRes.getValue());

    valueRes = getStringFromAnyMap(hnswExtraInfo, kMaxM);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }

    valueRes = getStringFromAnyMap(hnswExtraInfo, kMaxM0);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }

    valueRes = getStringFromAnyMap(hnswExtraInfo, kM);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    index->M_ = std::stoul(valueRes.getValue());

    valueRes = getStringFromAnyMap(hnswExtraInfo, kMult);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }

    valueRes = getStringFromAnyMap(hnswExtraInfo, kEfConstruction);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    index->ef_construction_ = std::stoul(valueRes.getValue());

    return Status::OK();
}

Status VectorIndexHNSW::_loadStorageInfoV0(
    std::map<std::string, std::any>& extraInfoMap
) {
    // storage version 0
    _index->storage_format_ = HNSWIndex::kStorageV0;

    auto valueRes = getStringFromAnyMap(extraInfoMap, kInnerVersion);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    _innerVersion.store(std::stoul(valueRes.getValue()));

    valueRes = getStringFromAnyMap(extraInfoMap, kOplogTimestamp);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    _oplogTimestamp = Timestamp(std::stoull(valueRes.getValue()));

    return Status::OK();
}

Status VectorIndexHNSW::_loadStorageInfoV1(
    std::map<std::string, std::any>& extraInfoMap
) {
    auto& storageAny = extraInfoMap[kStorageInfo];
    if (storageAny.type() != typeid(std::map<std::string, std::any>)){
        return Status(
            ErrorCodes::InternalError,
            str::stream() << "Invalid type of " << kStorageInfo
        );
    }
    auto storageInfo = std::any_cast<std::map<std::string, std::any>>(storageAny);

    // storage version > 0
    auto valueRes = getStringFromAnyMap(storageInfo, kStorageFormat);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    auto storageFormat = std::stoul(valueRes.getValue());
    if (storageFormat > static_cast<unsigned long>(HNSWIndex::kStorageCurVer)) {
        return Status(
            ErrorCodes::InternalError,
            str::stream() << "Invalid storage version: " << storageFormat
        );
    }
    _index->storage_format_ = static_cast<uint32_t>(storageFormat);

    valueRes = getStringFromAnyMap(storageInfo, kDurationVersion);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    _index->duration_version_ = std::stoul(valueRes.getValue());

    valueRes = getStringFromAnyMap(storageInfo, kDurationCount);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    _index->duration_count_ = std::stoul(valueRes.getValue());

    valueRes = getStringFromAnyMap(storageInfo, kInnerVersion);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    _innerVersion.store(std::stoul(valueRes.getValue()));

    valueRes = getStringFromAnyMap(storageInfo, kOplogTimestamp);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    _oplogTimestamp = Timestamp(std::stoull(valueRes.getValue()));

    return Status::OK();
}

VectorIndexHNSW::DurationContext
VectorIndexHNSW::_getOrCreateDurationContext(bool restart, bool forceChange) {
    std::unique_lock<std::shared_mutex> dcLock(_durationContextLock);
    DurationContext durationContext;
    if (!restart && _durationContext) {
        return _durationContext.get();
    }

    if (forceChange) {
        ++_innerVersion;
    }

    durationContext._savedVersion = _savedVersion;
    durationContext._innerVersion = _innerVersion.load();
    durationContext._lastCount = _index->getDurationCount();
    durationContext._lastVersion = _index->getDurationVersion();
    durationContext._targetCount = _index->getCurrentElementCount();
    durationContext._targetVersion = _index->getCurrentVersion();
    durationContext._targetDirtyCount = _index->getDirtyCount();
    durationContext._stage = DurationStage::kRBVector;

    if (durationContext.hasChanges()) {
        _index->setCurrentVersion(durationContext._targetVersion + 1);
    }

    _durationContext = durationContext;
    return durationContext;
}

void VectorIndexHNSW::_commitDurationContext(
    OperationContext* opCtx,
    const DurationContext& durationContext
) {
    std::unique_lock<std::shared_mutex> dcLock(_durationContextLock);
    _saveIndexMetadata(
        opCtx, durationContext._innerVersion, durationContext._targetVersion, durationContext._targetCount);
    if (durationContext.hasChanges()) {
        _savedVersion = durationContext._innerVersion;
        _index->setDurationVersion(durationContext._targetVersion);
        _index->setDurationCount(durationContext._targetCount);
    }
    _durationContext = boost::none;
}

void VectorIndexHNSW::_pauseDurationContext(const DurationContext& durationContext) {
    std::unique_lock<std::shared_mutex> dcLock(_durationContextLock);
    _durationContext = durationContext;
    ++_durationContext->_pausedTime;
}

StatusWith<size_t> VectorIndexHNSW::_loadDataRoutine(
    const IndexDescriptor* descriptor,
    std::unique_ptr<HNSWIndex>& index,
    const StringData& routineName,
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface,
    LoadDataFunc loadFunc,
    const BSONObj& startPosition,
    boost::optional<BSONObj> endPosition
) {
    auto processFunc = [&](
        const KeyStringEntry& ks,
        BufBuilder& keyBuffer
    ) {
        auto& keyString = ks.keyString;
        auto& loc = ks.loc;
        keyBuffer.reset();
        BSONObjBuilder keyBuilder(keyBuffer);
        KeyString::toBsonSafe(
            keyString.getBuffer(),
            keyString.getSize(),
            Ordering::allAscending(),
            keyString.getTypeBits(),
            keyBuilder
        );
        auto bsonKey = keyBuilder.done();
        Status status = loadFunc(keyString, loc, bsonKey);
        if (!status.isOK()) {
            return status;
        }
        return Status::OK();
    };

    size_t count = 0;
    BufBuilder keyBuffer;
    auto cursor = interface->newCursor(opCtx, true);
    if (endPosition) {
        cursor->setEndPosition(endPosition.get(), false);
    }
    // move to first
    auto keyStringVersion = interface->getKeyStringVersion();
    KeyString::Builder firstKeyStringBuilder(
        keyStringVersion,
        startPosition,
        Ordering::allAscending(),
        KeyString::Discriminator::kExclusiveBefore
    );
    auto firstKeyString = firstKeyStringBuilder.getValueCopy();
    auto ks = cursor->seekForKeyString(firstKeyString);
    if (!ks) {
        // empty
        return {count};
    }
    Status status = processFunc(ks.value(), keyBuffer);
    if (!status.isOK()) {
        return status;
    }
    ++count;

    // loop cursor
    while (auto ks = cursor->nextKeyString()) {
        status = processFunc(ks.value(), keyBuffer);
        if (!status.isOK()) {
            return status;
        }
        ++count;
    }
    LOGV2_INFO(
        7000308,
        "Finished to load data for HNSW index",
        "index"_attr = descriptor->indexName(),
        "routine"_attr = routineName,
        "storageFormat"_attr = index->storage_format_,
        "durationVersion"_attr = index->duration_version_,
        "durationCount"_attr = index->duration_count_,
        "currentVersion"_attr = index->current_version_,
        "count"_attr = count
    );
    return {count};
}

StatusWith<VectorIndexHNSW::SaveResult> VectorIndexHNSW::_saveDataRoutine(
    const IndexDescriptor* descriptor,
    std::unique_ptr<HNSWIndex>& index,
    const StringData& routineName,
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface,
    IndexCacheFlushStats& flushStats,
    SaveDataFunc saveFunc,
    size_t startNodeID,
    boost::optional<size_t> optionalEndNodeID,
    boost::optional<int32_t> keyPrefix,
    boost::optional<FilterDataFunc> filterFunc,
    boost::optional<OnSavedDataFunc> onSavedFunc,
    bool useUpdate,
    size_t batchSize
) {
    SaveResult result;
    WriteUnitOfWork wunit(opCtx);
    WriteContext writeContext(opCtx, interface);
    size_t endNodeID = optionalEndNodeID.get_value_or(index->getCurrentElementCount());
    size_t nodeID = 0;
    for (nodeID = startNodeID; nodeID < endNodeID; ++nodeID) {
        if (batchSize > 0) {
            if (result.savedCount >= batchSize) {
                break;
            }
        }
        result.scannedNodeID = nodeID;
        ++result.scannedCount;
        if (filterFunc && !filterFunc.get()(nodeID)) {
            ++result.skippedCount;
            continue;
        }
        KeyString::PooledBuilder keyBuilder(
            writeContext._pooledBuilder,
            KeyString::Version::kLatestVersion,
            Ordering::allAscending()
        );
        RecordId recordID(index->getExternalLabel(nodeID));
        if (keyPrefix) {
            keyBuilder.appendNumberInt(keyPrefix.get());
        }
        keyBuilder.appendNumberLong(nodeID);
        keyBuilder.appendRecordId(recordID);
        saveFunc(keyBuilder, nodeID);
        if (useUpdate) {
            Status res = writeContext._bulkBuilder->updateKey(keyBuilder.release());
            if (!res.isOK()) {
                return res;
            }
        } else {
            Status res = writeContext._bulkBuilder->addKey(keyBuilder.release());
            if (!res.isOK()) {
                return res;
            }
        }
        ++result.savedCount;
        flushStats._flushedCounter.increment();
        if (onSavedFunc) {
            onSavedFunc.get()(nodeID);
        }
    }
    if (nodeID >= endNodeID) {
        result.isFinished = true;
    }
    wunit.commit();
    LOGV2_DEBUG(
        7000305,
        1,
        "Finished to save data for HNSW index",
        "index"_attr = descriptor->indexName(),
        "routine"_attr = routineName,
        "batchSize"_attr = batchSize,
        "storageFormat"_attr = index->storage_format_,
        "durationVersion"_attr = index->duration_version_,
        "durationCount"_attr = index->duration_count_,
        "currentVersion"_attr = index->current_version_,
        "scannedCount"_attr = result.scannedCount,
        "skippedCount"_attr = result.skippedCount,
        "savedCount"_attr = result.savedCount,
        "finished"_attr = result.isFinished
    );
    return {result};
}

Status VectorIndexHNSW::_loadDataV0(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    invariant(_index->storage_format_ == HNSWIndex::kStorageV0);

    _index->prepareLoadData();

    BSONObj startPosition = BSON("" << 0);

    auto loadFunc = [this, &index = _index](
        const KeyString::Value& keyString,
        const RecordId& loc,
        const BSONObj& key
    ) {
        // get id
        auto res = _parseNodeID(key);
        if (!res.isOK()) {
            return res.getStatus();
        }
        hnswlib::tableint id = res.getValue();
        if (id >= index->getCurrentElementCount()) {
            return Status(
                ErrorCodes::InternalError,
                str::stream() << "Invalid id " << id << " for HNSW index"
            );
        }

        // get data
        auto reader = keyString.getExtraInfo();

        // load data with level 0 links
        auto resL0 = reader.skipNoThrow(index->size_data_per_element_);
        if (!resL0.isOK()) {
            return resL0.getStatus();
        }
        index->loadDataWithLevel0V0(id, resL0.getValue());

        // load links at other levels
        auto resLLS = reader.readNoThrow<unsigned int>();
        if (!resLLS.isOK()) {
            return resLLS.getStatus();
        }
        unsigned int linkListSize = resLLS.getValue();
        auto resLL = reader.skipNoThrow(linkListSize);
        if (!resLL.isOK()) {
            return resLL.getStatus();
        }
        index->loadLevelLinksV0(id, resLL.getValue(), linkListSize);

        return Status::OK();
    };

    auto res = _loadDataRoutine(
        _entry->descriptor(),
        _index,
        "StorageV0Data",
        opCtx,
        interface,
        loadFunc,
        startPosition
    );
    if (!res.isOK()) {
        return res.getStatus();
    }
    _index->postLoadData();
    _savedVersion = _innerVersion.load();
    return Status::OK();
}

Status VectorIndexHNSW::_loadDataV1(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    invariant(_index->storage_format_ == HNSWIndex::kStorageV1);
    _index->prepareLoadData();
    hnswlib::tableint durationCount = _index->duration_count_;
    std::unordered_set<hnswlib::tableint> markDeletedSet;
    auto res = _loadVectorV1(opCtx, interface, durationCount, markDeletedSet);
    if (!res.isOK()) {
        return res;
    }
    res = _loadLinksV1(opCtx, interface, durationCount, markDeletedSet);
    if (!res.isOK()) {
        return res;
    }
    _index->postLoadData();
    _savedVersion = _innerVersion.load();
    res = _loadIncrementalV1(opCtx, interface, durationCount, markDeletedSet);
    if (!res.isOK()) {
        return res;
    }
    return Status::OK();
}

Status VectorIndexHNSW::_loadVectorV1(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface,
    hnswlib::tableint durationCount,
    std::unordered_set<hnswlib::tableint>& markDeletedSet
) {
    invariant(_index->storage_format_ == HNSWIndex::kStorageV1);

    BSONObj startPosition = BSON("" << kVectorPrefixKey << "" << 0);
    BSONObj endPosition = BSON("" << kVectorPrefixKey << "" << (long long)durationCount);

    auto loadFunc = [
        this, &index = _index, &markDeletedSet, &sparseVectorStats = _sparseVectorStats](
        const KeyString::Value& keyString,
        const RecordId& loc,
        const BSONObj& key
    ) {
        auto res = _parseNodeID(key, kVectorPrefixKey);
        if (!res.isOK()) {
            return res.getStatus();
        }
        hnswlib::tableint id = res.getValue();

        // get data
        auto reader = keyString.getExtraInfo();
        auto resL0 = reader.skipNoThrow(index->data_offset_);
        if (!resL0.isOK()) {
            return resL0.getStatus();
        }
        const char* data = (const char*)(resL0.getValue());
        uint16_t level = *(uint16_t*)(data + index->level_offset_);
        uint8_t flag = *(uint8_t*)(data + index->flag_offset_);

        // load data
        if (index->sparse_) {
            if (reader.remaining() < sizeof(uint32_t)) {
                return Status(
                    ErrorCodes::InternalError,
                    str::stream() << "Invalid sparse data size " <<
                        reader.remaining() << " for HNSW index"
                );
            }
            size_t sparseDataSize =
                vector_index::SparseVectorView::calcDataSize(
                    index->space_->getType(), reader.pos());
            if (reader.remaining() < sparseDataSize) {
                return Status(
                    ErrorCodes::InternalError,
                    str::stream() << "Not enough sparse data size " <<
                        reader.remaining() << " HNSW index, expected " <<
                        sparseDataSize
                );
            }
        } else {
            auto resData = reader.skipNoThrow(index->data_size_);
            if (!resData.isOK()) {
                return resData.getStatus();
            }
        }
        index->loadDataV1(id, data);
        if (index->isMarkedDeleted(id)) {
            markDeletedSet.insert(id);
        }
        if (index->sparse_ &&
            !(flag & HNSWIndex::ROLLBACK_MARK || flag & HNSWIndex::DELETE_MARK)) {
            vector_index::SparseVectorView sparseView(
                index->space_->getType(),
                index->getDataByInternalId(id));
            uint32_t maxDim = sparseView.getMaxDim();
            uint32_t nonZeroDim = sparseView.getNonZeroDim();
            sparseVectorStats.onInsert(maxDim, nonZeroDim);
        }
        LOGV2_DEBUG(
            7000325,
            2,
            "load node point to HNSW index",
            "index"_attr = _entry->descriptor()->indexName(),
            "loc"_attr = loc.getLong(),
            "id"_attr = id,
            "level"_attr = level,
            "flag"_attr = (int)flag,
            "rolledback"_attr = (flag & HNSWIndex::ROLLBACK_MARK) ? true : false,
            "deleted"_attr = (flag & HNSWIndex::DELETE_MARK) ? true : false
        );
        return Status::OK();
    };

    auto res = _loadDataRoutine(
        _entry->descriptor(),
        _index,
        "StorageV1Vector",
        opCtx,
        interface,
        loadFunc,
        startPosition,
        endPosition
    );
    if (!res.isOK()) {
        return res.getStatus();
    }
    return Status::OK();
}

Status VectorIndexHNSW::_loadLinksV1(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface,
    hnswlib::tableint durationCount,
    std::unordered_set<hnswlib::tableint>& markDeletedSet
) {
    invariant(_index->storage_format_ == HNSWIndex::kStorageV1);

    BSONObj startPosition = BSON("" << kLinksPrefixKey << "" << 0);
    BSONObj endPosition = BSON("" << kLinksPrefixKey << "" << (long long)durationCount);

    auto loadFunc = [this, &index = _index, &markDeletedSet](
        const KeyString::Value& keyString,
        const RecordId& loc,
        const BSONObj& key
    ) {
        auto res = _parseNodeID(key, kLinksPrefixKey);
        if (!res.isOK()) {
            return res.getStatus();
        }
        hnswlib::tableint id = res.getValue();

        // get data
        auto reader = keyString.getExtraInfo();

        // load data
        auto resL0 = reader.skipNoThrow(index->links_level0_with_version_size_);
        if (!resL0.isOK()) {
            return resL0.getStatus();
        }
        index->loadLinkL0V1(id, resL0.getValue());
        const char* ll = (const char*)(reader.pos());
        index->loadLevelLinksV1(id, ll);
        if (index->isDeletedTSSet(id)) {
            markDeletedSet.erase(id);
        }
        return Status::OK();
    };

    auto res = _loadDataRoutine(
        _entry->descriptor(),
        _index,
        "StorageV1Links",
        opCtx,
        interface,
        loadFunc,
        startPosition,
        endPosition
    );
    if (!res.isOK()) {
        return res.getStatus();
    }
    return Status::OK();
}

Status VectorIndexHNSW::_loadIncrementalV1(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface,
    hnswlib::tableint durationCount,
    const std::unordered_set<hnswlib::tableint>& markDeletedSet
) {
    Status res = _loadIncrementalDelVectorV1(opCtx, interface, markDeletedSet);
    if (!res.isOK()) {
        return res;
    }
    res = _loadIncrementalVectorV1(opCtx, interface, durationCount);
    if (!res.isOK()) {
        return res;
    }
    return Status::OK();
}

Status VectorIndexHNSW::_loadIncrementalDelVectorV1(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface,
    const std::unordered_set<hnswlib::tableint>& markDeletedSet
) {
    invariant(_index->storage_format_ == HNSWIndex::kStorageV1);
    size_t count = 0;
    for (auto nodeID : markDeletedSet) {
        _index->setDeletedTS(nodeID, hnswlib::kMinTimestamp);
        if (_index->sparse_) {
            vector_index::SparseVectorView sparseView(
                _index->space_->getType(),
                _index->getDataByInternalId(nodeID));
            uint32_t maxDim = sparseView.getMaxDim();
            uint32_t nonZeroDim = sparseView.getNonZeroDim();
            _sparseVectorStats.onDelete(maxDim, nonZeroDim);
        }
        ++count;
    }
    if (count > 0) {
        ++_innerVersion;
    }
    return Status::OK();
}

Status VectorIndexHNSW::_loadIncrementalVectorV1(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface,
    hnswlib::tableint durationCount
) {
    invariant(_index->storage_format_ == HNSWIndex::kStorageV1);

    BSONObj startPosition = BSON("" << kVectorPrefixKey << "" << (long long)durationCount);
    BSONObj endPosition = BSON("" << (kVectorPrefixKey + 1));

    auto loadFunc = [this, &index = _index, &sparseVectorStats = _sparseVectorStats](
        const KeyString::Value& keyString,
        const RecordId& loc,
        const BSONObj& key
    ) {
        auto res = _parseNodeID(key, kVectorPrefixKey);
        if (!res.isOK()) {
            return res.getStatus();
        }
        hnswlib::tableint id = res.getValue();

        // reserve node ID holes
        while (id > index->getCurrentElementCount()) {
            try {
                hnswlib::tableint newID =
                    index->reservePoint(HNSWIndex::DELETE_MARK | HNSWIndex::ROLLBACK_MARK);
                LOGV2_DEBUG(
                    7000318,
                    2,
                    "Reserved unduration point to HNSW index",
                    "index"_attr = _entry->descriptor()->indexName(),
                    "id"_attr = newID
                );
            } catch (HNSWIndex::resize_error&) {
                Status status = _resizeInLock();
                if (!status.isOK()) {
                    return status;
                }
                continue;
            }
        }

        // get data
        auto reader = keyString.getExtraInfo();

        // load data at level 0
        auto resL0 = reader.skipNoThrow(index->data_offset_);
        if (!resL0.isOK()) {
            return resL0.getStatus();
        }
        const char* data = (const char*)(resL0.getValue());
        const char* vectorData = (const char*)(reader.pos());
        uint32_t maxDim = 0, nonZeroDim = 0;
        bool needUpdateStat = false;
        vector_index::VectorView vec;
        if (index->sparse_) {
            vector_index::SparseVectorView sparseView(
                index->space_->getType(),
                vectorData
            );
            maxDim = sparseView.getMaxDim();
            nonZeroDim = sparseView.getNonZeroDim();
            vec = sparseView;
        } else {
            vector_index::DenseVectorView denseView(
                index->space_->getType(),
                index->space_->getDim(),
                vectorData
            );
            vec = denseView;
        }
        uint16_t level = *(uint16_t*)(data + index->level_offset_);
        uint8_t flag = *(uint8_t*)(data + index->flag_offset_);
        hnswlib::timestamp createdTS =
        (flag & HNSWIndex::ROLLBACK_MARK) ?
        hnswlib::kInvalidTimestamp :
        hnswlib::kMinTimestamp;
        hnswlib::timestamp deletedTS =
            (flag & HNSWIndex::DELETE_MARK) ?
            hnswlib::kMinTimestamp:
            hnswlib::kInvalidTimestamp;
        needUpdateStat = !(flag & HNSWIndex::ROLLBACK_MARK || flag & HNSWIndex::DELETE_MARK);
        auto label = loc.getLong();
        while (true) {
            try {
                hnswlib::tableint newID = _index->addPointToLevel(
                    vec, label, level, false, createdTS, deletedTS, flag);
                if (newID != id) {
                    return Status(
                        ErrorCodes::InternalError,
                        str::stream() << "Invalid id " << newID << " for HNSW index, expected " << id
                    );
                }
            } catch (HNSWIndex::resize_error&) {
                Status status = _resizeInLock();
                if (!status.isOK()) {
                    return status;
                }
                continue;
            }
            break;
        }
        if (index->sparse_ && needUpdateStat) {
            sparseVectorStats.onInsert(maxDim, nonZeroDim);
        }
        LOGV2_DEBUG(
            7000304,
            2,
            "Added unduration point to HNSW index",
            "index"_attr = _entry->descriptor()->indexName(),
            "loc"_attr = label,
            "id"_attr = id,
            "level"_attr = level,
            "flag"_attr = (int)flag,
            "rolledback"_attr = (flag & HNSWIndex::ROLLBACK_MARK) ? true : false,
            "deleted"_attr = (flag & HNSWIndex::DELETE_MARK) ? true : false
        );
        return Status::OK();
    };

    auto res = _loadDataRoutine(
        _entry->descriptor(),
        _index,
        "StorageV1Incremental",
        opCtx,
        interface,
        loadFunc,
        startPosition,
        endPosition
    );
    if (!res.isOK()) {
        return res.getStatus();
    }
    if (res.getValue() > 0) {
        ++_innerVersion;
    }
    return Status::OK();
}

StatusWith<hnswlib::tableint> VectorIndexHNSW::_parseNodeID(
    const BSONObj& key,
    boost::optional<int32_t> expectedPrefix
) const {
    BSONObjIterator it(key);
    if (expectedPrefix) {
        if (!it.more()) {
            return Status(
                ErrorCodes::InternalError,
                str::stream() << "Invalid key " << key
            );
        }
        BSONElement ele = it.next();
        if (ele.type() != NumberInt) {
            return Status(
                ErrorCodes::InternalError,
                str::stream() << "Invalid type of prefix " << ele.type()
            );
        }
        if (ele._numberInt() != expectedPrefix.get()) {
            return Status(
                ErrorCodes::InternalError,
                str::stream()
                    << "Invalid prefix " << ele.numberInt()
                    << ", expected " << expectedPrefix
            );
        }
    }
    if (!it.more()) {
        return Status(
            ErrorCodes::InternalError,
            str::stream() << "Invalid key " << key
        );
    }
    BSONElement ele = it.next();
    if (ele.type() != NumberLong) {
        return Status(
            ErrorCodes::InternalError,
            str::stream() << "Invalid type of key " << ele.type()
        );
    }
    return {static_cast<hnswlib::tableint>(ele._numberLong())};
}

Status VectorIndexHNSW::_saveDataV0(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface>& interface,
    std::unique_ptr<HNSWIndex>& index,
    IndexCacheFlushStats& flushStats
) {
    invariant(index->storage_format_ == HNSWIndex::kStorageV0);
    auto saveFunc = [&index = index](
        KeyString::PooledBuilder& keyBuilder,
        hnswlib::tableint nodeID
    ) {
        keyBuilder.appendExtraInfo(
            index->get_internal_data(nodeID),
            index->size_data_per_element_
        );
        unsigned int linkListSize = index->get_internal_links_size(nodeID);
        keyBuilder.appendExtraInfo((void*)&linkListSize, sizeof(unsigned int));
        if (linkListSize > 0) {
            keyBuilder.appendExtraInfo(index->get_internal_links(nodeID), linkListSize);
        }
    };
    auto res = _saveDataRoutine(
        _entry->descriptor(),
        index,
        "StorageV0Data",
        opCtx,
        interface,
        flushStats,
        saveFunc
    );
    if (!res.isOK()) {
        return res.getStatus();
    }
    return Status::OK();
}

Status VectorIndexHNSW::_saveIncrementalV1(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface>& interface,
    std::unique_ptr<HNSWIndex>& index,
    DurationContext& durationContext,
    size_t batchSize,
    IndexCacheFlushStats& flushStats
) {
    switch (durationContext._stage) {
        case DurationStage::kRBVector: {
            // flush incremental rolled back vector
            auto res = _saveIncrementalRBVectorV1(
                opCtx,
                interface,
                index,
                durationContext,
                flushStats
            );
            if (!res.isOK()) {
                return res.getStatus();
            }
            durationContext._stage = DurationStage::kIncrementalLinks;
        }
        case DurationStage::kIncrementalLinks: {
            // flush incremental links
            auto res = _saveIncrementalLinksV1(opCtx, interface, index, durationContext, batchSize, flushStats);
            if (!res.isOK()) {
                return res.getStatus();
            }
            const SaveResult& saveRes = res.getValue();
            if (saveRes.isFinished) {
                durationContext._stage = DurationStage::kFinished;
            } else {
                invariant(0 != batchSize);
                durationContext._pausedCount = saveRes.scannedNodeID + 1;
                durationContext._pausedDirtyCount += saveRes.savedCount;
            }
            break;
        }
        default:
            break;
    }
    return Status::OK();
}

StatusWith<VectorIndexHNSW::SaveResult> VectorIndexHNSW::_saveIncrementalRBVectorV1(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface>& interface,
    std::unique_ptr<HNSWIndex>& index,
    const DurationContext& durationContext,
    IndexCacheFlushStats& flushStats
) {
    invariant(index->storage_format_ == HNSWIndex::kStorageV1);
    auto filterFunc = [&index = index](hnswlib::tableint nodeID) {
        return index->isMarkedRolledback(nodeID);
    };
    return _saveVectorV1Routine(
        opCtx,
        interface,
        index,
        "StorageV1IncrementRolledbackVector",
        flushStats,
        durationContext._lastCount,
        durationContext._targetCount,
        boost::optional<FilterDataFunc>(filterFunc)
    );
}

StatusWith<VectorIndexHNSW::SaveResult> VectorIndexHNSW::_saveIncrementalLinksV1(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface>& interface,
    std::unique_ptr<HNSWIndex>& index,
    const DurationContext& durationContext,
    size_t batchSize,
    IndexCacheFlushStats& flushStats
) {
    invariant(index->storage_format_ == HNSWIndex::kStorageV1);
    hnswlib::tableint durationVersion = durationContext._lastVersion;
    auto filterFunc = [
        &index = index,
        &durationVersion = durationVersion
    ](hnswlib::tableint nodeID) {
        return index->getLinkVersion(nodeID) > durationVersion;
    };
    auto onSavedFunc = [&index = index](hnswlib::tableint nodeID) {
        --(index->dirty_count_);
    };
    return _saveLinksV1Routine(
        opCtx,
        interface,
        index,
        "StorageV1IncrementLinks",
        flushStats,
        durationContext._pausedCount,
        durationContext._targetCount,
        boost::optional<FilterDataFunc>(filterFunc),
        boost::optional<OnSavedDataFunc>(onSavedFunc),
        true,
        batchSize
    );
}

StatusWith<VectorIndexHNSW::SaveResult> VectorIndexHNSW::_saveVectorV1Routine(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface>& interface,
    std::unique_ptr<HNSWIndex>& index,
    const StringData& routineName,
    IndexCacheFlushStats& flushStats,
    size_t startNodeID,
    boost::optional<size_t> optionalEndNodeID,
    boost::optional<FilterDataFunc> filterFunc,
    bool useUpdate
) {
    invariant(index->storage_format_ == HNSWIndex::kStorageV1);
    auto saveFunc = [indexType = _indexType, &index = index](
        KeyString::PooledBuilder& keyBuilder,
        hnswlib::tableint nodeID
    ) {
        if (indexType == IndexType::INDEX_SPARSE_VECTOR) {
            const char* ptr = index->get_internal_data(nodeID);
            keyBuilder.appendExtraInfo(ptr, index->data_offset_);
            ptr += index->data_offset_;
            void* data = *(void**)(ptr);
            if (data) {
                keyBuilder.appendExtraInfo(
                    data,
                    vector_index::SparseVectorView::calcDataSize(
                        index->space_->getType(), data)
                );
            } else {
                keyBuilder.appendExtraInfo(0, sizeof(uint32_t));
            }
        } else {
            keyBuilder.appendExtraInfo(
                index->get_internal_data(nodeID),
                index->size_vector_per_element_
            );
        }
    };
    return _saveDataRoutine(
        _entry->descriptor(),
        index,
        routineName,
        opCtx,
        interface,
        flushStats,
        saveFunc,
        startNodeID,
        optionalEndNodeID,
        kVectorPrefixKey,
        filterFunc,
        boost::none,
        useUpdate
    );
}

StatusWith<VectorIndexHNSW::SaveResult> VectorIndexHNSW::_saveLinksV1Routine(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface>& interface,
    std::unique_ptr<HNSWIndex>& index,
    const StringData& routineName,
    IndexCacheFlushStats& flushStats,
    size_t startNodeID,
    boost::optional<size_t> optionalEndNodeID,
    boost::optional<FilterDataFunc> filterFunc,
    boost::optional<OnSavedDataFunc> onSavedFunc,
    bool useUpdate,
    size_t batchSize
) {
    invariant(index->storage_format_ == HNSWIndex::kStorageV1);
    auto saveFunc = [&index = index](
        KeyString::PooledBuilder& keyBuilder,
        hnswlib::tableint nodeID
    ) {
        std::unique_lock<std::mutex> lock_el(index->link_list_locks_[nodeID]);
        keyBuilder.appendExtraInfo(
            index->get_internal_data(nodeID) + index->links_level0_with_version_offset_,
            index->links_level0_with_version_size_
        );
        unsigned int linkListSize = index->get_internal_links_size(nodeID);
        if (linkListSize > 0) {
            keyBuilder.appendExtraInfo(index->get_internal_links(nodeID), linkListSize);
        }
    };
    return _saveDataRoutine(
        _entry->descriptor(),
        index,
        routineName,
        opCtx,
        interface,
        flushStats,
        saveFunc,
        startNodeID,
        optionalEndNodeID,
        kLinksPrefixKey,
        filterFunc,
        onSavedFunc,
        useUpdate,
        batchSize
    );
}

std::string VectorIndexHNSW::_dumpData(const void* data, size_t size) {
    std::stringstream ss;
    for (size_t i = 0; i < size; ++i) {
        ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(static_cast<const char*>(data)[i]);
    }
    return ss.str();
}

StatusWith<hnswlib::tableint> VectorIndexHNSW::_insert(
    const vector_index::Vector &vec,
    const RecordId& loc,
    std::shared_lock<std::shared_mutex>& lock,
    bool replaceOnDuplicated,
    hnswlib::timestamp createdTS
) {
    hnswlib::tableint nodeID = 0;
    while (true) {
        try {
            nodeID = _index->addPoint(
                vector_index::VectorView(vec),
                loc.getLong(),
                false,
                replaceOnDuplicated,
                createdTS
            );
        } catch (HNSWIndex::resize_error &e) {
            lock.unlock();
            Status status = _resize(e.cur_max_elements_);
            if (!status.isOK()) {
                return status;
            }
            lock.lock();
            continue;
        } catch (vector_index::VectorIndexAllocError& e) {
            if (e._limitReached) {
                return Status(
                    ErrorCodes::ExceededMemoryLimit,
                    "Failed to insert HNSW index, reached vector index cache limit"
                );
            } else {
                return Status(
                    ErrorCodes::InternalError,
                    "Failed to insert HNSW index, out of memory"
                );
            }
        }
        break;
    }
    ++_innerVersion;
    return {nodeID};
}

Status VectorIndexHNSW::_insertVectorToDisk(
    OperationContext* opCtx,
    const RecordId& loc,
    hnswlib::tableint nodeID,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    switch (_index->storage_format_) {
        case HNSWIndex::kStorageV0:
            return _insertVectorToDiskV0(opCtx, loc, nodeID, interface);
        case HNSWIndex::kStorageV1:
            return _insertVectorToDiskV1(opCtx, loc, nodeID, interface);
        default:
            return Status(
                ErrorCodes::InternalError,
                str::stream() << "Invalid storage format " << _index->storage_format_
            );
    }
}

Status VectorIndexHNSW::_insertVectorToDiskV1(
    OperationContext* opCtx,
    const RecordId& loc,
    hnswlib::tableint nodeID,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    WriteContext writeContext(opCtx, interface);
    KeyString::PooledBuilder keyBuilder(
        writeContext._pooledBuilder,
        KeyString::Version::kLatestVersion,
        Ordering::allAscending()
    );
    RecordId recordID(_index->getExternalLabel(nodeID));
    keyBuilder.appendNumberInt(kVectorPrefixKey);
    keyBuilder.appendNumberLong(nodeID);
    keyBuilder.appendRecordId(recordID);
    if (_indexType == IndexType::INDEX_SPARSE_VECTOR) {
        const char* ptr = _index->get_internal_data(nodeID);
        keyBuilder.appendExtraInfo(ptr, _index->data_offset_);
        ptr += _index->data_offset_;
        void* data = *(void**)(ptr);
        if (data) {
            keyBuilder.appendExtraInfo(
                data,
                vector_index::SparseVectorView::calcDataSize(
                    _index->space_->getType(), data)
            );
        } else {
            static const uint32_t zero = 0;
            keyBuilder.appendExtraInfo(&zero, sizeof(uint32_t));
        }
    } else {
        keyBuilder.appendExtraInfo(
            _index->get_internal_data(nodeID),
            _index->size_vector_per_element_
        );
    }
    Status res = writeContext._bulkBuilder->addKey(keyBuilder.release());
    if (!res.isOK()) {
        return res;
    }
    return Status::OK();
}

Status VectorIndexHNSW::_updateVectorToDisk(
    OperationContext* opCtx,
    const RecordId& loc,
    hnswlib::tableint nodeID,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    switch (_index->storage_format_) {
        case HNSWIndex::kStorageV0:
            return _updateVectorToDiskV0(opCtx, loc, nodeID, interface);
        case HNSWIndex::kStorageV1:
            return _updateVectorToDiskV1(opCtx, loc, nodeID, interface);
        default:
            return Status(
                ErrorCodes::InternalError,
                str::stream() << "Invalid storage format " << _index->storage_format_
            );
    }
}

Status VectorIndexHNSW::_updateVectorToDiskV1(
    OperationContext* opCtx,
    const RecordId& loc,
    hnswlib::tableint nodeID,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    WriteContext writeContext(opCtx, interface);
    KeyString::PooledBuilder keyBuilder(
        writeContext._pooledBuilder,
        KeyString::Version::kLatestVersion,
        Ordering::allAscending()
    );
    RecordId recordID(_index->getExternalLabel(nodeID));
    keyBuilder.appendNumberInt(kVectorPrefixKey);
    keyBuilder.appendNumberLong(nodeID);
    keyBuilder.appendRecordId(recordID);
    if (_indexType == IndexType::INDEX_SPARSE_VECTOR) {
        const char* ptr = _index->get_internal_data(nodeID);
        keyBuilder.appendExtraInfo(ptr, _index->data_offset_);
        ptr += _index->data_offset_;
        void* data = *(void**)(ptr);
        if (data) {
            keyBuilder.appendExtraInfo(
                data,
                vector_index::SparseVectorView::calcDataSize(
                    _index->space_->getType(), data)
            );
        } else {
            static const uint32_t zero = 0;
            keyBuilder.appendExtraInfo(&zero, sizeof(uint32_t));
        }
    } else {
        keyBuilder.appendExtraInfo(
            _index->get_internal_data(nodeID),
            _index->size_vector_per_element_
        );
    }
    Status res = writeContext._bulkBuilder->updateKey(keyBuilder.release());
    if (!res.isOK()) {
        return res;
    }
    return Status::OK();
}

Status VectorIndexHNSW::_resize(size_t lastMaxElements) {
    std::unique_lock<std::timed_mutex> lk(_metadataLock);
    if (_index->getMaxElements() > lastMaxElements ||
        _index->getMaxElements() > _index->getCurrentElementCount()) {
        // already resize
        return Status::OK();
    }

    std::unique_lock<std::shared_mutex> lockWrite(_writeLock);
    std::unique_lock<std::shared_mutex> lockRead(_readLock);
    if (_index->getMaxElements() == _index->getCurrentElementCount()) {
        return _resizeInLock();
    }
    return Status::OK();
}

Status VectorIndexHNSW::_resizeInLock() {
    try {
        _index->resizeIndex();
    } catch (vector_index::VectorIndexAllocError& e) {
        if (e._limitReached) {
            return Status(
                ErrorCodes::ExceededMemoryLimit,
                "Failed to resize HNSW index, reached vector index cache limit"
            );
        } else {
            return Status(
                ErrorCodes::InternalError,
                "Failed to resize HNSW index, out of memory"
            );
        }
    }
    return Status::OK();
}

boost::optional<VectorIndexHNSW::DurationContext>
VectorIndexHNSW::_getDurationContextSnapshot() {
    boost::optional<DurationContext> durationContextSnapshot;
    std::shared_lock<std::shared_mutex> dcLock(_durationContextLock);
    if (_durationContext) {
        durationContextSnapshot = _durationContext.get();
    }
    return durationContextSnapshot;
}

void VectorIndexHNSW::_buildIndexStats(
    BSONObjBuilder& builder,
    std::unique_ptr<HNSWIndex>& index,
    boost::optional<DurationContext>& durationContextSnapshot,
    bool diagnostic
) {
    builder.append("totalRecords",
                   (long long) index->getCurrentElementCount());
    builder.append("capacity",
                   (long long) index->getMaxElements());
    builder.append("markedDeletedRecords",
                   (long long) index->getDeletedCount());
    int maxLevel = index->getMaxLevel();
    builder.append("maxLevel", (long long)(maxLevel >= 0 ? maxLevel : 0));
    builder.append("recordSize", (long long)index->getElementMemorySize());
    builder.append("maxLevel0RecordsSize", (long long)index->getLevel0MemorySize());
    if (_indexType == IndexType::INDEX_SPARSE_VECTOR) {
        builder.append("sparseVectorRecordsSize", (long long)(index->getSparseVectorMemorySize()));
    }
    builder.append("memoryUsed", (long long)(index->mem_ctx_.getReservedMemory()));
    if (maxLevel >= 0) {
        BSONArrayBuilder levelBuilder(builder.subarrayStart("levels"));
        for (int i = 0; i <= maxLevel; ++i) {
            BSONObjBuilder levelObjBuilder(levelBuilder.subobjStart());
            levelObjBuilder.append("level", (long long)i);
            levelObjBuilder.append("records", (long long)index->getLevelCounts(i));
            levelObjBuilder.doneFast();
        }
        levelBuilder.doneFast();
    } else {
        BSONArrayBuilder levelBuilder(builder.subarrayStart("levels"));
        BSONObjBuilder levelObjBuilder(levelBuilder.subobjStart());
        levelObjBuilder.append("level", (long long)0);
        levelObjBuilder.append("records", (long long)0);
        levelObjBuilder.doneFast();
        levelBuilder.doneFast();
    }
    {
        BSONObjBuilder subBuilder(builder.subobjStart("storageInfo"));
        subBuilder.append("storageFormat", (long long)(index->storage_format_));
        subBuilder.append("durationVersion", (long long)(index->duration_version_));
        subBuilder.append("durationCount", (long long)(index->duration_count_));
        subBuilder.append("currentVersion", (long long)(index->current_version_));
        subBuilder.append("dirtyCount", (long long)(index->dirty_count_));
        if (durationContextSnapshot) {
            const auto& durationContext = durationContextSnapshot.get();
            BSONObjBuilder durationBuilder(subBuilder.subobjStart("durationProcess"));
            durationBuilder.append("processingVersion", (long long)(durationContext._targetVersion));
            durationBuilder.append("needProcessCount", (long long)(durationContext._targetCount));
            durationBuilder.append("estimatedNeedFlushCount", (long long)(durationContext._targetDirtyCount));
            durationBuilder.append("processedCount",
                (durationContext.isFinished() ?
                    (long long)(durationContext._targetCount) :
                    (long long)(durationContext._pausedCount)));
            durationBuilder.append("flushedCount",
                (durationContext.isFinished() ?
                    (long long)(durationContext._targetDirtyCount) :
                    (long long)(durationContext._pausedDirtyCount)));
            durationBuilder.doneFast();
        }
        subBuilder.doneFast();
    }
    if (diagnostic) {
        auto counts = _index->countUnreachableVectors();
        BSONArrayBuilder uBuilder(builder.subarrayStart("unreachableRecords"));
        if (counts.size() > 0) {
            for (size_t i = 0; i < counts.size(); ++i) {
                BSONObjBuilder levelObjBuilder(uBuilder.subobjStart());
                levelObjBuilder.append("level", (long long)i);
                levelObjBuilder.append("records", (long long)counts[i]);
                levelObjBuilder.doneFast();
            }
        } else {
            BSONObjBuilder levelObjBuilder(uBuilder.subobjStart());
            levelObjBuilder.append("level", (long long)0);
            levelObjBuilder.append("records", (long long)0);
            levelObjBuilder.doneFast();
        }
        uBuilder.doneFast();
    }
}

}  // namespace mongo
