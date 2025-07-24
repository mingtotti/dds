/**
 *    Copyright (C) 2025-present SequoiaDB Ltd.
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

#define MONGO_LOGV2_DEFAULT_COMPONENT ::mongo::logv2::LogComponent::kCommand

#include <string>
#include <vector>

#include "mongo/db/auth/action_set.h"
#include "mongo/db/auth/action_type.h"
#include "mongo/db/auth/privilege.h"
#include "mongo/db/catalog_raii.h"
#include "mongo/db/catalog/collection.h"
#include "mongo/db/catalog/database.h"
#include "mongo/db/catalog/multi_index_block.h"
#include "mongo/db/commands.h"
#include "mongo/db/concurrency/exception_util.h"
#include "mongo/db/index/index_cache_manager.h"
#include "mongo/db/index/vector_access_method.h"
#include "mongo/db/jsobj.h"
#include "mongo/db/repl/replication_coordinator.h"
#include "mongo/logv2/log.h"

namespace mongo {

namespace {

std::string nextRebuildName() {
    static AtomicWord<unsigned> vectorIndexRebuildCounter;
    return "_vector_index_rebuild_" +
        std::to_string(vectorIndexRebuildCounter.fetchAndAdd(1));
}

MONGO_FAIL_POINT_DEFINE(hangAfterRebuildInserts);
MONGO_FAIL_POINT_DEFINE(hangAfterRebuildCommit);
MONGO_FAIL_POINT_DEFINE(rollbackAfterRebuildRename);
MONGO_FAIL_POINT_DEFINE(rollbackAfterRebuildRefresh);
MONGO_FAIL_POINT_DEFINE(crashAfterRebuildRename);

}

class RebuildVectorIndexCmd : public BasicCommand {
public:
    RebuildVectorIndexCmd() : BasicCommand("rebuildVectorIndex") {}

    virtual bool supportsWriteConcern(const BSONObj& cmd) const override {
        return false;
    }

    virtual bool adminOnly() const override {
        return false;
    }

    AllowedOnSecondary secondaryAllowed(ServiceContext*) const override {
        return AllowedOnSecondary::kAlways;
    }

    bool allowsAfterClusterTime(const BSONObj& cmd) const override {
        return false;
    }

    bool canIgnorePrepareConflicts() const override {
        return false;
    }

    bool maintenanceOk() const override {
        return false;
    }

    std::string help() const override {
        return str::stream() << "Rebuild a vector index";
    }

    virtual void addRequiredPrivileges(const std::string& dbname,
                                       const BSONObj& cmdObj,
                                       std::vector<Privilege>* out) const override {
        ActionSet actions;
        actions.addAction(ActionType::reIndex);
        out->push_back(Privilege(parseResourcePattern(dbname, cmdObj), actions));
    }

    bool run(OperationContext* opCtx,
             const std::string& dbname,
             const BSONObj& cmdObj,
             BSONObjBuilder& result) override {
        NamespaceString nss =
            CommandHelpers::parseNsCollectionRequired(dbname, cmdObj);
        std::string rebuildIndexName;
        if (!cmdObj.hasField("index")) {
            uasserted(
                ErrorCodes::InvalidOptions,
                "Missing \"index\" field"
            );
        }
        if (cmdObj.getField("index").type() != BSONType::String) {
            uasserted(
                ErrorCodes::InvalidOptions,
                "\"index\" field must be a string"
            );
        }
        std::string indexName = cmdObj["index"].String();
        bool retrain = true;
        if (cmdObj.hasField("retrain")) {
            retrain = cmdObj["retrain"].trueValue();
        }
        repl::ReplicationCoordinator* replCoord = repl::ReplicationCoordinator::get(opCtx);
        if (replCoord && replCoord->getMemberState().primary() && !cmdObj["force"].trueValue()) {
            uasserted(
                ErrorCodes::NotSecondary,
                "Will not run rebuildVectorIndex on an active replica set "
                "primary. Use force:true to force."
            );
            return false;
        }
        std::vector<BSONObj> all;
        std::unique_ptr<MultiIndexBlock> indexer = nullptr;
        boost::optional<NamespaceStringOrUUID> collectionUUID;
        std::string rebuildIndexIdent;
        IndexType indexType;
        // register for rebuild
        {
            AutoGetCollection autoColl(opCtx, nss, MODE_IX);
            uassert(
                ErrorCodes::NamespaceNotFound,
                str::stream() << "Collection " << nss.toString() << " does not exist",
                autoColl
            );
            collectionUUID = NamespaceStringOrUUID(nss.db().toString(), autoColl->uuid());
            auto desc = autoColl->getIndexCatalog()->findIndexByName(opCtx, indexName);
            uassert(
                ErrorCodes::IndexNotFound,
                str::stream() << "Index " << indexName << " on " << nss.toString() << " does not exist",
                desc
            );
            uassert(
                ErrorCodes::IndexNotFound,
                str::stream() << "Index " << indexName << " on " << nss.toString() << " is not a vector index",
                (desc->getIndexType() == IndexType::INDEX_VECTOR ||
                    desc->getIndexType() == IndexType::INDEX_SPARSE_VECTOR)
            );
            indexType = desc->getIndexType();
            if (desc->getEntry() &&
                desc->getEntry()->accessMethod() &&
                desc->getEntry()->accessMethod()->isRebuilding()) {
                uasserted(
                    ErrorCodes::IndexBuildAlreadyInProgress,
                    str::stream() << "Index " << indexName << " on " << nss.toString() << " is already being rebuilt"
                );
            }
            auto& ident = desc->getEntry()->getIdent();
            if (!IndexCacheManager::get(opCtx)->registerRebuild(ident, true)) {
                uasserted(
                    ErrorCodes::IndexBuildAlreadyInProgress,
                    str::stream() << "Index " << indexName << " on " << nss.toString() << " is already being rebuilt"
                );
            }
            rebuildIndexIdent = ident;
        }
        ScopeGuard unmarkRebuildOnExit([&] {
            AutoGetCollection autoColl(
                opCtx, collectionUUID.get_value_or(NamespaceStringOrUUID(nss)), MODE_IX);
            if (autoColl) {
                IndexCacheManager::get(opCtx)->unmarkRebuilding(rebuildIndexIdent);
            }
        });
        // create temporary rebuilding index
        {
            AutoGetCollection autoColl(
                opCtx, collectionUUID.get_value_or(NamespaceStringOrUUID(nss)), MODE_X);
            uassert(
                ErrorCodes::NamespaceNotFound,
                str::stream() << "Collection " << nss.toString() << " does not exist",
                autoColl
            );
            auto desc = autoColl->getIndexCatalog()->findIndexByName(opCtx, indexName);
            uassert(
                ErrorCodes::IndexNotFound,
                str::stream() << "Index " << indexName << " on " << nss.toString() << " does not exist",
                desc
            );
            uassert(
                ErrorCodes::IndexNotFound,
                str::stream() << "Index " << indexName << " on " << nss.toString() << " is not a vector index",
                desc->getIndexType() == indexType
            );
            while (true) {
                rebuildIndexName = indexName + nextRebuildName();
                if (!autoColl->getIndexCatalog()->findIndexByName(opCtx, rebuildIndexName)) {
                    break;
                }
            }
            LOGV2_INFO(
                7000327,
                "Got rebuild vector index",
                "ns"_attr = nss.toString(),
                "indexName"_attr = indexName,
                "retrain"_attr = retrain,
                "info"_attr = desc->infoObj(),
                "rebuildIndexName"_attr = rebuildIndexName
            );
            BSONObjBuilder bob;
            for (auto&& elem : desc->infoObj()) {
                auto fieldName = elem.fieldNameStringData();
                if (IndexDescriptor::kIndexNameFieldName == fieldName) {
                    bob.append(IndexDescriptor::kIndexNameFieldName, rebuildIndexName);
                } else if (IndexDescriptor::kVectorSearchDefinitionFieldName == fieldName) {
                    auto vsd = elem.Obj();
                    BSONObjBuilder vsdBuilder(bob.subobjStart(IndexDescriptor::kVectorSearchDefinitionFieldName));
                    for (auto&& vsdElem : vsd) {
                        auto vsdFieldName = vsdElem.fieldNameStringData();
                        if (VectorSearchDefinition::k_rebuildIndexFieldName != vsdFieldName) {
                            vsdBuilder.append(vsdElem);
                        }
                    }
                    vsdBuilder.append(VectorSearchDefinition::k_rebuildIndexFieldName, indexName);
                    vsdBuilder.doneFast();
                } else {
                    bob.append(elem);
                }
            }
            all.push_back(bob.obj());
            CollectionWriter collection(opCtx, autoColl);
            indexer = std::make_unique<MultiIndexBlock>();
            indexer->setIndexBuildMethod(IndexBuildMethod::kForeground);

            writeConflictRetry(opCtx, "createRebuildIndexes", nss.ns(), [&] {
                WriteUnitOfWork wunit(opCtx);
                auto res = indexer->init(
                    opCtx, collection, all, MultiIndexBlock::kNoopOnInitFn, false, boost::none, true);
                uassertStatusOK(res.getStatus());
                wunit.commit();
            });
            {
                auto rebuildDesc = collection->getIndexCatalog()->findIndexByName(
                    opCtx,
                    rebuildIndexName,
                    IndexCatalog::InclusionPolicy::kReady |
                        IndexCatalog::InclusionPolicy::kUnfinished |
                        IndexCatalog::InclusionPolicy::kFrozen
                );
                uassert(
                    ErrorCodes::IndexNotFound,
                    str::stream() << "Temporary rebuild index " << rebuildIndexName << " on " << nss.toString() << " has been dropped",
                    rebuildDesc
                );
                if (rebuildDesc && rebuildDesc->getEntry()) {
                    IndexCacheManager::get(opCtx)->registerRebuild(
                        rebuildDesc->getEntry()->getIdent(), false);
                }
            }
        }

        ScopeGuard abortRebuildOnExit([&] {
            Status status = Status::OK();
            try {
                AutoGetCollection autoColl(
                    opCtx, collectionUUID.get_value_or(NamespaceStringOrUUID(nss)), MODE_X);
                if (autoColl) {
                    CollectionWriter collection(opCtx, autoColl);
                    indexer->abortIndexBuild(opCtx, collection, MultiIndexBlock::kNoopOnCleanUpFn);
                }
            } catch (...) {
                status = exceptionToStatus();
            }
            if (!status.isOK()) {
                LOGV2(
                    7000336,
                    "Failed to abort rebuild vector index",
                    "ns"_attr = nss.toString(),
                    "index"_attr = indexName,
                    "rebuildIndexName"_attr = rebuildIndexName,
                    "error"_attr = status
                );
            }
        });

        // scan collection to temporary rebuilding index
        {
            AutoGetCollection autoColl(
                opCtx, collectionUUID.get_value_or(NamespaceStringOrUUID(nss)), MODE_IX);
            uassert(
                ErrorCodes::NamespaceNotFound,
                str::stream() << "Collection " << nss.toString() << " does not exist",
                autoColl
            );
            auto& collection = autoColl.getCollection();
            if (!collection->getIndexCatalog()->findIndexByName(
                opCtx,
                rebuildIndexName,
                IndexCatalog::InclusionPolicy::kReady |
                    IndexCatalog::InclusionPolicy::kUnfinished |
                    IndexCatalog::InclusionPolicy::kFrozen
            )) {
                uassert(
                    ErrorCodes::IndexNotFound,
                    str::stream() << "Temporary rebuild index " << rebuildIndexName << " on " << nss.toString() << " has been dropped",
                    false
                );
            }
            auto desc = collection->getIndexCatalog()->findIndexByName(opCtx, indexName);
            uassert(
                ErrorCodes::IndexNotFound,
                str::stream() << "Index " << indexName << " on " << nss.toString() << " does not exist",
                desc
            );
            if (!retrain) {
                // reuse the trained metadata of existing index
                auto am = desc->getEntry()->accessMethod();
                if (am) {
                    std::map<std::string, IndexAccessMethod *> indexMap{
                        {rebuildIndexName, am}
                    };
                    uassertStatusOK(
                        indexer->prepareRebuildFromLocal(opCtx, collection, indexMap)
                    );
                }
            }

            uassertStatusOK(
                indexer->insertAllDocumentsInCollection(opCtx, collection)
            );
            uassertStatusOK(
                indexer->drainBackgroundWrites(
                    opCtx,
                    RecoveryUnit::ReadSource::kNoTimestamp,
                    IndexBuildInterceptor::DrainYieldPolicy::kYield
                )
            );
        }

        hangAfterRebuildInserts.pauseWhileSet(opCtx);

        // commit temporary rebuilding index
        {
            AutoGetCollection autoColl(
                opCtx, collectionUUID.get_value_or(NamespaceStringOrUUID(nss)), MODE_X);
            uassert(
                ErrorCodes::NamespaceNotFound,
                str::stream() << "Collection " << nss.toString() << " does not exist",
                autoColl
            );
            CollectionWriter collection(opCtx, autoColl);
            uassert(
                ErrorCodes::IndexNotFound,
                str::stream() << "Temporary rebuild index " << rebuildIndexName << " on " << nss.toString() << " has been dropped",
                nullptr != collection->getIndexCatalog()->findIndexByName(
                    opCtx,
                    rebuildIndexName,
                    IndexCatalog::InclusionPolicy::kReady |
                        IndexCatalog::InclusionPolicy::kUnfinished |
                        IndexCatalog::InclusionPolicy::kFrozen
                )
            );
            uassert(
                ErrorCodes::IndexNotFound,
                str::stream() << "Index " << indexName << " on " << nss.toString() << " does not exist",
                nullptr != collection->getIndexCatalog()->findIndexByName(opCtx, indexName)
            );
            uassertStatusOK(
                indexer->drainBackgroundWrites(
                    opCtx,
                    RecoveryUnit::ReadSource::kNoTimestamp,
                    IndexBuildInterceptor::DrainYieldPolicy::kNoYield
                )
            );
            uassertStatusOK(
                indexer->checkConstraints(opCtx, autoColl.getCollection())
            );
            WriteUnitOfWork wunit(opCtx);
            uassertStatusOK(
                indexer->commit(
                    opCtx,
                    collection.getWritableCollection(),
                    MultiIndexBlock::kNoopOnCreateEachFn,
                    MultiIndexBlock::kNoopOnCommitFn
                )
            );
            wunit.commit();
        }
        abortRebuildOnExit.dismiss();

        hangAfterRebuildCommit.pauseWhileSet(opCtx);

        ScopeGuard abortSwitchOnExit([&] {
            Status status = Status::OK();
            try {
                AutoGetCollection autoColl(
                    opCtx, collectionUUID.get_value_or(NamespaceStringOrUUID(nss)), MODE_X);
                if (autoColl) {
                    CollectionWriter collection(opCtx, autoColl);
                    WriteUnitOfWork wunit(opCtx);
                    Collection* coll = collection.getWritableCollection();
                    IndexCatalog* indexCatalog = coll->getIndexCatalog();
                    auto desc = indexCatalog->findIndexByName(opCtx, rebuildIndexName);
                    if (desc) {
                        uassertStatusOK(indexCatalog->dropIndex(opCtx, coll, desc));
                    }
                    wunit.commit();
                }
            } catch (...) {
                status = exceptionToStatus();
            }
            if (!status.isOK()) {
                LOGV2(
                    7000337,
                    "Failed to abort switch vector index",
                    "ns"_attr = nss.toString(),
                    "index"_attr = indexName,
                    "rebuildIndexName"_attr = rebuildIndexName,
                    "error"_attr = status
                );
            }
        });

        // finish rebuild, switch temporary rebuilding index and origin index
        {
            AutoGetCollection autoColl(
                opCtx, collectionUUID.get_value_or(NamespaceStringOrUUID(nss)), MODE_X);
            uassert(
                ErrorCodes::NamespaceNotFound,
                str::stream() << "Collection " << nss.toString() << " does not exist",
                autoColl
            );
            CollectionWriter collection(opCtx, autoColl);
            uassert(
                ErrorCodes::IndexNotFound,
                str::stream() << "Temporary rebuild index " << rebuildIndexName << " on " << nss.toString() << " has been dropped",
                nullptr != collection->getIndexCatalog()->findIndexByName(opCtx, rebuildIndexName)
            );
            uassert(
                ErrorCodes::IndexNotFound,
                str::stream() << "Index " << indexName << " on " << nss.toString() << " does not exist",
                nullptr != collection->getIndexCatalog()->findIndexByName(opCtx, indexName)
            );
            bool refreshed = false;
            ScopeGuard abortRefreshOnExit([&] {
                if (refreshed) {
                    WriteUnitOfWork wunit(opCtx);
                    IndexCatalog* indexCatalog = collection.getWritableCollection()->getIndexCatalog();
                    auto origDesc = indexCatalog->findIndexByName(opCtx, indexName);
                    auto rebuildDesc = indexCatalog->findIndexByName(opCtx, rebuildIndexName);
                    indexCatalog->refreshRebuildVectorIndexDescriptors(
                        opCtx, collection.getWritableCollection(), origDesc, rebuildDesc);
                    wunit.commit();
                }
            });
            {
                WriteUnitOfWork wunit(opCtx);
                IndexCatalog* indexCatalog = collection.getWritableCollection()->getIndexCatalog();
                auto origDesc = indexCatalog->findIndexByName(opCtx, indexName);
                auto rebuildDesc = indexCatalog->findIndexByName(opCtx, rebuildIndexName);
                collection.getWritableCollection()->switchRebuildVectorIndexes(opCtx, indexName, rebuildIndexName);
                if (MONGO_unlikely(rollbackAfterRebuildRename.shouldFail())) {
                    LOGV2_INFO(
                        7000333,
                        "Got rollbackAfterRebuildRename failpoint"
                    );
                    uassert(
                        ErrorCodes::InternalError,
                        "Got rollbackAfterRebuildRename failpoint",
                        false
                    );
                }
                indexCatalog->refreshRebuildVectorIndexDescriptors(
                    opCtx, collection.getWritableCollection(), origDesc, rebuildDesc);
                refreshed = true;
                if (MONGO_unlikely(rollbackAfterRebuildRefresh.shouldFail())) {
                    LOGV2_INFO(
                        7000334,
                        "Got rollbackAfterRebuildRefresh failpoint"
                    );
                    uassert(
                        ErrorCodes::InternalError,
                        "Got rollbackAfterRebuildRefresh failpoint",
                        false
                    );
                }
                wunit.commit();
            };
            {
                auto desc = autoColl->getIndexCatalog()->findIndexByName(opCtx, indexName);
                if (desc && desc->getEntry()) {
                    IndexCacheManager::get(opCtx)->unmarkRebuilding(desc->getEntry()->getIdent());
                }
            }
            abortRefreshOnExit.dismiss();
            if (MONGO_unlikely(crashAfterRebuildRename.shouldFail())) {
                LOGV2_INFO(
                    7000335,
                    "Got crashAfterRebuildRename failpoint"
                );
                invariant(false, "Got crashAfterRebuildRename failpoint");
            }
            {
                WriteUnitOfWork wunit(opCtx);
                Collection* coll = collection.getWritableCollection();
                IndexCatalog* indexCatalog = coll->getIndexCatalog();
                auto desc = indexCatalog->findIndexByName(opCtx, rebuildIndexName);
                if (desc) {
                    uassertStatusOK(indexCatalog->dropIndex(opCtx, coll, desc));
                }
                wunit.commit();
            }
        }

        abortSwitchOnExit.dismiss();
        unmarkRebuildOnExit.dismiss();

        return true;
    }
} rebuildVectorIndexCmd;

}  // namespace mongo
