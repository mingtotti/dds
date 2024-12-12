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

#include "mongo/db/index/vector_index_hnsw.h"

#include <boost/filesystem/operations.hpp>
#include <iomanip>
#include <typeinfo>

#include "mongo/db/index/vector_index/space/space_interface.h"
#include "mongo/db/index/vector_access_method.h"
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

struct ChangeForOneIndex {
    VectorIndexHNSW::HNSWNodeIDSet _createdNodeIDSet;
    VectorIndexHNSW::HNSWNodeIDSet _deletedNodeIDSet;
    VectorIndexHNSW::HNSWNodeIDMap _updatedNodeIDMap;
};

static const std::string kOplogTimestamp = "oplog_timestamp";
static const std::string kInnerVersion = "inner_version";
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

static const VectorIndexHNSW::HNSWNodeIDSet kEmptyNodeIDSet;
static const ChangeForOneIndex kEmptyChange;

inline std::map<std::string, std::any>
buildIndexMetadata(std::unique_ptr<VectorIndexHNSW::HNSWIndex>& index) {
    std::map<std::string, std::any> hnswExtraInfo;
    hnswExtraInfo[kOffsetLevel0] = std::to_string(index->offsetLevel0_);
    hnswExtraInfo[kMaxElements] = std::to_string(index->max_elements_);
    hnswExtraInfo[kCurElementCount] = std::to_string(index->cur_element_count_);
    hnswExtraInfo[kSizeDataPerElement] = std::to_string(index->size_data_per_element_);
    hnswExtraInfo[kLabelOffset] = std::to_string(index->label_offset_);
    hnswExtraInfo[kOffsetData] = std::to_string(index->offsetData_);
    hnswExtraInfo[kMaxLevel] = std::to_string(index->maxlevel_);
    hnswExtraInfo[kEnterpointNode] = std::to_string(index->enterpoint_node_);
    hnswExtraInfo[kMaxM] = std::to_string(index->maxM_);
    hnswExtraInfo[kMaxM0] = std::to_string(index->maxM0_);
    hnswExtraInfo[kM] = std::to_string(index->M_);
    hnswExtraInfo[kMult] = std::to_string(index->mult_);
    hnswExtraInfo[kEfConstruction] = std::to_string(index->ef_construction_);
    return hnswExtraInfo;
}

inline void
saveIndexData(std::unique_ptr<VectorIndexHNSW::HNSWIndex>& index,
              std::unique_ptr<SortedDataBuilderInterface>& bulkBuilder,
              SharedBufferFragmentBuilder& pooledBuilder) {
    for (size_t j = 0; j < index->getCurrentElementCount(); ++j) {
        KeyString::PooledBuilder keyBuilder(pooledBuilder,
                                            KeyString::Version::kLatestVersion,
                                            Ordering::allAscending());
        RecordId recordID(index->getExternalLabel(j));
        size_t nodeID = j;
        keyBuilder.appendNumberLong(nodeID);
        keyBuilder.appendRecordId(recordID);
        keyBuilder.appendExtraInfo(index->get_internal_data(j),
                                   index->size_data_per_element_);
        unsigned int linkListSize = index->get_internal_links_size(j);
        keyBuilder.appendExtraInfo((void*)&linkListSize, sizeof(unsigned int));
        if (linkListSize > 0) {
            keyBuilder.appendExtraInfo(index->get_internal_links(j), linkListSize);
        }
        (void)bulkBuilder->addKey(keyBuilder.release());
    }
}

inline void
buildIndexStats(BSONObjBuilder& builder,
                std::unique_ptr<VectorIndexHNSW::HNSWIndex>& index) {
    builder.append("totalRecords",
                   (long long) index->getCurrentElementCount());
    builder.append("capacity",
                   (long long) index->getMaxElements());
    builder.append("markedDeletedRecords",
                   (long long) index->getDeletedCount());
    int maxLevel = index->getMaxLevel();
    builder.append("maxLevel", (long long)(maxLevel > 0 ? maxLevel : 0));
    builder.append("recordSize", (long long)index->getElementMemorySize());
    builder.append("maxLevel0RecordsSize", (long long)index->getLevel0MemorySize());
    if (maxLevel > 0) {
        BSONArrayBuilder levelBuilder(builder.subarrayStart("levels"));
        for (int i = 0; i <= maxLevel; ++i) {
            BSONObjBuilder levelObjBuilder(levelBuilder.subobjStart());
            levelObjBuilder.append("level", (long long)i);
            levelObjBuilder.append("records", (long long)index->getLevelCounts(i));
            levelObjBuilder.doneFast();
        }
        levelBuilder.doneFast();
    }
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
            indexHNSW->rollbackForUpdatedIDMap(change._updatedNodeIDMap);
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
    const InsertDeleteOptions& options
) {
    std::shared_lock<std::shared_mutex> sLock(_writeLock);
    hnswlib::tableint nodeID = _insert(vec, loc, sLock, false);
    if (opCtx->recoveryUnit()->isActive()) {
        auto change = opCtx->recoveryUnit()->getUniqueChange<VectorIndexHNSWChange>();
        invariant(change);
        change->addCreatedNodeID(_entry, nodeID);
    } else {
        _index->setCreatedTS(nodeID, hnswlib::kMinTimestamp);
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
    bool replaceOnDuplicated
) {
    std::shared_lock<std::shared_mutex> sLock(_writeLock);
    hnswlib::tableint nodeID = _insert(vec, loc, sLock, replaceOnDuplicated);
    _index->setCreatedTS(nodeID, hnswlib::kMinTimestamp);
    if (MONGO_unlikely(crashDuringRebuildHNSW.shouldFail())) {
        invariant(false, "crashDuringRebuildHNSW fail point");
    }
    return Status::OK();
}

Status VectorIndexHNSW::optimizeForRebuild(OperationContext* opCtx) {
    std::unique_lock<std::shared_mutex> lockWrite(_writeLock);
    std::unique_lock<std::shared_mutex> lockRead(_readLock);
    _index->repairUnreachable();
    return Status::OK();
}

void VectorIndexHNSW::remove(
    OperationContext* opCtx,
    const CollectionPtr& collection,
    const RecordId& loc,
    const InsertDeleteOptions& options
) {
    std::shared_lock<std::shared_mutex> slock(_writeLock);
    hnswlib::tableint nodeID = _labelManager.getInternalId(loc.getLong());
    if (opCtx->recoveryUnit()->isActive()) {
        auto change = opCtx->recoveryUnit()->getUniqueChange<VectorIndexHNSWChange>();
        invariant(change);
        change->addDeletedNodeID(_entry, nodeID);
    } else {
        _index->setDeletedTS(nodeID, hnswlib::kMinTimestamp);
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
    const InsertDeleteOptions& options
) {
    const auto& [createdIDSet, deletedIDSet] = _getChangedNodeIDSet(opCtx);
    bool inplaceUpdate = false;
    hnswlib::tableint deletedNodeID = 0, createdNodeID = 0;
    std::shared_lock<std::shared_mutex> sLock(_writeLock);
    while (true) {
        try
        {
            deletedNodeID = _labelManager.getInternalId(loc.getLong());
            if (opCtx->recoveryUnit()->isActive() &&
                createdIDSet.count(deletedNodeID) > 0) {
                // node is created by current recovery unit
                if (_index->replacePoint(vector_index::VectorView(vec), loc.getLong())) {
                    inplaceUpdate = true;
                }
            }
            if (!inplaceUpdate) {
                createdNodeID = _index->addPoint(vector_index::VectorView(vec), loc.getLong());
            }
        }
        catch (HNSWIndex::resize_error &e)
        {
            sLock.unlock();
            _resize(e.cur_max_elements_);
            sLock.lock();
            continue;
        }
        break;
    }
    if (!inplaceUpdate) {
        if (opCtx->recoveryUnit()->isActive()) {
            auto change = opCtx->recoveryUnit()->getUniqueChange<VectorIndexHNSWChange>();
            invariant(change);
            change->addUpdatedNodeID(_entry, loc.getLong(), deletedNodeID, createdNodeID);
        } else {
            _index->setDeletedTS(deletedNodeID, hnswlib::kMinTimestamp);
            _index->setCreatedTS(createdNodeID, hnswlib::kMinTimestamp);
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
    if (_quantizer) {
        _quantizer->encode(query);
    }
    std::unique_ptr<VectorSearchContext> res(
        new VectorSearchContextHNSW(std::move(query), request, limit)
    );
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

void VectorIndexHNSW::flushCache(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    // disallow write, but allow read during save
    std::unique_lock<std::shared_mutex> lockWrite(_writeLock);
    std::shared_lock<std::shared_mutex> lockRead(_readLock);
    if (_savedVersion == _innerVersion.load()) {
        // save metadata for oplog timestamp
        _saveIndexMetadata(opCtx);
        LOGV2_INFO(7000047,
                   "Skip save unchanged HNSW index",
                   "index"_attr = _entry->descriptor()->indexName(),
                   "definition"_attr = _entry->descriptor()->getVectorSearchDefinition(),
                   "oplog timestamp"_attr = _oplogTimestamp);
        return;
    }
    LOGV2_INFO(7000048,
               "Begin to save HNSW index",
               "index"_attr = _entry->descriptor()->indexName(),
               "definition"_attr = _entry->descriptor()->getVectorSearchDefinition());
    size_t count = 0;
    auto bulkBuilder = interface->makeBulkBuilder(opCtx, true);
    SharedBufferFragmentBuilder pooledBuilder(KeyString::HeapBuilder::kHeapAllocatorDefaultBytes);
    saveIndexData(_index, bulkBuilder, pooledBuilder);
    count = _index->getCurrentElementCount();

    _saveIndexMetadata(opCtx);

    _savedVersion = _innerVersion.load();
    LOGV2_INFO(7000049,
               "Finished to save HNSW index",
               "index"_attr = _entry->descriptor()->indexName(),
               "count"_attr = count,
               "oplog timestamp"_attr = _oplogTimestamp);
}

Status VectorIndexHNSW::_loadMetadataImpl(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface,
    std::map<std::string, std::any>& quantizerInfo
) {
    std::unique_lock<std::shared_mutex> lockWrite(_writeLock);
    std::unique_lock<std::shared_mutex> lockRead(_readLock);
    _index->clear();
    // load metadata
    Status status = _loadMetadata(opCtx);
    if (!status.isOK()) {
        return status;
    }
    quantizerInfo = _quantizerInfo;
    return Status::OK();
}

Status VectorIndexHNSW::loadCache(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    std::unique_lock<std::shared_mutex> lockWrite(_writeLock);
    std::unique_lock<std::shared_mutex> lockRead(_readLock);
    _index->prepareLoadData();
    auto cursor = interface->newCursor(opCtx, true);
    // move to first
    auto keyStringVersion = interface->getKeyStringVersion();
    KeyString::Builder firstKeyStringBuilder(keyStringVersion,
                                             BSON("" << 0),
                                             Ordering::allAscending(),
                                             KeyString::Discriminator::kExclusiveBefore);
    auto firstKeyString = firstKeyStringBuilder.getValueCopy();
    auto ks = cursor->seekForKeyString(firstKeyString);
    if (!ks) {
        // empty
        return Status::OK();
    }
    BufBuilder keyBuffer;
    uint64_t count = 0;
    Status status = _loadData(ks.value().keyString, keyBuffer);
    if (!status.isOK()) {
        return status;
    }
    ++count;

    // loop cursor
    while (auto res = cursor->nextKeyString()) {
        status = _loadData(res.value().keyString, keyBuffer);
        if (!status.isOK()) {
            return status;
        }
        ++count;
    }
    _index->postLoadData();
    _savedVersion = _innerVersion.load();
    LOGV2_INFO(7000051,
               "Finished to load HNSW index",
               "index"_attr = _entry->descriptor()->indexName(),
               "count"_attr = count);
    return Status::OK();
}

void VectorIndexHNSW::_truncateImpl(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface
) {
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

Status VectorIndexHNSW::_prepareFromRemoteImpl(
    OperationContext* opCtx,
    const VectorIndexMetadata& metadata
) {
    if (metadata.getIndexMetadata()) {
        return Status(ErrorCodes::InternalError, "Index metadata is not empty");
    }
    return Status::OK();
}

Status VectorIndexHNSW::_prepareFromRemoteImpl(
    OperationContext* opCtx,
    const VectorIndexCentroid& centroid,
    vector_index::ClusterInitContext& context
) {
    return Status(
        ErrorCodes::InternalError,
        "HNSW index does not support centroid data"
    );
}

Status VectorIndexHNSW::_prepareFromRemoteImplDone(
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
    _quantizerInfo = quantizerInfo;
    return Status::OK();
}

bool VectorIndexHNSW::isCacheEmpty() const {
    return _index->getCurrentElementCount() == 0;
}

void VectorIndexHNSW::_getStatsImpl(
    OperationContext* opCtx,
    MutableDocument& res
) {
    std::shared_lock<std::shared_mutex> lockRead(_readLock);
    try {
        BSONObjBuilder builder;
        buildIndexStats(builder, _index);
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
                   "keyString"_attr = keyString.toString(),
                   "status"_attr = resLL.getStatus());
        return false;
    }
    return true;
}

void VectorIndexHNSW::commitForCreatedIDSet(const HNSWNodeIDSet& createdIDSet,
                                            const Timestamp& ts) {
    std::shared_lock<std::shared_mutex> sLock(_writeLock);
    hnswlib::timestamp t = ts.asULL();
    for (auto nodeID : createdIDSet) {
        _index->setCreatedTS(nodeID, t);
    }
    ++_innerVersion;
}

void VectorIndexHNSW::commitForDeletedIDSet(const HNSWNodeIDSet& deletedSet,
                                            const Timestamp& ts) {
    std::shared_lock<std::shared_mutex> sLock(_writeLock);
    hnswlib::timestamp t = ts.asULL();
    for (auto nodeID : deletedSet) {
        _index->setDeletedTS(nodeID, t);
    }
    ++_innerVersion;
}

void VectorIndexHNSW::rollbackForUpdatedIDMap(const HNSWNodeIDMap& updatedIDMap) {
    std::shared_lock<std::shared_mutex> sLock(_writeLock);
    for (auto [label, nodeID] : updatedIDMap) {
        _labelManager.setLabel(label, nodeID);
    }
    ++_innerVersion;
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

    // Initialize index
    return std::make_unique<HNSWIndex>(
        _labelManager, _space.get(), max_elements, M, ef_construction
    );
}

void VectorIndexHNSW::_saveIndexMetadata(OperationContext* opCtx) {
    auto engine = opCtx->getServiceContext()->getStorageEngine();
    auto ident = _entry->getIdent();

    std::map<std::string, std::any> extraInfoMap;
    extraInfoMap[kHNSWExtraInfoField] = buildIndexMetadata(_index);
    extraInfoMap[kInnerVersion] = std::to_string(_innerVersion.load());
    if (!_quantizerInfo.empty()) {
        extraInfoMap[kQuantizerField] = _quantizerInfo;
    }

    auto replCoord = repl::ReplicationCoordinator::get(opCtx);
    auto myLastCommittedOpTime = replCoord->getLastCommittedOpTime();
    if (0 != myLastCommittedOpTime.getTimestamp().asULL()) {
        extraInfoMap[kOplogTimestamp] = std::to_string(myLastCommittedOpTime.getTimestamp().asULL());
        _oplogTimestamp = myLastCommittedOpTime.getTimestamp();
    } else {
        extraInfoMap[kOplogTimestamp] = std::to_string(_oplogTimestamp.asULL());
    }

    engine->getEngine()->alterIdentMetadata(
        opCtx,
        ident,
        _descriptor,
        kVectorIndexField,
        extraInfoMap,
        false
    );
}

Status VectorIndexHNSW::_loadMetadata(OperationContext* opCtx) {
    auto engine = opCtx->getServiceContext()->getStorageEngine();
    auto ident = _entry->getIdent();
    auto res = engine->getEngine()->getExtraInfoFromIdentMetadata(opCtx, ident, kVectorIndexField);
    if (!res.isOK()) {
        return res.getStatus();
    }

    auto& hnswAny = res.getValue()[kHNSWExtraInfoField];
    if (hnswAny.type() != typeid(std::map<std::string, std::any>)){
        return Status(ErrorCodes::InternalError,
                    str::stream() << "Invalid type of " << kHNSWExtraInfoField);
    }
    auto hnswExtraInfo = std::any_cast<std::map<std::string, std::any>>(hnswAny);
    Status status = _loadIndexMetadata(hnswExtraInfo, _index);
    if (!status.isOK()) {
        return status;
    }

    auto valueRes = getStringFromAnyMap(res.getValue(), kInnerVersion);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    _innerVersion.store(std::stoul(valueRes.getValue()));

    valueRes = getStringFromAnyMap(res.getValue(), kOplogTimestamp);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    _oplogTimestamp = Timestamp(std::stoull(valueRes.getValue()));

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

    return Status::OK();
}

Status VectorIndexHNSW::_loadIndexMetadata(
    const std::map<std::string, std::any>& hnswExtraInfo,
    std::unique_ptr<VectorIndexHNSW::HNSWIndex>& index
) {
    auto valueRes = getStringFromAnyMap(hnswExtraInfo, kOffsetLevel0);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    index->offsetLevel0_ = std::stoul(valueRes.getValue());

    valueRes = getStringFromAnyMap(hnswExtraInfo, kMaxElements);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    index->max_elements_ = std::stoul(valueRes.getValue());

    valueRes = getStringFromAnyMap(hnswExtraInfo, kCurElementCount);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    index->cur_element_count_ = std::stoul(valueRes.getValue());

    valueRes = getStringFromAnyMap(hnswExtraInfo, kSizeDataPerElement);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    index->size_data_per_element_ = std::stoul(valueRes.getValue());

    valueRes = getStringFromAnyMap(hnswExtraInfo, kLabelOffset);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    index->label_offset_ = std::stoul(valueRes.getValue());

    valueRes = getStringFromAnyMap(hnswExtraInfo, kOffsetData);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    index->offsetData_ = std::stoul(valueRes.getValue());

    valueRes = getStringFromAnyMap(hnswExtraInfo, kMaxLevel);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    index->maxlevel_ = std::stoul(valueRes.getValue());

    valueRes = getStringFromAnyMap(hnswExtraInfo, kEnterpointNode);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    index->enterpoint_node_ = std::stoul(valueRes.getValue());

    valueRes = getStringFromAnyMap(hnswExtraInfo, kMaxM);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    index->maxM_ = std::stoul(valueRes.getValue());

    valueRes = getStringFromAnyMap(hnswExtraInfo, kMaxM0);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    index->maxM0_ = std::stoul(valueRes.getValue());

    valueRes = getStringFromAnyMap(hnswExtraInfo, kM);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    index->M_ = std::stoul(valueRes.getValue());

    valueRes = getStringFromAnyMap(hnswExtraInfo, kMult);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    index->mult_ = std::stof(valueRes.getValue());

    valueRes = getStringFromAnyMap(hnswExtraInfo, kEfConstruction);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    index->ef_construction_ = std::stoul(valueRes.getValue());

    return Status::OK();
}

Status VectorIndexHNSW::_loadData(const KeyString::Value& keyString,
                                  BufBuilder &keyBuffer) {
    keyBuffer.reset();
    // get id
    BSONObjBuilder keyBuilder(keyBuffer);
    KeyString::toBsonSafe(keyString.getBuffer(),
                          keyString.getSize(),
                          Ordering::allAscending(),
                          keyString.getTypeBits(),
                          keyBuilder);
    auto bsonKey = keyBuilder.done();
    hnswlib::tableint id = static_cast<hnswlib::tableint>(bsonKey.firstElement()._numberLong());
    if (id >= _index->getCurrentElementCount()) {
        return Status(
            ErrorCodes::InternalError,
            str::stream() << "Invalid id " << id << " for HNSW index"
        );
    }

    // get data
    auto reader = keyString.getExtraInfo();

    // load data at level 0
    auto resL0 = reader.skipNoThrow(_index->size_data_per_element_);
    if (!resL0.isOK()) {
        return resL0.getStatus();
    }
    _index->loadDataLevel0(id, resL0.getValue());

    // load data at other levels
    auto resLLS = reader.readNoThrow<unsigned int>();
    if (!resLLS.isOK()) {
        return resLLS.getStatus();
    }
    unsigned int linkListSize = resLLS.getValue();
    auto resLL = reader.skipNoThrow(linkListSize);
    if (!resLL.isOK()) {
        return resLL.getStatus();
    }
    _index->loadLinkList(id, resLL.getValue(), linkListSize);

    return Status::OK();
}

std::string VectorIndexHNSW::_dumpData(const void* data, size_t size) {
    std::stringstream ss;
    for (size_t i = 0; i < size; ++i) {
        ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<int>(static_cast<const char*>(data)[i]);
    }
    return ss.str();
}

hnswlib::tableint VectorIndexHNSW::_insert(
    const vector_index::Vector &vec,
    const RecordId& loc,
    std::shared_lock<std::shared_mutex>& lock,
    bool replaceOnDuplicated
) {
    hnswlib::tableint nodeID = 0;
    while (true) {
        try {
            nodeID = _index->addPoint(
                vector_index::VectorView(vec),
                loc.getLong(),
                false,
                replaceOnDuplicated
            );
        } catch (HNSWIndex::resize_error &e) {
            lock.unlock();
            _resize(e.cur_max_elements_);
            lock.lock();
            continue;
        }
        break;
    }
    ++_innerVersion;
    return nodeID;
}

void VectorIndexHNSW::_resize(size_t lastMaxElements) {
    std::unique_lock<std::mutex> lk(_resizeLock);
    if (_index->getMaxElements() > lastMaxElements ||
        _index->getMaxElements() > _index->getCurrentElementCount()) {
        // already resize
        return;
    }

    std::unique_lock<std::shared_mutex> lockWrite(_writeLock);
    std::unique_lock<std::shared_mutex> lockRead(_readLock);
    if (_index->getMaxElements() == _index->getCurrentElementCount()) {
        _index->resizeIndex();
    }
}

}  // namespace mongo
