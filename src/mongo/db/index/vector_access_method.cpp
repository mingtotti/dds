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

#include "mongo/db/index/vector_access_method.h"

#include <utility>

#include <boost/filesystem/operations.hpp>
#include <boost/optional/optional.hpp>

#include "mongo/db/catalog/collection.h"
#include "mongo/db/catalog/index_catalog_entry.h"
#include "mongo/db/client.h"
#include "mongo/db/curop.h"
#include "mongo/db/dbdirectclient.h"
#include "mongo/db/index/expression_keys_private.h"
#include "mongo/db/index/index_descriptor.h"
#include "mongo/db/index/vector_index_gen.h"
#include "mongo/db/index/vector_index_hnsw.h"
#include "mongo/db/index/vector_index_ivf.h"
#include "mongo/db/repl/storage_interface.h"
#include "mongo/logv2/log.h"
#include "mongo/util/concurrency/thread_pool.h"
#include "mongo/util/progress_meter.h"

#if defined(MONGO_HAVE_GPERFTOOLS_TCMALLOC)
#include <gperftools/malloc_extension.h>
#endif

namespace mongo {

namespace {
MONGO_FAIL_POINT_DEFINE(buildingVectorIndex);
MONGO_FAIL_POINT_DEFINE(hangDuringRebuildVectorIndex);
MONGO_FAIL_POINT_DEFINE(hangFullValidateVectorIndex);
}


class VectorAccessMethod::BulkBuilderImpl : public IndexAccessMethod::BulkBuilder {
public:
    using Sorter = mongo::Sorter<KeyString::Value, mongo::NullValue>;

    BulkBuilderImpl(SortedDataIndexAccessMethod* iam,
                    size_t maxMemoryUsageBytes,
                    StringData dbName);

    BulkBuilderImpl(SortedDataIndexAccessMethod* iam,
                    size_t maxMemoryUsageBytes,
                    const IndexStateInfo& stateInfo,
                    StringData dbName);

    virtual ~BulkBuilderImpl();

    Status insert(OperationContext* opCtx,
                  const CollectionPtr& collection,
                  const BSONObj& obj,
                  const RecordId& loc,
                  const InsertDeleteOptions& options,
                  const std::function<void()>& saveCursorBeforeWrite,
                  const std::function<void()>& restoreCursorAfterWrite) final;

    Status commit(OperationContext* opCtx,
                  const CollectionPtr& collection,
                  bool dupsAllowed,
                  int32_t yieldIterations,
                  const KeyHandlerFn& onDuplicateKeyInserted,
                  const RecordIdHandlerFn& onDuplicateRecord) final;

    Status insert(OperationContext* opCtx,
                  const BSONObj& obj,
                  const RecordId& loc);
    Status commit(OperationContext* opCtx);

    const MultikeyPaths& getMultikeyPaths() const final;

    bool isMultikey() const final;

    IndexStateInfo persistDataForShutdown() final;

    virtual void onAbort(OperationContext* opCtx) final;

private:
    ThreadPool::Options _getThreadPoolOptions();

private:
    VectorAccessMethod* _iam = nullptr;
    bool _replaceOnDuplicated = true;
    int64_t _keysInserted = 0;
    std::mutex _statusMutex;
    Status _builderStatus = Status::OK();
    bool _threadPoolStarted = false;
    ThreadPool _threadPool;
};

VectorAccessMethod::VectorAccessMethod(IndexCatalogEntry* btreeState,
                                       std::unique_ptr<SortedDataInterface> btree)
    : SortedDataIndexAccessMethod(btreeState, std::move(btree))
{
    _definition = VectorSearchDefinition::parse(
                    {"VectorSearchDefinition Parser"},
                    btreeState->descriptor()->getVectorSearchDefinition());
    _definition.set_rebuildIndex(boost::none);
    switch(_definition.getType()) {
        case VectorIndexTypeEnum::HNSW:
        case VectorIndexTypeEnum::HNSW_SQ8:
        case VectorIndexTypeEnum::HNSW_PQ8:
            _index = std::make_shared<VectorIndexHNSW>(_indexCatalogEntry,  _definition);
            uassert(ErrorCodes::InternalError, "Out of memory while building hnsw index", _index);
            break;
        case VectorIndexTypeEnum::IVF:
        case VectorIndexTypeEnum::IVF_SQ8:
        case VectorIndexTypeEnum::IVF_PQ8:
            _index = std::make_shared<VectorIndexIVF>(_indexCatalogEntry, _definition);
            uassert(ErrorCodes::InternalError, "Out of memory while building ivf index", _index);
            break;
        default:
            fassert(ErrorCodes::InternalError, "unknown index type");
            break;
    }
    invariant(_index);
}

VectorAccessMethod::~VectorAccessMethod() {
    _index.reset();
#if defined(MONGO_HAVE_GPERFTOOLS_TCMALLOC)
    MallocExtension::instance()->ReleaseFreeMemory();
#endif
}

void VectorAccessMethod::onClose(OperationContext* opCtx) {
    IndexCacheFlushStats stats;
    _index->flushCache(opCtx, _newInterface, false, 0, stats);
    _index->close(opCtx, _newInterface);
    SortedDataIndexAccessMethod::onClose(opCtx);
}

Status VectorAccessMethod::onRecovery(OperationContext* opCtx,
                                      const Collection* coll,
                                      bool fromUnclean) {
    bool needRebuild = false;
    bool needTruncate = false;
    NamespaceString ns = _indexCatalogEntry->getNSSFromCatalog(opCtx);
    const std::string& indexName = _indexCatalogEntry->descriptor()->indexName();
    if (!_index->needRecoveryCache()) {
        return Status::OK();
    }
    auto digestRes = _index->loadMetadata(opCtx, _newInterface);
    if (!digestRes.isOK()) {
        LOGV2_WARNING(7000052,
                      "Failed to load index metadata",
                      "namespace"_attr = ns,
                      "index"_attr = indexName,
                      "status"_attr = digestRes.getStatus());
        if (_index->needCacheConsist()) {
            needRebuild = true;
        } else {
            needTruncate = true;
        }
    } else if (_index->needCacheConsist()) {
        const auto& digest = digestRes.getValue();
        if (!digest._hasDurability) {
            const Timestamp& savedPoint = digest._savedPoint;
            auto storageInterface = repl::StorageInterface::get(opCtx->getServiceContext());
            auto recoveryPoint = storageInterface->getRecoveryTimestamp(opCtx->getServiceContext());
            LOGV2_INFO(
                7000060,
                "Check rebuld index by timestamp",
                "namespace"_attr = ns,
                "index"_attr = indexName,
                "saved oplog timestamp"_attr = savedPoint,
                "current oplog timestamp"_attr = recoveryPoint
            );
            if (!recoveryPoint) {
                // no recovery timestamp
                needRebuild = fromUnclean;
            } else if (savedPoint != recoveryPoint) {
                // will replay from recovery point, so if save point >= recovery
                // point, the index is valid
                if (savedPoint < recoveryPoint) {
                    needRebuild = true;
                } else if (savedPoint > recoveryPoint) {
                    needRebuild = fromUnclean;
                }
            }
        } else {
            LOGV2_INFO(
                7000303,
               "Check rebuld index with durability",
               "namespace"_attr = ns,
               "index"_attr = indexName,
               "hasDurability"_attr = digest._hasDurability
            );
        }
    }
    BSONObj def = _definition.toBSON();
    if (!needRebuild) {
        LOGV2_INFO(7000050,
                   "Start to load vector index",
                   "namespace"_attr = ns,
                   "index"_attr = indexName,
                   "definition"_attr = def);
        Status res = _index->loadCache(opCtx, _newInterface);
        if (!res.isOK()) {
            LOGV2_WARNING(7000053,
                          "Failed to load index cache",
                          "namespace"_attr = ns,
                          "index"_attr = indexName,
                          "status"_attr = res);
            needRebuild = true;
        }
        LOGV2_INFO(7000051,
                   "Finished to load vector index",
                   "namespace"_attr = ns,
                   "index"_attr = indexName,
                   "definition"_attr = def);
    }

    if (needRebuild) {
        LOGV2_INFO(7000054,
                   "Start to rebuild index",
                   "namespace"_attr = ns,
                   "index"_attr = indexName,
                   "definition"_attr = def);
        Status res = _rebuild(opCtx, coll);
        if (!res.isOK()) {
            LOGV2_WARNING(7000055,
                          "Failed to rebuild index",
                          "namespace"_attr = ns,
                          "index"_attr = indexName,
                          "status"_attr = res);
            return res;
        }
        LOGV2_INFO(7000056,
                   "Finished to rebuild index",
                   "namespace"_attr = ns,
                   "index"_attr = indexName,
                   "definition"_attr = def);
    } else if (needTruncate) {
        LOGV2_INFO(7000300,
                   "Start to truncate index",
                   "namespace"_attr = ns,
                   "index"_attr = indexName,
                   "definition"_attr = def);
        _index->truncate(opCtx, _newInterface);
        LOGV2_INFO(7000301,
                   "Finished to truncate index",
                   "namespace"_attr = ns,
                   "index"_attr = indexName,
                   "definition"_attr = def);
    }
    return SortedDataIndexAccessMethod::onRecovery(opCtx, coll, needRebuild);
}

bool VectorAccessMethod::onFlush(
    OperationContext* opCtx,
    bool isMonitorClient,
    IndexCacheFlushStats& flushStats
) {
    if (isMonitorClient && _rebuildingTag == RebuildTag::kRebuildTarget) {
        LOGV2(
            7000338,
            "Skip flush temporary rebuliding vector index",
            "index"_attr = _indexCatalogEntry->descriptor()->indexName()
        );
        return true;
    }
    if (_index->isMetadataReady()) {
        size_t batchSize =
            isMonitorClient ? gVectorIndexMonitorBatchSize.load() : 0;
        return _index->flushCache(opCtx, _newInterface, isMonitorClient, batchSize, flushStats);
    }
    return true;
}

void VectorAccessMethod::onBackup(OperationContext* opCtx) {
    if (_index->isMetadataReady()) {
        IndexCacheFlushStats stats;
        _index->flushCache(opCtx, _newInterface, false, 0, stats);
    }
    SortedDataIndexAccessMethod::onBackup(opCtx);
}

void VectorAccessMethod::getStats(
    OperationContext* opCtx, MutableDocument& res, bool diagnostic
) {
    if (_index->isMetadataReady()) {
        _index->getStats(opCtx, res, diagnostic);
    }
    SortedDataIndexAccessMethod::getStats(opCtx, res, diagnostic);
}

bool VectorAccessMethod::validateExtraKey(
    const KeyString::Value& keyString,
    IndexExtraValidateResult* result,
    bool firstPass
) const {
    return _index->validateExtraKey(keyString, result, firstPass);
}

std::unique_ptr<VectorIndexInterface::VectorSearchContext>
VectorAccessMethod::createSearchContext(vector_index::Vector &&query,
                                        const VectorSearchSpec &request,
                                        long long limit) {
    return _index->createSearchContext(std::move(query), request, limit);
}

VectorIndexInterface::SearchResult
VectorAccessMethod::searchKnn(
    OperationContext* opCtx,
    VectorIndexInterface::VectorSearchContext &context
) {
    return _index->search(opCtx, context, _newInterface);
}

Status VectorAccessMethod::prepareRebuild(
    OperationContext* opCtx,
    const CollectionPtr& collection
) {
    Status res = _index->prepareRebuild(opCtx, _newInterface, collection);
#if defined(MONGO_HAVE_GPERFTOOLS_TCMALLOC)
    MallocExtension::instance()->ReleaseFreeMemory();
#endif
    return res;
}

bool VectorAccessMethod::canPrepareFromMetadata() const {
    return _definition.getType() == VectorIndexTypeEnum::HNSW_PQ8 ||
           _definition.getType() == VectorIndexTypeEnum::IVF ||
           _definition.getType() == VectorIndexTypeEnum::IVF_SQ8 ||
           _definition.getType() == VectorIndexTypeEnum::IVF_PQ8;
}

Status VectorAccessMethod::prepareFromRemote(
    OperationContext* opCtx,
    const CollectionPtr& collection,
    DBClientConnection* remoteClient
) {
    return _index->prepareFromRemote(opCtx, _newInterface, collection, remoteClient);
}

Status VectorAccessMethod::prepareFromLocal(
    OperationContext* opCtx,
    const CollectionPtr& collection,
    IndexAccessMethod* source
) {
    VectorAccessMethod* vam = dynamic_cast<VectorAccessMethod*>(source);
    if (vam) {
        VectorIndexInterface* sourceInterface = vam->_index.get();
        invariant(sourceInterface);
        if (sourceInterface) {
            return _index->prepareFromLocal(
                opCtx, _newInterface, collection, sourceInterface);
        }
    }
    return Status::OK();
}

void VectorAccessMethod::doGetKeys(OperationContext* opCtx,
                                   const CollectionPtr& collection,
                                   SharedBufferFragmentBuilder& pooledBufferBuilder,
                                   const BSONObj& obj,
                                   GetKeysContext context,
                                   KeyStringSet* keys,
                                   KeyStringSet* multikeyMetadataKeys,
                                   MultikeyPaths* multikeyPaths,
                                   boost::optional<RecordId> id) const {
    _index->doGetKeys(
        opCtx,
        collection,
        pooledBufferBuilder,
        obj,
        context,
        keys,
        multikeyMetadataKeys,
        multikeyPaths,
        id
    );
}

Status VectorAccessMethod::_onInsert(
    OperationContext* opCtx,
    const CollectionPtr& collection,
    const BSONObj& doc,
    const RecordId& loc,
    const InsertDeleteOptions& options
) {
    if (_index->needCacheConsist()) {
        auto data = _index->generateVectorFromRecord(doc);
        if (!data.isOK()) {
            auto status = data.getStatus();
            if (status.code() == ErrorCodes::TypeMismatch) {
                // Ignore type mismatch error for vector index
                status = Status::OK();
            }
            return status;
        }
        return _index->insert(
            opCtx, collection, data.getValue(), loc, options, _newInterface);
    }
    return Status::OK();
}

void VectorAccessMethod::_onRemove(OperationContext* opCtx,
                                   const CollectionPtr& collection,
                                   const BSONObj& doc,
                                   const RecordId& loc,
                                   const InsertDeleteOptions& options) {
    if (_index->needCacheConsist()) {
        auto status = _index->checkVector(doc);
        if (status.code() == ErrorCodes::TypeMismatch) {
            // Ignore type mismatch error for vector index
            return;
        }
        // try remove the record anyway
        _index->remove(opCtx, collection, loc, options, _newInterface);
    }
}

Status VectorAccessMethod::_onUpdate(OperationContext* opCtx,
                                     const CollectionPtr& collection,
                                     const BSONObj& oldDoc,
                                     const BSONObj& newDoc,
                                     const RecordId& loc,
                                     const InsertDeleteOptions& options) {
    if (_index->needCacheConsist()) {
        auto status = Status::OK();
        auto oldDocStatus = _index->checkVector(oldDoc);
        auto newDocVector = _index->generateVectorFromRecord(newDoc);
        if (oldDocStatus.isOK() && newDocVector.isOK()) {
            // Update vector index record
            status = _index->update(
                opCtx, collection, newDocVector.getValue(), loc, options, _newInterface);
        } else if (oldDocStatus.isOK() && !newDocVector.isOK()) {
            status = newDocVector.getStatus();
            if (status.code() == ErrorCodes::TypeMismatch) {
                // Remove the old vector index record
                _index->remove(opCtx, collection, loc, options, _newInterface);
                status = Status::OK();
            } else {
                status = newDocVector.getStatus();
            }
        } else if (!oldDocStatus.isOK() && newDocVector.isOK()) {
            if (oldDocStatus.code() == ErrorCodes::TypeMismatch) {
                // Insert the vector index record for new doc
                status = _index->insert(
                    opCtx, collection, newDocVector.getValue(), loc, options, _newInterface);
            } else {
                // we should report error
                status = oldDocStatus;
            }
        } else {
            // we should report error
            status = newDocVector.getStatus();
        }
        return status;
    }
    return Status::OK();
}

Status VectorAccessMethod::_rebuild(OperationContext* opCtx,
                                    const Collection* collection) {
    invariant(collection);
    _index->truncate(opCtx, _newInterface);
    CollectionPtr collPtr(collection, CollectionPtr::NoYieldTag());
    Status res = _index->prepareRebuild(opCtx, _newInterface, collPtr);
    if (!res.isOK()) {
        return res;
    }
    static const char* curopMessage = "Index Rebuild: scan collection";
    ProgressMeterHolder progress;
    {
        stdx::unique_lock<Client> lk(*opCtx->getClient());
        progress.set(CurOp::get(opCtx)->setProgress_inlock(curopMessage));
    }
    progress->reset(collection->numRecords(opCtx), 3, 1);
    BulkBuilderImpl builder(this, 0, collection->ns().toString());
    auto cursor = collection->getCursor(opCtx);
    int32_t count = 0;
    while (auto record = cursor->next()) {
        // check interrupt
        static const int kCheckStep = 10000;
        ++count;
        if (count % kCheckStep == 0) {
            opCtx->checkForInterrupt();
            count = 0;
        }
        BSONObj recordData = record->data.toBson();
        RecordId loc = record->id;
        res = builder.insert(opCtx, recordData, loc);
        if (!res.isOK()) {
            return res;
        }
        progress->hit(1);
    }
    progress->finished();
    res = builder.commit(opCtx);
#if defined(MONGO_HAVE_GPERFTOOLS_TCMALLOC)
    MallocExtension::instance()->ReleaseFreeMemory();
#endif
    return res;
}

Status VectorAccessMethod::insertForRebuild(OperationContext* opCtx,
                                            const BSONObj& obj,
                                            const RecordId& loc,
                                            bool replaceOnDuplicated) {
    auto data = _index->generateVectorFromRecord(obj);
    if (!data.isOK()) {  // Change report error code for create index operation
        auto status = data.getStatus();
        if (status.code() == ErrorCodes::TypeMismatch) {
            // Ignore type mismatch error for vector index
            status = Status::OK();
        } else {
            status = {
                ErrorCodes::CannotCreateIndex,
                data.getStatus().reason()
            };
        }
        return status;
    }
    return _index->insertForRebuild(
        opCtx, data.getValue(), loc, replaceOnDuplicated, _newInterface);
}

Status VectorAccessMethod::optimizeForRebuild(OperationContext* opCtx) {
    Status res = _index->optimizeForRebuild(opCtx);
#if defined(MONGO_HAVE_GPERFTOOLS_TCMALLOC)
    MallocExtension::instance()->ReleaseFreeMemory();
#endif
    return res;
}

Status VectorAccessMethod::commitRebuild(OperationContext* opCtx) {
    return _index->commitRebuild(opCtx, _newInterface);
}

void VectorAccessMethod::validate(OperationContext* opCtx,
                                  int64_t* numKeys,
                                  IndexValidateResults* fullResults) const {
    if (MONGO_unlikely(hangFullValidateVectorIndex.shouldFail())) {
        LOGV2_INFO(
            7000384,
            "hangFullValidateVectorIndex",
            "indexName"_attr = _descriptor->indexName()
        );
        hangFullValidateVectorIndex.pauseWhileSet(opCtx);
    }
    LOGV2_DEBUG(
        7000380,
        2,
        "Start validate vector index"
    );
    _index->fullValidate(opCtx, _newInterface, numKeys, fullResults);
    LOGV2_DEBUG(
        7000381,
        2,
        "Finish validate vector index"
    );
}

std::unique_ptr<IndexAccessMethod::BulkBuilder>
VectorAccessMethod::initiateBulk(
    size_t maxMemoryUsageBytes,
    const boost::optional<IndexStateInfo>& stateInfo,
    StringData dbName
) {
    if (_index->needCacheConsist()) {
        return stateInfo
            ? std::make_unique<BulkBuilderImpl>(this, maxMemoryUsageBytes, *stateInfo, dbName)
            : std::make_unique<BulkBuilderImpl>(this, maxMemoryUsageBytes, dbName);
    }
    return SortedDataIndexAccessMethod::initiateBulk(maxMemoryUsageBytes, stateInfo, dbName);
}

VectorAccessMethod::BulkBuilderImpl::BulkBuilderImpl(SortedDataIndexAccessMethod* iam,
                                                     size_t maxMemoryUsageBytes,
                                                     StringData dbName)
    : _iam(dynamic_cast<VectorAccessMethod*>(iam)),
      _threadPool(_getThreadPoolOptions()) {
    invariant(_iam);
    countNewBuildInStats();
}

VectorAccessMethod::BulkBuilderImpl::BulkBuilderImpl(SortedDataIndexAccessMethod* iam,
                                                     size_t maxMemoryUsageBytes,
                                                     const IndexStateInfo& stateInfo,
                                                     StringData dbName)
    : _iam(dynamic_cast<VectorAccessMethod*>(iam)),
      _keysInserted(stateInfo.getNumKeys().value_or(0)),
      _threadPool(_getThreadPoolOptions()) {
    invariant(_iam);
    countResumedBuildInStats();
}

VectorAccessMethod::BulkBuilderImpl::~BulkBuilderImpl() {
    if (_threadPoolStarted) {
        _threadPool.shutdown();
        _threadPool.join();
        _threadPoolStarted = false;
    }
}

Status VectorAccessMethod::BulkBuilderImpl::insert(
    OperationContext* opCtx,
    const CollectionPtr& collection,
    const BSONObj& obj,
    const RecordId& loc,
    const InsertDeleteOptions& options,
    const std::function<void()>& saveCursorBeforeWrite,
    const std::function<void()>& restoreCursorAfterWrite) {
    return insert(opCtx, obj, loc);
}

const MultikeyPaths& VectorAccessMethod::BulkBuilderImpl::getMultikeyPaths() const {
    static MultikeyPaths empty;
    return empty;
}

bool VectorAccessMethod::BulkBuilderImpl::isMultikey() const {
    return false;
}

IndexStateInfo VectorAccessMethod::BulkBuilderImpl::persistDataForShutdown() {
    IndexStateInfo stateInfo;
    stateInfo.setNumKeys(_keysInserted);
    return stateInfo;
}

void VectorAccessMethod::BulkBuilderImpl::onAbort(OperationContext* opCtx) {
    if (_threadPoolStarted) {
        _threadPool.shutdown();
        _threadPool.join();
        _threadPoolStarted = false;
    }
}

Status VectorAccessMethod::BulkBuilderImpl::commit(
    OperationContext* opCtx,
    const CollectionPtr& collection,
    bool dupsAllowed,
    int32_t yieldIterations,
    const KeyHandlerFn& onDuplicateKeyInserted,
    const RecordIdHandlerFn& onDuplicateRecord) {
    return commit(opCtx);
}

Status VectorAccessMethod::BulkBuilderImpl::insert(OperationContext* opCtx,
                                                   const BSONObj& obj,
                                                   const RecordId& loc) {
    if (!_threadPoolStarted) {
        _replaceOnDuplicated = !_iam->getInterface()->isCacheEmpty();
        _threadPool.startup();
        _threadPoolStarted = true;
    }
    BSONObj record = obj.copy();
    int64_t lastRemain = _threadPool.getStats().numPendingTasks;
    static const int64_t kMaxRunningInsert = 10000;
    static const int64_t kWaitRunningInsert = 2000;
    static const int kWaitJobSec = 1;
    if (lastRemain > kMaxRunningInsert) {
        // too many unfinished jobs, wait for a while
        (void)_threadPool.waitForIdle(kWaitRunningInsert, kWaitJobSec);
    }
    hangDuringRebuildVectorIndex.pauseWhileSet(opCtx);
    _threadPool.schedule([
        this,
        recordData = std::move(record),
        recordID = std::move(loc)
    ](Status status) mutable {
        if (!status.isOK()) {
            std::unique_lock<std::mutex> lock(_statusMutex);
            if (_builderStatus.isOK()) {
                _builderStatus = status;
            }
            return;
        }
        auto opCtx = Client::getCurrent()->getOperationContext();
        ServiceContext::UniqueOperationContext opCtxPtr;
        if (!opCtx) {
            opCtxPtr = cc().makeOperationContext();
            opCtx = opCtxPtr.get();
        }
        status = _iam->insertForRebuild(opCtx, recordData, recordID, _replaceOnDuplicated);
        if (!status.isOK()) {
            std::unique_lock<std::mutex> lock(_statusMutex);
            if (_builderStatus.isOK()) {
                _builderStatus = status;
            }
        }
    });

    if (MONGO_unlikely(buildingVectorIndex.shouldFail())) {
        return Status(ErrorCodes::CannotCreateIndex,
                      "FailPoint on buildingVectorIndex");
    }

    if (!_builderStatus.isOK()) {
        return Status(
            ErrorCodes::CannotCreateIndex,
            _builderStatus.reason()
        );
    }
    ++_keysInserted;
    return Status::OK();
}

Status VectorAccessMethod::BulkBuilderImpl::commit(OperationContext* opCtx) {
    const char* curopMessage = "Index Build: inserting keys into index";
    ProgressMeterHolder pm;
    {
        stdx::unique_lock<Client> lk(*opCtx->getClient());
        pm.set(CurOp::get(opCtx)->setProgress_inlock(curopMessage));
        pm->reset( _keysInserted, 3, 1);
    }
    int64_t lastRemain = _threadPool.getStats().numPendingTasks;
    pm.hit(_keysInserted - lastRemain);
    while (!_threadPool.waitForIdle(3)) {
        if (!_builderStatus.isOK()) {
            break;
        }
        int64_t curRemain = _threadPool.getStats().numPendingTasks;
        pm.hit(lastRemain - curRemain);
        lastRemain = curRemain;
    }
    pm.finished();

    if (_threadPoolStarted) {
        _threadPool.shutdown();
        _threadPool.join();
        _threadPoolStarted = false;
    }
    if (!_builderStatus.isOK()) {
        return Status(
            ErrorCodes::CannotCreateIndex,
            _builderStatus.reason()
        );
    }
    auto status = _iam->optimizeForRebuild(opCtx);
    if (!status.isOK()) {
        return status;
    }
    status = _iam->commitRebuild(opCtx);
    if (!status.isOK()) {
        return status;
    }
    return Status::OK();
}

ThreadPool::Options VectorAccessMethod::BulkBuilderImpl::_getThreadPoolOptions() {
    ThreadPool::Options options;
    options.poolName = "VectorIndexRebuild";
    options.maxThreads = gVectorIndexBuildThreadCount.load();
    options.onCreateThread = [](const std::string& threadName) {
        Client::initThread(threadName.c_str());
    };
    return options;
}

}  // namespace mongo
