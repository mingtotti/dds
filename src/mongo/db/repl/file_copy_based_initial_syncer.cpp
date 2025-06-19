/**
 *    Copyright (C) 2018-present SequoiaDB, Inc.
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

#define MONGO_LOGV2_DEFAULT_COMPONENT ::mongo::logv2::LogComponent::kReplicationInitialSync

#include "file_copy_based_initial_syncer.h"

#include "mongo/client/dbclient_cursor.h"
#include "mongo/db/catalog/catalog_control.h"
#include "mongo/db/cursor_server_params.h"
#include "mongo/db/dbdirectclient.h"
#include "mongo/db/index_builds_coordinator.h"
#include "mongo/db/pipeline/aggregation_request_helper.h"
#include "mongo/db/repl/file_copy_based_sync_source_resolver.h"
#include "mongo/db/repl/initial_syncer_common_stats.h"
#include "mongo/db/repl/initial_syncer_factory.h"
#include "mongo/db/repl/optime.h"
#include "mongo/db/repl/repl_server_parameters_gen.h"
#include "mongo/db/repl/tenant_migration_access_blocker_util.h"
#include "mongo/db/repl/transaction_oplog_application.h"
#include "mongo/db/rs_local_client.h"
#include "mongo/db/startup_recovery.h"
#include "mongo/logv2/log.h"
#include "mongo/util/destructor_guard.h"

#include <filesystem>
#include <optional>
#include <string_view>

namespace mongo {
namespace repl {
// Failpoint for initial sync
MONGO_FAIL_POINT_DEFINE(fCBISAllowGettingProgressAfterInitialSyncCompletes);

MONGO_FAIL_POINT_DEFINE(fCBISForceExtendBackupCursor);

MONGO_FAIL_POINT_DEFINE(fCBISHangAfterAttemptingGetLastApplied);

MONGO_FAIL_POINT_DEFINE(fCBISHangBeforeFinish);

MONGO_FAIL_POINT_DEFINE(fCBISHangAfterFileCloning);

MONGO_FAIL_POINT_DEFINE(fCBISHangBeforeExtendBackupCursor);

MONGO_FAIL_POINT_DEFINE(fCBISHangAfterExtendingBackupCursor);

MONGO_FAIL_POINT_DEFINE(fCBISHangAfterOpeningBackupCursor);

MONGO_FAIL_POINT_DEFINE(fCBISHangBeforeSwitchingStorage);

// No marker exists
MONGO_FAIL_POINT_DEFINE(fCBISHangBeforeDeletingOldStorageFiles);

// Only delete marker exists
MONGO_FAIL_POINT_DEFINE(fCBISHangAfterDeletingOldStorageFiles);

// Both markers exist
MONGO_FAIL_POINT_DEFINE(fCBISHangBeforeDeletingTheDeleteMarker);

// Only move marker exists
MONGO_FAIL_POINT_DEFINE(fCBISHangBeforeMovingTheNewFiles);

// Only move marker exists
MONGO_FAIL_POINT_DEFINE(fCBISHangAfterMovingTheNewFiles);

constexpr int kBackupCursorDenylistSeconds = 60;

namespace fs = std::filesystem;

ServiceContext::UniqueOperationContext makeOpCtx() {
    return cc().makeOperationContext();
}

ServiceContext::ConstructorActionRegisterer fileCopyBasedInitialSyncerRegisterer(
    "FileCopyBasedInitialSyncerRegisterer",
    {"InitialSyncerFactoryRegisterer"} /* dependency list */,
    [](ServiceContext* service) {
        InitialSyncerFactory::get(service)->registerInitialSyncer(
            "fileCopyBased",
            [](InitialSyncerInterface::Options opts,
               std::unique_ptr<DataReplicatorExternalState> dataReplicatorExternalState,
               ThreadPool* writerPool,
               StorageInterface* storage,
               ReplicationProcess* replicationProcess,
               const InitialSyncerInterface::OnCompletionFn& onCompletion) {
                return std::make_shared<FileCopyBasedInitialSyncer>(
                    opts,
                    std::move(dataReplicatorExternalState),
                    writerPool,
                    storage,
                    replicationProcess,
                    onCompletion);
            },
            []() {
                InitialSyncFileMover mover(storageGlobalParams.dbpath);
                mover.completeCrashRecovery();
            });
    });

FileCopyBasedInitialSyncer::FileCopyBasedInitialSyncer(
    InitialSyncerInterface::Options opts,
    std::unique_ptr<DataReplicatorExternalState> dataReplicatorExternalState,
    ThreadPool* writerPool,
    StorageInterface* storage,
    ReplicationProcess* replicationProcess,
    const OnCompletionFn& onCompletion)
    : InitialSyncerBase(opts,
                        std::move(dataReplicatorExternalState),
                        writerPool,
                        storage,
                        replicationProcess,
                        onCompletion),
      _mover(storageGlobalParams.dbpath),
      _cursorKeepAliveIntervalMS(getDefaultCursorTimeoutMillis() / 2) {}

FileCopyBasedInitialSyncer::~FileCopyBasedInitialSyncer() {
    DESTRUCTOR_GUARD({
        shutdown().transitional_ignore();
        join();
    });
}

Status FileCopyBasedInitialSyncer::startup(OperationContext* opCtx,
                                           std::uint32_t maxAttempts) noexcept {
    invariant(opCtx);
    invariant(maxAttempts >= 1U);

    stdx::lock_guard<Latch> lock(_mutex);
    switch (_state) {
        case State::kPreStart:
            _state = State::kRunning;
            break;
        case State::kRunning:
            return Status(ErrorCodes::IllegalOperation, "initial syncer already started");
        case State::kShuttingDown:
            return Status(ErrorCodes::ShutdownInProgress, "initial syncer shutting down");
        case State::kComplete:
            return Status(ErrorCodes::ShutdownInProgress, "initial syncer completed");
    }

    _setUp_inlock(opCtx, maxAttempts);

    // Start first initial sync attempt.
    std::uint32_t initialSyncAttempt = 0;
    _attemptExec = std::make_unique<executor::ScopedTaskExecutor>(
        _exec, Status(ErrorCodes::CallbackCanceled, "Initial Sync Attempt Canceled"));
    _clonerAttemptExec = std::make_unique<executor::ScopedTaskExecutor>(
        _clonerExec, Status(ErrorCodes::CallbackCanceled, "Initial Sync Attempt Canceled"));
    auto status = _scheduleWorkAndSaveHandle_inlock(
        [=](const executor::TaskExecutor::CallbackArgs& args) {
            _startInitialSyncAttemptCallback(args, initialSyncAttempt, maxAttempts);
        },
        &_startInitialSyncAttemptHandle,
        str::stream() << "_startInitialSyncAttemptCallback-" << initialSyncAttempt);

    if (!status.isOK()) {
        _state = State::kComplete;
        return status;
    }

    return Status::OK();
}

void FileCopyBasedInitialSyncer::_cancelRemainingWork_inlock() {
    _cancelHandle_inlock(_startInitialSyncAttemptHandle);
    _cancelHandle_inlock(_chooseSyncSourceHandle);
    _cancelHandle_inlock(_keepCursorOpenHandle);
    _cancelHandle_inlock(_movingPhaseHandle);
    if (_sharedData) {
        stdx::lock_guard<InitialSyncSharedData> lock(*_sharedData);
        _sharedData->setStatusIfOK(
            lock, Status{ErrorCodes::CallbackCanceled, "Initial sync attempt canceled"});
    }
    if (_client) {
        _client->shutdownAndDisallowReconnect();
    }
    (*_attemptExec)->shutdown();
    (*_clonerAttemptExec)->shutdown();
    _attemptCanceled = true;
}

void FileCopyBasedInitialSyncer::_setUp_inlock(OperationContext* opCtx,
                                               std::uint32_t initialSyncMaxAttempts) {
    _replicationProcess->getConsistencyMarkers()->clearInitialSyncId(opCtx);
    _stats.initialSyncStart = _exec->now();
    _stats.maxFailedInitialSyncAttempts = initialSyncMaxAttempts;
    _stats.failedInitialSyncAttempts = 0;
    _stats.exec = std::weak_ptr<executor::TaskExecutor>(_exec);

    _allowedOutageDuration = Seconds(initialSyncTransientErrorRetryPeriodSeconds.load());
}

void FileCopyBasedInitialSyncer::_tearDown_inlock(
    OperationContext* opCtx, const StatusWith<OpTimeAndWallTime>& lastApplied) {
    _stats.initialSyncEnd = _exec->now();

    if (!lastApplied.isOK()) {
        return;
    }
    const auto lastAppliedOpTime = lastApplied.getValue().opTime;
    auto initialDataTimestamp = lastAppliedOpTime.getTimestamp();

    // A node coming out of initial sync must guarantee at least one oplog document is visible
    // such that others can sync from this node. Oplog visibility is only advanced when applying
    // oplog entries during initial sync. Correct the visibility to match the initial sync time
    // before transitioning to steady state replication.
    const bool orderedCommit = true;
    _storage->oplogDiskLocRegister(opCtx, initialDataTimestamp, orderedCommit);

    tenant_migration_access_blocker::recoverTenantMigrationAccessBlockers(opCtx);
    reconstructPreparedTransactions(opCtx, repl::OplogApplication::Mode::kInitialSync);

    _storage->setInitialDataTimestamp(opCtx->getServiceContext(), initialDataTimestamp);

    auto currentLastAppliedOpTime = _opts.getMyLastOptime();
    if (currentLastAppliedOpTime.isNull()) {
        _opts.setMyLastOptime(lastApplied.getValue());
    } else {
        invariant(currentLastAppliedOpTime == lastAppliedOpTime);
    }

    // We need to set journal listener on new storage engine instance.
    getGlobalServiceContext()->getStorageEngine()->setJournalListener(
        _dataReplicatorExternalState->getReplicationJournalListener());

    LOGV2(7000000,
          "File copy based initial sync done; took "
          "{duration}.",
          "File copy based Initial sync done",
          "duration"_attr =
              duration_cast<Seconds>(_stats.initialSyncEnd - _stats.initialSyncStart));
    initial_sync_common_stats::initialSyncCompletes.increment();
}

BSONObj FileCopyBasedInitialSyncer::_getInitialSyncProgress_inlock() const {
    try {
        BSONObjBuilder bob;
        _appendInitialSyncProgressMinimal_inlock(&bob);
        if (_initialSyncState) {
            _initialSyncState->appendStats(bob);
        }
        return bob.obj();
    } catch (const DBException& e) {
        LOGV2(7000001,
              "Error creating initial sync progress object: {error}",
              "Error creating initial sync progress object",
              "error"_attr = e.toString());
    }
    BSONObjBuilder bob;
    _appendInitialSyncProgressMinimal_inlock(&bob);
    return bob.obj();
}

void FileCopyBasedInitialSyncer::_appendInitialSyncProgressMinimal_inlock(
    BSONObjBuilder* bob) const {
    bob->append("method", getInitialSyncMethod());
    _stats.append(bob);
    if (!_initialSyncState) {
        return;
    }

    long long approxTotalDataSize = _initialSyncState->initialBackupDataSize;
    long long approxTotalBytesCopied = 0;
    if (_initialSyncState) {
        _initialSyncState->getApproxSizes(approxTotalBytesCopied);
    }
    bob->appendNumber("approxTotalDataSize", approxTotalDataSize);
    bob->appendNumber("approxTotalBytesCopied", approxTotalBytesCopied);
    if (approxTotalBytesCopied > 0) {
        const auto statsObj = bob->asTempObj();
        auto totalInitialSyncElapsedMillis =
            statsObj.getField("totalInitialSyncElapsedMillis").safeNumberLong();
        const auto downloadRate =
            (double)totalInitialSyncElapsedMillis / (double)approxTotalBytesCopied;
        const auto remainingInitialSyncEstimatedMillis =
            approxTotalDataSize > approxTotalBytesCopied ?
            downloadRate * (double)(approxTotalDataSize - approxTotalBytesCopied) : 0;
        bob->appendNumber("remainingInitialSyncEstimatedMillis",
                          (long long)remainingInitialSyncEstimatedMillis);
    }
    // Only include the beginFetchingTimestamp if it's different from the beginApplyingTimestamp.
    bob->appendNumber("initialBackupDataSize", _initialSyncState->initialBackupDataSize);
    bob->append("previousOplogEnd", _initialSyncState->previousOplogEnd.getTimestamp());
    bob->append("currentOplogEnd", _initialSyncState->currentOplogEnd.getTimestamp());

    if (_sharedData) {
        stdx::lock_guard<InitialSyncSharedData> sdLock(*_sharedData);
        auto unreachableSince = _sharedData->getSyncSourceUnreachableSince(sdLock);
        if (unreachableSince != Date_t()) {
            bob->append("syncSourceUnreachableSince", unreachableSince);
            bob->append("currentOutageDurationMillis",
                        durationCount<Milliseconds>(_sharedData->getCurrentOutageDuration(sdLock)));
        }
        bob->append("totalTimeUnreachableMillis",
                    durationCount<Milliseconds>(_sharedData->getTotalTimeUnreachable(sdLock)));
    }
}

StatusWith<HostAndPort> FileCopyBasedInitialSyncer::_selectAndValidateSyncSource() {
    FileCopyBasedSyncSourceResolver::Response response;
    FileCopyBasedSyncSourceResolver resolver(
        _exec.get(),
        _opts.syncSourceSelector,
        [&response](const FileCopyBasedSyncSourceResolver::Response& r) { response = r; });
    auto status = resolver.startup();
    if (!status.isOK()) {
        return status;
    }
    resolver.join();
    if (!response.isOK()) {
        return response.syncSourceStatus.getStatus();
    }
    return response.getSyncSource();
}

StatusWith<OpTime> FileCopyBasedInitialSyncer::_getSyncSourceLastAppliedOpTime() {
    auto memberData = ReplicationCoordinator::get(getGlobalServiceContext())->getMemberData();
    auto syncSourceIter = std::find_if(
        memberData.begin(), memberData.end(), [source = _syncSource](const MemberData& member) {
            return member.getHostAndPort() == source;
        });
    if (syncSourceIter == memberData.end()) {
        Status status(ErrorCodes::NotPrimaryOrSecondary,
                      str::stream() << "Sync source " << _syncSource
                                    << " has been removed from the replication configuration.");
        stdx::lock_guard<InitialSyncSharedData> lk(*_sharedData);
        // Setting the status in the shared data will cancel the initial sync.
        _sharedData->setStatusIfOK(lk, status);
        return status;
    }

    if (MONGO_unlikely(fCBISHangAfterAttemptingGetLastApplied.shouldFail())) {
        LOGV2(7000002,
              "initial sync - fCBISHangAfterAttemptingGetLastApplied fail point "
              "enabled. Blocking until fail point is disabled.");
        while (MONGO_unlikely(fCBISHangAfterAttemptingGetLastApplied.shouldFail()) &&
               !_isShuttingDown()) {
            mongo::sleepsecs(1);
        }
    }
    return syncSourceIter->getLastAppliedOpTime();
}

void switchStorage_inGlobalXLock(OperationContext* opCtx,
                                 std::string newPath,
                                 StorageInterface* storage,
                                 bool needCreateOplog) noexcept {
    try {
        if (MONGO_unlikely(fCBISHangBeforeSwitchingStorage.shouldFail())) {
            LOGV2(7000005,
                  "initial sync - fCBISHangBeforeSwitchingStorage fail point "
                  "enabled. Blocking until fail point is disabled.",
                  "dbpath"_attr = newPath);
            fCBISHangBeforeSwitchingStorage.pauseWhileSet();
        }
        LOGV2_DEBUG(7000006,
                    2,
                    "Starting to switch storage engine. Closing the catalog.",
                    "dbpath"_attr = newPath);

        [[maybe_unused]] auto stoppedIndexBuilds =
            IndexBuildsCoordinator::get(opCtx)->stopIndexBuildsForRollback(opCtx);
        catalog::closeCatalog(opCtx);
        auto lastShutdownState =
            reinitializeStorageEngine(opCtx, StorageEngineInitFlags(), [&newPath]() {
                storageGlobalParams.dbpath = newPath;
            });
        runStartupRecoveryInMode(
            opCtx, lastShutdownState, startup_recovery::StartupRecoveryMode::kReplicaSetMember);
        if (needCreateOplog) {
            invariant(storage);
            storage->createOplog(opCtx, NamespaceString::kRsOplogNamespace).ignore();
        }
        catalog::openCatalogAfterStorageChange(opCtx);
        getGlobalServiceContext()->getStorageEngine()->notifyStartupComplete();
    } catch (...) {
        Status err = mongo::exceptionToStatus();
        LOGV2_FATAL(7000043,
                    "Occur exception while switching storage",
                    "error"_attr = err,
                    "dbpath"_attr = newPath);
    }
}

Status FileCopyBasedInitialSyncer::_startSyncingFiles(
    std::shared_ptr<OnCompletionGuard> onCompletionGuard) {
    {
        stdx::unique_lock<Latch> lock(_mutex);
        auto initialSyncDir = _mover.getOriginDBPath() / kSyncTargetTempDBPath.toString();
        if (fs::exists(initialSyncDir)) {
            try {
                fs::remove_all(initialSyncDir);
            } catch (const fs::filesystem_error& e) {
                LOGV2(7000003,
                      "Error removing initial sync folder, error: {error}",
                      "Error removing initial sync folder",
                      "error"_attr = e.what());
            }
        }

        _sharedData = std::make_unique<InitialSyncSharedData>(
            0, _allowedOutageDuration, getGlobalServiceContext()->getFastClockSource());
        _initialSyncState = std::make_unique<FileCopyBasedInitialSyncState>();

        _client = _createClientFn();
        auto connStatus = _client->connect(_syncSource, "FileCopyBasedInitialSyncer", boost::none);
        if (!connStatus.isOK()) {
            return connStatus;
        }
        connStatus = replAuthenticate(_client.get())
                .withContext(str::stream() << "Failed to authenticate to " << _syncSource);
        if (!connStatus.isOK()) {
            return connStatus;
        }

        // estimate backup cursor timeout
        try {
            BSONObj info;
            _client->runCommand(
                "admin",
                BSON("getParameter" << 1 << "cursorTimeoutMillis" << 1),
                info
            );
            if (info.hasField("cursorTimeoutMillis")) {
                long long timeoutValue = info.getField("cursorTimeoutMillis").Long();
                if (timeoutValue > 1) {
                    timeoutValue /= 2;
                }
                Milliseconds intervalMS(timeoutValue);
                if (intervalMS < _cursorKeepAliveIntervalMS) {
                    _cursorKeepAliveIntervalMS = intervalMS;
                }
            }
            LOGV2_DEBUG(7000700,
                        1,
                        "Estimated backup cursor keep alive timeout",
                        "source"_attr = _syncSource,
                        "cursorKeepAliveIntervalMS"_attr = _cursorKeepAliveIntervalMS);
        } catch (DBException& e) {
            _opts.syncSourceSelector->denylistSyncSource(
                _syncSource,
                (*_attemptExec)->now() + Seconds(kBackupCursorDenylistSeconds)
            );
            return e.toStatus();
        }
    }

    auto swCursorOpTime = _cloneFromSyncSourceCursor(onCompletionGuard);
    if (!swCursorOpTime.isOK()) {
        return swCursorOpTime.getStatus();
    }

    auto swSourceOpTime = _getSyncSourceLastAppliedOpTime();
    if (!swSourceOpTime.isOK()) {
        return swSourceOpTime.getStatus();
    }
    OpTime sourceLastAppliedOpTime = swSourceOpTime.getValue();
    OpTime localLastOpTime = swCursorOpTime.getValue();
    for (int cycle = 1; (fileBasedInitialSyncMaxLagSec <
                             sourceLastAppliedOpTime.getSecs() - localLastOpTime.getSecs() &&
                         cycle < fileBasedInitialSyncMaxCyclesWithoutProgress) ||
         (MONGO_unlikely(fCBISForceExtendBackupCursor.shouldFail()) && cycle == 1);
         ++cycle) {
        auto swExtendOpTime =
            _cloneFromSyncSourceCursorExtend(sourceLastAppliedOpTime, onCompletionGuard);
        if (!swExtendOpTime.isOK()) {
            return swExtendOpTime.getStatus();
        }
        localLastOpTime = swExtendOpTime.getValue();

        swSourceOpTime = _getSyncSourceLastAppliedOpTime();
        if (!swSourceOpTime.isOK()) {
            return swSourceOpTime.getStatus();
        }
        sourceLastAppliedOpTime = swSourceOpTime.getValue();
    }

    stdx::unique_lock<Latch> lock(_mutex);
    _cancelHandle_inlock(_keepCursorOpenHandle);

    if (MONGO_unlikely(fCBISHangAfterFileCloning.shouldFail())) {
        lock.unlock();
        LOGV2(7000004,
              "initial sync - fCBISHangAfterFileCloning fail point "
              "enabled. Blocking until fail point is disabled.");
        while (MONGO_unlikely(fCBISHangAfterFileCloning.shouldFail()) && !_isShuttingDown()) {
            mongo::sleepsecs(1);
        }
        lock.lock();
    }

    if (fileBasedInitialSyncMaxLagSec <
        sourceLastAppliedOpTime.getSecs() - localLastOpTime.getSecs()) {
        return Status(ErrorCodes::InvalidSyncSource,
                      str::stream()
                          << "the syncing node has not caught up the sync source " << _syncSource);
    }
    return Status::OK();
}

Status FileCopyBasedInitialSyncer::_prepareStorageDirectoriesForMovingPhase(
    std::unique_lock<Latch>& lock, std::shared_ptr<OnCompletionGuard> onCompletionGuard) {
    auto status = _getListOfOldFilesToBeDeleted(lock);
    if (!status.isOK()) {
        return status;
    }

    {
        auto opCtx = makeOpCtx();
        Lock::GlobalLock lk(opCtx.get(), LockMode::MODE_X);
        LOGV2_DEBUG(7000009,
                    2,
                    "Obtaining the global lock for file copy based initial sync before switching "
                    "storage engines.");

        auto result = _dataReplicatorExternalState->loadLocalConfigDocument(opCtx.get());
        if (!result.isOK()) {
            return result.getStatus();
        }
        BSONObj replSetConfig = result.getValue();

        lock.unlock();
        switchStorage_inGlobalXLock(opCtx.get(),
                                    _mover.getOriginDBPath() / kSyncTargetTempDBPath.toString(),
                                    _storage,
                                    false);
        lock.lock();

        status = _cleanUpLocalCollectionsAfterSync(opCtx.get(), replSetConfig);
    }
    _replicationStartupRecovery();

    return Status::OK();
}

void FileCopyBasedInitialSyncer::_replicationStartupRecovery() {
    _replicationProcess->getReplicationRecovery()->recoverFromOplogAsStandalone(makeOpCtx().get(),
                                                                                true);
    _storage->setStableTimestamp(getGlobalServiceContext(),
                                 _initialSyncState->currentOplogEnd.getTimestamp());
}

StatusWith<OpTime> FileCopyBasedInitialSyncer::_cloneFromSyncSourceCursor(
    std::shared_ptr<OnCompletionGuard> onCompletionGuard) {
    auto stage = BSON("$backupCursor" << BSONObj());
    AggregateCommandRequest aggRequest(
        NamespaceString::makeCollectionlessAggregateNSS(NamespaceString::kAdminDb), {stage});
    aggRequest.setReadConcern(ReadConcernArgs::kImplicitDefault);
    aggRequest.setWriteConcern(WriteConcernOptions());
    auto swCursor = DBClientCursor::fromAggregationRequest(
        _client.get(), std::move(aggRequest), true /* secondaryOk */, false);
    if (!swCursor.isOK()) {
        LOGV2_INFO(7000010,
                   "failed to open $backupCursor on sync source",
                   "error"_attr = swCursor.getStatus().reason(),
                   "source"_attr = _syncSource);
        stdx::lock_guard<Latch> lock(_mutex);
        _opts.syncSourceSelector->denylistSyncSource(
            _syncSource, (*_attemptExec)->now() + Seconds(kBackupCursorDenylistSeconds));
        return swCursor.getStatus();
    }

    std::unique_ptr<DBClientCursor> cursor = std::move(swCursor.getValue());

    if (MONGO_unlikely(fCBISHangAfterOpeningBackupCursor.shouldFail())) {
        LOGV2(7000012,
              "initial sync - fCBISHangAfterOpeningBackupCursor fail point "
              "enabled. Blocking until fail point is disabled.");
        while (MONGO_unlikely(fCBISHangAfterOpeningBackupCursor.shouldFail()) &&
               !_isShuttingDown()) {
            mongo::sleepsecs(1);
        }
    }

    stdx::unique_lock<Latch> lock(_mutex);
    BSONObj metaData;
    try {
        if (cursor->more()) {
            metaData = cursor->nextSafe().getObjectField("metadata").getOwned();
            auto backupId = UUID::parse(metaData.getField("backupId"));
            if (!backupId.isOK()) {
                return backupId.getStatus();
            }
            _backupId = backupId.getValue();

            LOGV2_DEBUG(7000011,
                        2,
                        "Opened backup cursor on sync source.",
                        "SyncSrc"_attr = _syncSource,
                        "metadata"_attr = metaData,
                        "backupCursorId"_attr = cursor->getCursorId(),
                        "backupCursorCollection"_attr = cursor->getNamespaceString().coll());

            std::string remoteDBPath = metaData.getField("dbpath").String();
            _initialSyncState->remoteDBPath = remoteDBPath;
            _initialSyncState->previousOplogEnd =
                OpTime::parse(metaData.getObjectField("oplogEnd"));

            while (cursor->more()) {
                BSONObj fileInfo = cursor->nextSafe();
                BackupFileCloner::FileMetadata metadata;
                metadata.remoteFilename = fileInfo.getField("filename").String();
                metadata.fileSize = fileInfo.getField("fileSize").Long();
                _initialSyncState->initialBackupDataSize += metadata.fileSize;
                _initialSyncState->waitingList.push(std::move(metadata));
            }
        }
    } catch (const DBException& e) {
        LOGV2_DEBUG(7000014,
                    1,
                    "$backupCursor received an exception while handling data",
                    "error"_attr = e.toStatus(),
                    "source"_attr = _syncSource,
                    "backupId"_attr = *_backupId);
        _client->shutdown();
        throw;
    }

    auto when = (*_attemptExec)->now() + _cursorKeepAliveIntervalMS;
    auto status = _scheduleWorkAtAndSaveHandle_inlock(
        when,
        [=, cursor = std::move(cursor)](const executor::TaskExecutor::CallbackArgs& args) mutable {
            _keepCursorOpenCallback(args, std::move(cursor), onCompletionGuard);
        },
        &_keepCursorOpenHandle,
        "_keepCursorOpenCallback");
    if (!status.isOK()) {
        return status;
    }

    status = _cloneFiles(lock, onCompletionGuard);
    if (!status.isOK()) {
        return status;
    }

    _initialSyncState->currentOplogEnd = OpTime::parse(metaData.getObjectField("oplogEnd"));
    return _initialSyncState->currentOplogEnd;
}

StatusWith<OpTime> FileCopyBasedInitialSyncer::_cloneFromSyncSourceCursorExtend(
    OpTime targetOpTime, std::shared_ptr<OnCompletionGuard> onCompletionGuard) {

    LOGV2_DEBUG(7000015,
                2,
                "Trying to extend the backup cursor on sync source.",
                "SyncSrc"_attr = _syncSource,
                "backupId"_attr = *_backupId,
                "extendTo"_attr = targetOpTime);

    if (MONGO_unlikely(fCBISHangBeforeExtendBackupCursor.shouldFail())) {
        LOGV2(7000016,
              "initial sync - fCBISHangBeforeExtendBackupCursor fail point "
              "enabled. Blocking until fail point is disabled.");
        while (MONGO_unlikely(fCBISHangBeforeExtendBackupCursor.shouldFail()) &&
               !_isShuttingDown()) {
            mongo::sleepsecs(1);
        }
    }

    auto stage = BSON("$backupCursorExtend" << BSON("backupId" << *_backupId << "timestamp"
                                                               << targetOpTime.getTimestamp()));
    AggregateCommandRequest aggRequest(
        NamespaceString::makeCollectionlessAggregateNSS(NamespaceString::kAdminDb), {stage});
    aggRequest.setReadConcern(ReadConcernArgs::kImplicitDefault);
    aggRequest.setWriteConcern(WriteConcernOptions());
    auto swCursor = DBClientCursor::fromAggregationRequest(
        _client.get(), std::move(aggRequest), true /* secondaryOk */, false);
    if (!swCursor.isOK()) {
        LOGV2_INFO(7000017,
                   "failed to open $backupCursorExtend on sync source",
                   "error"_attr = swCursor.getStatus().reason(),
                   "source"_attr = _syncSource);
        stdx::lock_guard<Latch> lock(_mutex);
        _opts.syncSourceSelector->denylistSyncSource(
            _syncSource, (*_attemptExec)->now() + Seconds(kBackupCursorDenylistSeconds));
        return swCursor.getStatus();
    }
    std::unique_ptr<DBClientCursor> cursor = std::move(swCursor.getValue());

    stdx::unique_lock<Latch> lock(_mutex);
    try {
        while (cursor->more()) {
            BSONObj fileInfo = cursor->nextSafe();
            BackupFileCloner::FileMetadata metadata;
            metadata.remoteFilename = fileInfo.getField("filename").String();
            // $backupCursorExtend would not return the filesize, the size of a journal file is
            // 100MB. However, in some cases it is not correct. We would not handle it.
            metadata.fileSize = 104857600;
            _initialSyncState->initialBackupDataSize += metadata.fileSize;
            _initialSyncState->waitingList.push(std::move(metadata));
        }

    } catch (const DBException& e) {
        LOGV2_DEBUG(7000019,
                    1,
                    "$backupCursorExtend received an exception while handling data",
                    "error"_attr = e.toStatus(),
                    "source"_attr = _syncSource,
                    "backupId"_attr = *_backupId);
        _client->shutdown();
        throw;
    }

    auto status = _cloneFiles(lock, onCompletionGuard);
    if (!status.isOK()) {
        return status;
    }

    if (MONGO_unlikely(fCBISHangAfterExtendingBackupCursor.shouldFail())) {
        lock.unlock();
        LOGV2(7000020,
              "initial sync - fCBISHangAfterExtendingBackupCursor fail point "
              "enabled. Blocking until fail point is disabled.");
        while (MONGO_unlikely(fCBISHangAfterExtendingBackupCursor.shouldFail()) &&
               !_isShuttingDown()) {
            mongo::sleepsecs(1);
        }
        lock.lock();
    }

    _initialSyncState->previousOplogEnd = _initialSyncState->currentOplogEnd;
    _initialSyncState->currentOplogEnd = targetOpTime;
    return targetOpTime;
}

Status FileCopyBasedInitialSyncer::_cloneFiles(
    stdx::unique_lock<Latch>& lock,
    std::shared_ptr<OnCompletionGuard>& onCompletionGuard
) {
    invariant(lock.owns_lock());
    auto syncSourceConn = _createClientFn();
    auto connStatus = syncSourceConn->connect(_syncSource, "BackupFileCloner", boost::none);
    if (!connStatus.isOK()) {
        return connStatus;
    }
    connStatus = replAuthenticate(syncSourceConn.get())
        .withContext(str::stream() << "Failed to authenticate to " << _syncSource);
    if (!connStatus.isOK()) {
        return connStatus;
    }

    while (!_initialSyncState->waitingList.empty()) {
        auto& fileMetadata = _initialSyncState->waitingList.front();
        _initialSyncState->currentCloner =
            std::make_unique<BackupFileCloner>(
                *_backupId,
                fileMetadata.remoteFilename,
                fileMetadata.fileSize,
                fs::relative(
                    fileMetadata.remoteFilename,
                    _initialSyncState->remoteDBPath
                ),
                _sharedData.get(),
                _syncSource,
                syncSourceConn.get(),
                _storage,
                _writerPool
        );
        lock.unlock();
        LOGV2_DEBUG(7000013,
                    1,
                    "Attempting to clone file in FileCopyBasedInitialSyncer",
                    "fileName"_attr = _initialSyncState->currentCloner->getRemoteFileName(),
                    "fileSize"_attr = _initialSyncState->currentCloner->getRemoteFileSize());
        auto status = _initialSyncState->currentCloner->run();
        lock.lock();
        if (!status.isOK()) {
            if (status.code() == ErrorCodes::CursorKilled) {
                Milliseconds currentIntervalMS = _cursorKeepAliveIntervalMS;
                if (_cursorKeepAliveIntervalMS.count() > 1) {
                    _cursorKeepAliveIntervalMS /= 2;
                }
                LOGV2_WARNING(7000700,
                              "Failed to clone file due to cursor timeout",
                              "fileName"_attr = _initialSyncState->currentCloner->getRemoteFileName(),
                              "currentKeepAliveIntervalMS"_attr = currentIntervalMS,
                              "nextKeepAliveIntervalMS"_attr = _cursorKeepAliveIntervalMS,
                              "error"_attr = status);

            } else {
                LOGV2_WARNING(7000018,
                              "Failed to clone file",
                              "fileName"_attr = _initialSyncState->currentCloner->getRemoteFileName(),
                              "error"_attr = status);
            }
            return status;
        } else {
            LOGV2_DEBUG(7000049,
                        1,
                        "Cloned file",
                        "fileName"_attr = _initialSyncState->currentCloner->getRemoteFileName());
        }
        _initialSyncState->finishedStats.push_back(_initialSyncState->currentCloner->getStats());
        _initialSyncState->currentCloner.reset();
        _initialSyncState->waitingList.pop();
    }

    return Status::OK();
}

Status FileCopyBasedInitialSyncer::_cleanUpLocalCollectionsAfterSync(OperationContext* opCtx,
                                                                     const BSONObj& replSetConfig) {
    auto serviceCtx = opCtx->getServiceContext();
    _storage->setInitialDataTimestamp(serviceCtx, Timestamp::kAllowUnstableCheckpointsSentinel);
    _storage->setStableTimestamp(serviceCtx, Timestamp::min());
    _replicationProcess->getConsistencyMarkers()->setOplogTruncateAfterPoint(
        opCtx, _initialSyncState->currentOplogEnd.getTimestamp());
    _replicationProcess->getConsistencyMarkers()->clearInitialSyncId(opCtx);
    _replicationProcess->getConsistencyMarkers()->setInitialSyncIdIfNotSet(opCtx);
    opCtx->setShouldParticipateInFlowControl(false);
    auto status = _dataReplicatorExternalState->storeLocalLastVoteDocument(
        opCtx, LastVote{OpTime::kInitialTerm, -1});
    if (!status.isOK()) {
        return status;
    }
    status = _dataReplicatorExternalState->storeLocalConfigDocument(opCtx, replSetConfig);
    return status;
}

Status FileCopyBasedInitialSyncer::_getListOfOldFilesToBeDeleted(WithLock) {
    auto stage = BSON("$backupCursor" << BSONObj());
    AggregateCommandRequest aggRequest(
        NamespaceString::makeCollectionlessAggregateNSS(NamespaceString::kAdminDb), {stage});
    aggRequest.setReadConcern(ReadConcernArgs::kImplicitDefault);
    aggRequest.setWriteConcern(WriteConcernOptions());

    auto opCtx = makeOpCtx();
    DBDirectClient localClient(opCtx.get());
    std::unique_ptr<DBClientCursor> cursor = uassertStatusOK(DBClientCursor::fromAggregationRequest(
        &localClient, std::move(aggRequest), true /* secondaryOk */, true));
    try {
        std::vector<std::string> filesToDelete;
        if (cursor->more()) {
            cursor->nextSafe();
            while (cursor->more()) {
                auto fileInfo = cursor->nextSafe();
                filesToDelete.push_back(fileInfo.getField("filename").String());
            }
        }
        _mover.addFilesToDelete(std::move(filesToDelete));
    } catch (const DBException& e) {
        LOGV2_INFO(7000021, "occurred exception during generating the list of old storage files.");
        return e.toStatus("$backupCursor received an exception while handling data");
    }
    return Status::OK();
}

Status FileCopyBasedInitialSyncer::shutdown() {
    stdx::lock_guard<Latch> lock(_mutex);
    switch (_state) {
        case State::kPreStart:
            // Transition directly from PreStart to Complete if not started yet.
            _state = State::kComplete;
            return Status::OK();
        case State::kRunning:
            _state = State::kShuttingDown;
            break;
        case State::kShuttingDown:
        case State::kComplete:
            // Nothing to do if we are already in ShuttingDown or Complete state.
            return Status::OK();
    }

    _cancelRemainingWork_inlock();

    return Status::OK();
}

void FileCopyBasedInitialSyncer::join() {
    stdx::unique_lock<Latch> lk(_mutex);
    _stateCondition.wait(lk, [this]() { return !_isActive_inlock(); });
}

BSONObj FileCopyBasedInitialSyncer::getInitialSyncProgress() const {
    stdx::unique_lock<Latch> lk(_mutex);
    if (!_initialSyncState && initial_sync_common_stats::initialSyncCompletes.get() > 0) {
        if (MONGO_unlikely(fCBISAllowGettingProgressAfterInitialSyncCompletes.shouldFail())) {
            return _completedProgress;
        }
        return BSONObj();
    }
    return _getInitialSyncProgress_inlock();
}

void FileCopyBasedInitialSyncer::cancelCurrentAttempt() {
    stdx::lock_guard lk(_mutex);
    if (_isActive_inlock()) {
        LOGV2_DEBUG(7000038,
                    1,
                    "Cancelling the current initial sync attempt.",
                    "currentAttempt"_attr = _stats.failedInitialSyncAttempts + 1);
        _cancelRemainingWork_inlock();
    } else {
        LOGV2_DEBUG(7000039,
                    1,
                    "There is no initial sync attempt to cancel because the initial syncer is not "
                    "currently active.");
    }
}

std::string FileCopyBasedInitialSyncer::getInitialSyncMethod() const {
    return "fileCopyBased";
}

bool FileCopyBasedInitialSyncer::allowLocalDbAccess() const {
    return false;
}

void FileCopyBasedInitialSyncer::_startInitialSyncAttemptCallback(
    const executor::TaskExecutor::CallbackArgs& callbackArgs,
    std::uint32_t initialSyncAttempt,
    std::uint32_t initialSyncMaxAttempts) noexcept {
    auto status = [&] {
        stdx::lock_guard<Latch> lock(_mutex);
        return _checkForShutdownAndConvertStatus_inlock(
            callbackArgs,
            str::stream() << "error while starting initial sync attempt "
                          << (initialSyncAttempt + 1) << " of " << initialSyncMaxAttempts);
    }();

    if (!status.isOK()) {
        _finishInitialSyncAttempt(status);
        return;
    }

    LOGV2(7000022,
          "Starting initial sync (attempt {initialSyncAttempt} of {initialSyncMaxAttempts})",
          "Starting initial sync attempt",
          "initialSyncAttempt"_attr = (initialSyncAttempt + 1),
          "initialSyncMaxAttempts"_attr = initialSyncMaxAttempts);

    // This completion guard invokes _finishInitialSyncAttempt on destruction.
    auto cancelRemainingWorkInLock = [this]() { _cancelRemainingWork_inlock(); };
    auto finishInitialSyncAttemptFn = [this](const StatusWith<OpTimeAndWallTime>& lastApplied) {
        _finishInitialSyncAttempt(lastApplied);
    };
    auto onCompletionGuard =
        std::make_shared<OnCompletionGuard>(cancelRemainingWorkInLock, finishInitialSyncAttemptFn);

    // Lock guard must be declared after completion guard because completion guard destructor
    // has to run outside lock.
    stdx::lock_guard<Latch> lock(_mutex);

    LOGV2_DEBUG(7000023,
                2,
                "Resetting sync source so a new one can be chosen for this initial sync attempt");
    _syncSource = HostAndPort();

    LOGV2_DEBUG(7000024,
                2,
                "Resetting feature compatibility version to last-lts. If the sync source is in "
                "latest feature compatibility version, we will find out when we clone the "
                "server configuration collection (admin.system.version)");
    serverGlobalParams.mutableFeatureCompatibility.reset();

    // Before selecting a sync source, we will create an oplog if none exists.
    auto opCtx = makeOpCtx();
    auto swOplogCount =
        _storage->getCollectionCount(opCtx.get(), NamespaceString::kRsOplogNamespace);
    if (!swOplogCount.isOK() && swOplogCount.getStatus().code() != ErrorCodes::NamespaceNotFound) {
        onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, swOplogCount.getStatus());
        return;
    } else if (swOplogCount.getStatus().code() == ErrorCodes::NamespaceNotFound) {
        auto status = _storage->createOplog(opCtx.get(), NamespaceString::kRsOplogNamespace);
        if (!status.isOK()) {
            onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
            return;
        }
    }
    // Get sync source.
    std::uint32_t chooseSyncSourceAttempt = 0;
    std::uint32_t chooseSyncSourceMaxAttempts =
        static_cast<std::uint32_t>(numInitialSyncConnectAttempts.load());

    // _scheduleWorkAndSaveHandle_inlock() is shutdown-aware.
    status = _scheduleWorkAndSaveHandle_inlock(
        [=](const executor::TaskExecutor::CallbackArgs& args) {
            _chooseSyncSourceCallback(
                args, chooseSyncSourceAttempt, chooseSyncSourceMaxAttempts, onCompletionGuard);
        },
        &_chooseSyncSourceHandle,
        str::stream() << "_chooseSyncSourceCallback-" << chooseSyncSourceAttempt);
    if (!status.isOK()) {
        onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
        return;
    }
}

void FileCopyBasedInitialSyncer::_chooseSyncSourceCallback(
    const executor::TaskExecutor::CallbackArgs& callbackArgs,
    std::uint32_t chooseSyncSourceAttempt,
    std::uint32_t chooseSyncSourceMaxAttempts,
    std::shared_ptr<OnCompletionGuard> onCompletionGuard) noexcept try {
    stdx::unique_lock<Latch> lock(_mutex);
    // Cancellation should be treated the same as other errors. In this case, the most likely cause
    // of a failed _chooseSyncSourceCallback() task is a cancellation triggered by
    // InitialSyncer::shutdown() or the task executor shutting down.
    auto status =
        _checkForShutdownAndConvertStatus_inlock(callbackArgs, "error while choosing sync source");
    if (!status.isOK()) {
        onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
        return;
    }

    lock.unlock();
    auto syncSource = _selectAndValidateSyncSource();
    lock.lock();
    if (!syncSource.isOK()) {
        if (chooseSyncSourceAttempt + 1 >= chooseSyncSourceMaxAttempts) {
            onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, syncSource.getStatus());
            return;
        }

        auto when = (*_attemptExec)->now() + _opts.syncSourceRetryWait;
        LOGV2_DEBUG(7000025,
                    1,
                    "Error getting sync source: '{error}', trying again in "
                    "{syncSourceRetryWait} at {retryTime}. Attempt {chooseSyncSourceAttempt} of "
                    "{numInitialSyncConnectAttempts}",
                    "Error getting sync source. Waiting to retry",
                    "error"_attr = syncSource.getStatus(),
                    "syncSourceRetryWait"_attr = _opts.syncSourceRetryWait,
                    "retryTime"_attr = when.toString(),
                    "chooseSyncSourceAttempt"_attr = (chooseSyncSourceAttempt + 1),
                    "numInitialSyncConnectAttempts"_attr = numInitialSyncConnectAttempts.load());
        auto status = _scheduleWorkAtAndSaveHandle_inlock(
            when,
            [=](const executor::TaskExecutor::CallbackArgs& args) {
                _chooseSyncSourceCallback(args,
                                          chooseSyncSourceAttempt + 1,
                                          chooseSyncSourceMaxAttempts,
                                          onCompletionGuard);
            },
            &_chooseSyncSourceHandle,
            str::stream() << "_chooseSyncSourceCallback-" << (chooseSyncSourceAttempt + 1));
        if (!status.isOK()) {
            onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
            return;
        }
        return;
    }
    _syncSource = syncSource.getValue();

    status = _scheduleWorkAndSaveHandle_inlock(
        [=](const executor::TaskExecutor::CallbackArgs& args) {
            _syncingFilesCallback(args, onCompletionGuard);
        },
        &_syncingFilesHandle,
        str::stream() << "_syncingFilesCallback-" << (chooseSyncSourceAttempt + 1));
    if (!status.isOK()) {
        onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
        return;
    }
} catch (const DBException&) {
    // Report exception as an initial syncer failure.
    stdx::unique_lock<Latch> lock(_mutex);
    onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, exceptionToStatus());
}

void FileCopyBasedInitialSyncer::_syncingFilesCallback(
    const executor::TaskExecutor::CallbackArgs& callbackArgs,
    std::shared_ptr<OnCompletionGuard> onCompletionGuard) noexcept {
    {
        stdx::unique_lock<Latch> lock(_mutex);
        auto status = _checkForShutdownAndConvertStatus_inlock(callbackArgs,
                                                               "error while syncing files");
        if (!status.isOK()) {
            onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
            return;
        }
    }

    auto status = _startSyncingFiles(onCompletionGuard);
    if (!status.isOK()) {
        stdx::unique_lock<Latch> lock(_mutex);
        onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
        return;
    }


    stdx::unique_lock<Latch> lock(_mutex);
    status = _prepareStorageDirectoriesForMovingPhase(lock, onCompletionGuard);
    if (!status.isOK()) {
        onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
        return;
    }

    status = _scheduleWorkAndSaveHandle_inlock(
        [=](const executor::TaskExecutor::CallbackArgs& args) {
            _movingPhaseCallback(args, onCompletionGuard);
        },
        &_movingPhaseHandle,
        "_movingPhaseCallback");
    if (!status.isOK()) {
        onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
        return;
    }
}

void FileCopyBasedInitialSyncer::_movingPhaseCallback(
    const executor::TaskExecutor::CallbackArgs& callbackArgs,
    std::shared_ptr<OnCompletionGuard> onCompletionGuard) noexcept {
    stdx::unique_lock<Latch> lock(_mutex);
    auto status =
        _checkForShutdownAndConvertStatus_inlock(callbackArgs, "error while moving files");
    if (!status.isOK()) {
        onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
        return;
    }

    {
        auto opCtx = makeOpCtx();
        Lock::GlobalLock lk(opCtx.get(), LockMode::MODE_X);
        LOGV2_DEBUG(7000026,
                    2,
                    "Obtaining the global lock for file copy based initial sync before switching "
                    "storage engines.");

        auto dummyDBPath =
            _mover.getOriginDBPath() / kSyncTargetTempDBPath.toString() / kDummyPath.toString();
        try {
            fs::remove_all(dummyDBPath);
            fs::create_directory(dummyDBPath);
        } catch (...) {
            Status err = mongo::exceptionToStatus();
            LOGV2_FATAL(
                7000040, "Occur exception while creating dummy db path", "error"_attr = err);
        }

        lock.unlock();
        switchStorage_inGlobalXLock(opCtx.get(), dummyDBPath, _storage, true);
        lock.lock();

        try {
            _startMovingFiles(lock);
        } catch (...) {
            Status err = mongo::exceptionToStatus();
            LOGV2_FATAL(7000041, "Occur exception while moving files", "error"_attr = err);
        }

        lock.unlock();
        switchStorage_inGlobalXLock(
            opCtx.get(), _mover.getOriginDBPath().string(), _storage, false);
        lock.lock();

        try {
            _mover.removeTheMoveMarkerAndSyncDir();
        } catch (...) {
            Status err = mongo::exceptionToStatus();
            LOGV2_FATAL(7000042,
                        "Occur exception while removing the move marker and initial sync directory",
                        "error"_attr = err);
        }
    }

    auto lastApplied = _updateLastAppliedOpTime();

    onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, lastApplied);
}

StatusWith<OpTimeAndWallTime> FileCopyBasedInitialSyncer::_updateLastAppliedOpTime() {
    return _dataReplicatorExternalState->loadLastOpTimeAndWallTime(makeOpCtx().get());
}

void FileCopyBasedInitialSyncer::_startMovingFiles(std::unique_lock<Latch>& lock) {
    if (MONGO_unlikely(fCBISHangBeforeDeletingOldStorageFiles.shouldFail())) {
        lock.unlock();
        LOGV2(7000027,
              "initial sync - fCBISHangBeforeDeletingOldStorageFiles fail point "
              "enabled. Blocking until fail point is disabled.");
        while (MONGO_unlikely(fCBISHangBeforeDeletingOldStorageFiles.shouldFail()) &&
               !_isShuttingDown()) {
            mongo::sleepsecs(1);
        }
        lock.lock();
    }

    _mover.writeDeleteMarker();
    _mover.deleteOldStorageFiles();

    if (MONGO_unlikely(fCBISHangAfterDeletingOldStorageFiles.shouldFail())) {
        lock.unlock();
        LOGV2(7000028,
              "initial sync - fCBISHangAfterDeletingOldStorageFiles fail point "
              "enabled. Blocking until fail point is disabled.");
        while (MONGO_unlikely(fCBISHangAfterDeletingOldStorageFiles.shouldFail()) &&
               !_isShuttingDown()) {
            mongo::sleepsecs(1);
        }
        lock.lock();
    }

    auto movingFiles = _mover.writeMoveMarker();

    if (MONGO_unlikely(fCBISHangBeforeDeletingTheDeleteMarker.shouldFail())) {
        lock.unlock();
        LOGV2(7000029,
              "initial sync - fCBISHangBeforeDeletingTheDeleteMarker fail point "
              "enabled. Blocking until fail point is disabled.");
        while (MONGO_unlikely(fCBISHangBeforeDeletingTheDeleteMarker.shouldFail()) &&
               !_isShuttingDown()) {
            mongo::sleepsecs(1);
        }
        lock.lock();
    }

    _mover.removeTheDeleteMarker();

    if (MONGO_unlikely(fCBISHangBeforeMovingTheNewFiles.shouldFail())) {
        lock.unlock();
        LOGV2(7000030,
              "initial sync - fCBISHangBeforeMovingTheNewFiles fail point "
              "enabled. Blocking until fail point is disabled.");
        while (MONGO_unlikely(fCBISHangBeforeMovingTheNewFiles.shouldFail()) &&
               !_isShuttingDown()) {
            mongo::sleepsecs(1);
        }
        lock.lock();
    }

    _mover.moveFiles(movingFiles);

    if (MONGO_unlikely(fCBISHangAfterMovingTheNewFiles.shouldFail())) {
        lock.unlock();
        LOGV2(7000031,
              "initial sync - fCBISHangAfterMovingTheNewFiles fail point "
              "enabled. Blocking until fail point is disabled.");
        while (MONGO_unlikely(fCBISHangAfterMovingTheNewFiles.shouldFail()) && !_isShuttingDown()) {
            mongo::sleepsecs(1);
        }
        lock.lock();
    }
}

void FileCopyBasedInitialSyncer::_keepCursorOpenCallback(
    const executor::TaskExecutor::CallbackArgs& callbackArgs,
    std::unique_ptr<DBClientCursor> cursor,
    std::shared_ptr<OnCompletionGuard> onCompletionGuard) noexcept {
    std::lock_guard<Latch> lock(_mutex);
    if (callbackArgs.status.code() == ErrorCodes::CallbackCanceled) {
        cursor->kill();
        _client->shutdownAndDisallowReconnect();
        return;
    }
    cursor->more();
    auto when = (*_attemptExec)->now() + _cursorKeepAliveIntervalMS;
    auto status = _scheduleWorkAtAndSaveHandle_inlock(
        when,
        [=, cursor = std::move(cursor)](const executor::TaskExecutor::CallbackArgs& args) mutable {
            _keepCursorOpenCallback(args, std::move(cursor), onCompletionGuard);
        },
        &_keepCursorOpenHandle,
        "_keepCursorOpenCallback");
    if (!status.isOK()) {
        onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
        return;
    }
}

void FileCopyBasedInitialSyncer::_finishInitialSyncAttempt(
    const StatusWith<OpTimeAndWallTime>& lastApplied) {
    auto result = lastApplied;
    ScopeGuard finishCallbackGuard([this, &result] {
        auto scheduleResult = _exec->scheduleWork(
            [=](const mongo::executor::TaskExecutor::CallbackArgs&) { _finishCallback(result); });
        if (!scheduleResult.isOK()) {
            LOGV2_WARNING(7000032,
                          "Unable to schedule initial syncer completion task due to "
                          "{error}. Running callback on current thread.",
                          "Unable to schedule initial syncer completion task. Running callback on "
                          "current thread",
                          "error"_attr = redact(scheduleResult.getStatus()));
            _finishCallback(result);
        }
    });

    LOGV2(7000033, "File copy based initial sync attempt finishing up");

    if (fs::path(storageGlobalParams.dbpath) != _mover.getOriginDBPath() &&
        !_isShuttingDown_inlock()) {
        auto opCtx = makeOpCtx();
        Lock::GlobalLock lk(opCtx.get(), LockMode::MODE_X);
        LOGV2_DEBUG(7000007,
                    2,
                    "Obtaining the global lock for file copy based initial sync before switching "
                    "storage engines.");
        LOGV2_DEBUG(7000008,
                    1,
                    "Need switch storage to origin dbpath",
                    "currentDBPath"_attr = storageGlobalParams.dbpath,
                    "originDBPath"_attr = _mover.getOriginDBPath().string());
        switchStorage_inGlobalXLock(opCtx.get(), _mover.getOriginDBPath(), _storage, false);
    }

    stdx::lock_guard<Latch> lock(_mutex);

    auto runTime = _initialSyncState ? _initialSyncState->timer.millis() : 0;
    int rollBackId = -1;
    int operationsRetried = 0;
    int totalTimeUnreachableMillis = 0;
    if (_sharedData) {
        stdx::lock_guard<InitialSyncSharedData> sdLock(*_sharedData);
        rollBackId = _sharedData->getRollBackId();
        operationsRetried = _sharedData->getTotalRetries(sdLock);
        totalTimeUnreachableMillis =
            durationCount<Milliseconds>(_sharedData->getTotalTimeUnreachable(sdLock));
    }

    _stats.initialSyncAttemptInfos.emplace_back(
        InitialSyncerBase::InitialSyncAttemptInfo{runTime,
                                                  result.getStatus(),
                                                  _syncSource,
                                                  rollBackId,
                                                  operationsRetried,
                                                  totalTimeUnreachableMillis});

    if (!result.isOK()) {
        // This increments the number of failed attempts for the current initial sync request.
        ++_stats.failedInitialSyncAttempts;
        // This increments the number of failed attempts across all initial sync attempts since
        // process startup.
        initial_sync_common_stats::initialSyncFailedAttempts.increment();
    }

    bool hasRetries = _stats.failedInitialSyncAttempts < _stats.maxFailedInitialSyncAttempts;

    initial_sync_common_stats::LogInitialSyncAttemptStats(
        result, hasRetries, _getInitialSyncProgress_inlock());

    if (result.isOK()) {
        // Scope guard will invoke _finishCallback().
        return;
    }

    LOGV2_ERROR(7000034,
                "Initial sync attempt failed -- attempts left: "
                "{attemptsLeft} cause: "
                "{error}",
                "Initial sync attempt failed",
                "attemptsLeft"_attr =
                    (_stats.maxFailedInitialSyncAttempts - _stats.failedInitialSyncAttempts),
                "error"_attr = redact(result.getStatus()));

    // Check if need to do more retries.
    if (!hasRetries) {
        LOGV2_FATAL_CONTINUE(7000035,
                             "The maximum number of retries have been exhausted for initial sync");

        initial_sync_common_stats::initialSyncFailures.increment();

        // Scope guard will invoke _finishCallback().
        return;
    }

    _attemptExec = std::make_unique<executor::ScopedTaskExecutor>(
        _exec, Status(ErrorCodes::CallbackCanceled, "Initial Sync Attempt Canceled"));
    _clonerAttemptExec = std::make_unique<executor::ScopedTaskExecutor>(
        _clonerExec, Status(ErrorCodes::CallbackCanceled, "Initial Sync Attempt Canceled"));
    _attemptCanceled = false;
    auto when = (*_attemptExec)->now() + _opts.initialSyncRetryWait;
    auto status = _scheduleWorkAtAndSaveHandle_inlock(
        when,
        [=](const executor::TaskExecutor::CallbackArgs& args) {
            _startInitialSyncAttemptCallback(
                args, _stats.failedInitialSyncAttempts, _stats.maxFailedInitialSyncAttempts);
        },
        &_startInitialSyncAttemptHandle,
        str::stream() << "_startInitialSyncAttemptCallback-" << _stats.failedInitialSyncAttempts);

    if (!status.isOK()) {
        result = status;
        // Scope guard will invoke _finishCallback().
        return;
    }

    // Next initial sync attempt scheduled successfully and we do not need to call _finishCallback()
    // until the next initial sync attempt finishes.
    finishCallbackGuard.dismiss();
}

void FileCopyBasedInitialSyncer::_finishCallback(StatusWith<OpTimeAndWallTime> lastApplied) {
    if (MONGO_unlikely(fCBISHangBeforeFinish.shouldFail())) {
        LOGV2(7000036,
              "initial sync - initialSyncHangBeforeFinish fail point "
              "enabled. Blocking until fail point is disabled.");
        while (MONGO_unlikely(fCBISHangBeforeFinish.shouldFail()) && !_isShuttingDown()) {
            mongo::sleepsecs(1);
        }
    }

    decltype(_onCompletion) onCompletion;
    {
        stdx::lock_guard<Latch> lock(_mutex);
        auto opCtx = makeOpCtx();
        _tearDown_inlock(opCtx.get(), lastApplied);
        invariant(_onCompletion);
        std::swap(_onCompletion, onCompletion);
    }

    // Any _retryingOperation is no longer active.  This must be done before signalling state
    // Complete.
    _retryingOperation = boost::none;

    // Completion callback must be invoked outside mutex.
    try {
        onCompletion(lastApplied);
    } catch (...) {
        LOGV2_WARNING(7000037,
                      "initial syncer finish callback threw exception: {error}",
                      "Initial syncer finish callback threw exception",
                      "error"_attr = redact(exceptionToStatus()));
    }

    // Destroy the remaining reference to the completion callback before we transition the state to
    // Complete so that callers can expect any resources bound to '_onCompletion' to be released
    // before InitialSyncer::join() returns.
    onCompletion = {};

    {
        stdx::lock_guard<Latch> lock(_mutex);
        invariant(_state != State::kComplete);
        _state = State::kComplete;
        _stateCondition.notify_all();

        // Clear the initial sync progress after an initial sync attempt has been successfully
        // completed.
        if (lastApplied.isOK()) {
            if (MONGO_unlikely(fCBISAllowGettingProgressAfterInitialSyncCompletes.shouldFail())) {
                _completedProgress = _getInitialSyncProgress_inlock().getOwned();
            }
            _initialSyncState.reset();
        }

        // Destroy shared references to executors.
        _attemptExec = nullptr;
        _clonerAttemptExec = nullptr;
        _clonerExec = nullptr;
        _exec = nullptr;
    }
}
}  // namespace repl
}  // namespace mongo