/**
 *    Copyright (C) 2018-present MongoDB, Inc.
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

#include "mongo/base/error_codes.h"
#include "mongo/base/status_with.h"
#include "mongo/db/pipeline/document_source_densify.h"
#include "mongo/platform/compiler_gcc.h"
#include <cstddef>
#define MONGO_LOGV2_DEFAULT_COMPONENT ::mongo::logv2::LogComponent::kIndex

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
#include "mongo/db/repl/storage_interface.h"
#include "mongo/logv2/log.h"
#include "mongo/util/concurrency/thread_pool.h"
#include "mongo/util/progress_meter.h"

namespace mongo {

namespace {
MONGO_FAIL_POINT_DEFINE(buildingVectorIndex);
// Build vector from array in BSONElement
static StatusWith<std::unique_ptr<float[]>> getVector(
    const std::vector<BSONElement>& array, size_t requestDimensions) {
    std::unique_ptr<float[]> vec(new float[requestDimensions]);
    if (!vec) {
        return {
            ErrorCodes::InternalError,
            "Out of memory while getting vector from BSON array"
        };
    }

    fassert(7000060, array.size() == requestDimensions);
    size_t pos = 0;
    for (auto elem : array) {
        if (BSONType::NumberInt == elem.type()) {
            vec[pos++] = elem.numberInt();
        } else if (BSONType::NumberDouble == elem.type()) {
            vec[pos++] = elem.Double();
        } else if (BSONType::NumberLong == elem.type()) {
            vec[pos++] = elem.numberLong();
        } else {
            return {
                ErrorCodes::TypeMismatch,
                str::stream() << elem << " is not a number"
            };
        }
    }
    return std::move(vec);
}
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
    _index = std::make_shared<VectorIndexHNSW>(_indexCatalogEntry, _definition);
    uassert(ErrorCodes::InternalError, "Out of memory while building hnsw index", _index);
}

void VectorAccessMethod::onClose(OperationContext* opCtx) {
    _index->save(opCtx, _newInterface);
    SortedDataIndexAccessMethod::onClose(opCtx);
}

Status VectorAccessMethod::onRecovery(OperationContext* opCtx,
                                      const Collection* coll,
                                      bool fromUnclean) {
    bool needRebuild = false;
    NamespaceString ns = _indexCatalogEntry->getNSSFromCatalog(opCtx);
    const std::string& indexName = _indexCatalogEntry->descriptor()->indexName();
    BSONObj def = _definition.toBSON();
    Status res = _index->loadMetadata(opCtx, _newInterface);
    if (!res.isOK()) {
        LOGV2_WARNING(7000052,
                      "Failed to load index metadata",
                      "namespace"_attr = ns,
                      "index"_attr = indexName,
                      "status"_attr = res);
        needRebuild = true;
    } else {
        Timestamp savedPoint(_index->getLoadedTimestamp());
        auto storageInterface = repl::StorageInterface::get(opCtx->getServiceContext());
        auto recoveryPoint = storageInterface->getRecoveryTimestamp(opCtx->getServiceContext());
        LOGV2_INFO(7000052,
                   "Check rebuld index by timestamp",
                   "namespace"_attr = ns,
                   "index"_attr = indexName,
                   "saved oplog timestamp"_attr = savedPoint,
                   "current oplog timestamp"_attr = recoveryPoint);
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
    }
    if (!needRebuild) {
        LOGV2_INFO(7000050,
                   "Start to load vector index",
                   "namespace"_attr = ns,
                   "index"_attr = indexName,
                   "definition"_attr = def);
        Status res = _index->load(opCtx, _newInterface);
        if (!res.isOK()) {
            LOGV2_WARNING(7000053,
                          "Failed to load index",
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
    }
    return SortedDataIndexAccessMethod::onRecovery(opCtx, coll, needRebuild);
}

void VectorAccessMethod::onFlush(OperationContext* opCtx) {
    _index->save(opCtx, _newInterface);
    SortedDataIndexAccessMethod::onFlush(opCtx);
}

void VectorAccessMethod::onBackup(OperationContext* opCtx) {
    _index->save(opCtx, _newInterface);
    SortedDataIndexAccessMethod::onBackup(opCtx);
}

bool VectorAccessMethod::isCacheEmpty() const {
    return _index->isCacheEmpty();
}

void VectorAccessMethod::getStats(OperationContext* opCtx, MutableDocument& res) {
    _index->getStats(opCtx, res);
    SortedDataIndexAccessMethod::getStats(opCtx, res);
}

VectorIndexInterface::SearchResult
VectorAccessMethod::searchKnn(OperationContext* opCtx,
                              const VectorSearchSpec &request) {
    const std::vector<double> origVec = request.getQueryVector();
    // Check if dimension in query is the same with dimension in index definition
    uassert(ErrorCodes::InternalError,
            str::stream() << "Vector field is indexed with " << _definition.getNumDimensions()
                          << " dimensions but queried with " << origVec.size(),
            _definition.getNumDimensions() == static_cast<std::int32_t>(origVec.size()));

    std::unique_ptr<float []> vec(new float[origVec.size()]);
    uassert(ErrorCodes::InternalError,
            str::stream() << "Out of memory while executing searchKnn", vec);

    for (size_t i = 0; i < origVec.size(); i++) {
        vec[i] = origVec[i];
    }
    return _index->search(opCtx, vec, request);
}

void VectorAccessMethod::doGetKeys(OperationContext* opCtx,
                                   const CollectionPtr& collection,
                                   SharedBufferFragmentBuilder& pooledBufferBuilder,
                                   const BSONObj& obj,
                                   GetKeysContext context,
                                   KeyStringSet* keys,
                                   KeyStringSet* multikeyMetadataKeys,
                                   MultikeyPaths* multikeyPaths,
                                   boost::optional<RecordId> id) const {}

Status VectorAccessMethod::_onInsert(OperationContext* opCtx,
                                     const CollectionPtr& collection,
                                     const BSONObj& doc,
                                     const RecordId& loc,
                                     const InsertDeleteOptions& options) {
    auto data = _generateVector(doc);
    if (!data.isOK()) {
        auto status = data.getStatus();
        if (status.code() == ErrorCodes::TypeMismatch) {
            // Ignore type mismatch error for vector index
            status = Status::OK();
        }
        return status;
    }
    return _index->insert(opCtx, collection, data.getValue(), loc, options);
}

void VectorAccessMethod::_onRemove(OperationContext* opCtx,
                                   const CollectionPtr& collection,
                                   const BSONObj& doc,
                                   const RecordId& loc,
                                   const InsertDeleteOptions& options) {
    auto data = _generateVector(doc);
    if (!data.isOK()) {
        // Vector index record does not exist for current record
        return;
    }
    _index->remove(opCtx, collection, loc, options);
}

Status VectorAccessMethod::_onUpdate(OperationContext* opCtx,
                                     const CollectionPtr& collection,
                                     const BSONObj& oldDoc,
                                     const BSONObj& newDoc,
                                     const RecordId& loc,
                                     const InsertDeleteOptions& options) {
    auto status = Status::OK();
    auto oldDocVector = _generateVector(oldDoc);
    auto newDocVector = _generateVector(newDoc);
    if (oldDocVector.isOK() && newDocVector.isOK()) {
        // Update vector index record
        status = _index->update(opCtx, collection, newDocVector.getValue(), loc, options);
    } else if (oldDocVector.isOK() && !newDocVector.isOK()) {
        status = newDocVector.getStatus();
        if (status.code() == ErrorCodes::TypeMismatch) {
            // Remove the old vector index record
            _index->remove(opCtx, collection, loc, options);
            status = Status::OK();
        }
    } else if (!oldDocVector.isOK() && newDocVector.isOK()) {
        status = oldDocVector.getStatus();
        if (status.code() == ErrorCodes::TypeMismatch) {
            // Insert the vector index record for new doc
            status = _index->insert(opCtx, collection, newDocVector.getValue(), loc, options);
        }
    } else {
        // Do nothing for incorrect vector index record
    }
    return status;
}

StatusWith<std::unique_ptr<float[]>> VectorAccessMethod::_generateVector(const BSONObj& doc) {
    // Get path from keyPattern
    auto keyPattern = _descriptor->keyPattern();
    StringData elePath = keyPattern.firstElementFieldName();
    BSONElement ele = doc.getField(elePath);
    if (ele.eoo()) {
        return {
            ErrorCodes::TypeMismatch,
            str::stream() << "Field " << elePath << " not found in record"
        };
    }

    if (ele.type() != BSONType::Array) {
        return {
            ErrorCodes::TypeMismatch,
            str::stream() << "Field " << elePath << " is not an array"
        };
    }

    auto vect = ele.Array();
    auto dimensions = _definition.getNumDimensions();
    if (vect.size() != (size_t)dimensions) {
        return {
            ErrorCodes::TypeMismatch,
            str::stream() << "Data in Field " << elePath
                        << " dimension is not equal to dimension in "
                        << IndexDescriptor::kVectorSearchDefinitionFieldName
        };
    }

    return getVector(vect, dimensions);
}

Status VectorAccessMethod::_rebuild(OperationContext* opCtx,
                                    const Collection* collection) {
    invariant(collection);
    _index->truncate(opCtx, _newInterface);
    BulkBuilderImpl builder(this, 0, collection->ns().toString());
    auto cursor = collection->getCursor(opCtx);
    while (auto record = cursor->next()) {
        BSONObj recordData = record->data.toBson();
        RecordId loc = record->id;
        Status res = builder.insert(opCtx, recordData, loc);
        if (!res.isOK()) {
            return res;
        }
    }
    return builder.commit(opCtx);
}

Status VectorAccessMethod::insertForRebuild(OperationContext* opCtx,
                                            const BSONObj& obj,
                                            const RecordId& loc,
                                            bool replaceOnDuplicated) {
    auto data = _generateVector(obj);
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
    return _index->insertForRebuild(opCtx, data.getValue(), loc, replaceOnDuplicated);
}

Status VectorAccessMethod::optimizeForRebuild(OperationContext* opCtx) {
    return _index->optimizeForRebuild(opCtx);
}

std::unique_ptr<IndexAccessMethod::BulkBuilder> VectorAccessMethod::initiateBulk(
    size_t maxMemoryUsageBytes,
    const boost::optional<IndexStateInfo>& stateInfo,
    StringData dbName) {
    return stateInfo
        ? std::make_unique<BulkBuilderImpl>(this, maxMemoryUsageBytes, *stateInfo, dbName)
        : std::make_unique<BulkBuilderImpl>(this, maxMemoryUsageBytes, dbName);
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
        if (_iam->needCache()) {
            _replaceOnDuplicated = !_iam->isCacheEmpty();
        }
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
        return _builderStatus;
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
        return _builderStatus;
    }
    return _iam->optimizeForRebuild(opCtx);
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
