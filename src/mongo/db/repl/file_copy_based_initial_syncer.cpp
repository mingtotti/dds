/**
 *    Copyright (C) 2023-present SequoiaDB Ltd.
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
#include "mongo/db/namespace_string.h"
#include "mongo/db/index_builds_coordinator.h"
#include "mongo/db/pipeline/aggregation_request_helper.h"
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
#include "mongo/util/exit.h"
#include "mongo/util/future_util.h"

#include <filesystem>
#include <optional>
#include <string_view>

namespace mongo {
namespace repl {

namespace {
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

MONGO_FAIL_POINT_DEFINE(fCBISHangAfterBackupCursor);
MONGO_FAIL_POINT_DEFINE(fCBISHangAfterBackupCursorDrains);
MONGO_FAIL_POINT_DEFINE(fCBISHangDuringBackupCursor);
MONGO_FAIL_POINT_DEFINE(fCBISHangGetLocalFiles);

constexpr int kBackupCursorDenylistSeconds = 60;
constexpr int kBackupCursorFileFetcherRetryAttempts = 10;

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

template <typename Lock>
class WithLockGuard {
public:
    WithLockGuard(Lock& lock)
    : _lock(lock) {
        invariant(!_lock.owns_lock());
        _lock.lock();
    }

    ~WithLockGuard() {
        _lock.unlock();
    }

protected:
    Lock& _lock;
};

template <typename Lock>
class WithoutLockGuard {
public:
    WithoutLockGuard(Lock& lock)
    : _lock(lock) {
        invariant(_lock.owns_lock());
        _lock.unlock();
    }

    ~WithoutLockGuard() {
        _lock.lock();
    }

protected:
    Lock& _lock;
};

}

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
      _keepBackupCursorAliveIntervalMS(getDefaultCursorTimeoutMillis() / 2),
      _mover(storageGlobalParams.dbpath) {}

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
    LOGV2_DEBUG(7008424, 1, "Start cancel remaining works");
    _killBackupCursor_inlock();
    _cancelHandle_inlock(_startInitialSyncAttemptHandle);
    _cancelHandle_inlock(_chooseSyncSourceHandle);
    _cancelHandle_inlock(_fetchBackupCursorHandle);
    _cancelHandle_inlock(_fetchBackupExtendCursorHandle);
    _cancelHandle_inlock(_cloneFileHandle);
    _cancelHandle_inlock(_movingPhaseHandle);
    if (_sharedData) {
        stdx::lock_guard<InitialSyncSharedData> lock(*_sharedData);
        _sharedData->setStatusIfOK(
            lock, Status{ErrorCodes::CallbackCanceled, "Initial sync attempt canceled"});
    }
    if (_client) {
        _client->shutdownAndDisallowReconnect();
    }
    _shutdownFetcher_inlock(_backupCursorFetcher);
    _backupCursorFetcher.reset();
    _shutdownFetcher_inlock(_backupCursorExtendFetcher);
    _backupCursorExtendFetcher.reset();
    _backupCursorKeepAliveCancellation = {};
    _backupCursorKeepAliveFuture = boost::none;
    (*_attemptExec)->shutdown();
    (*_clonerAttemptExec)->shutdown();
    _attemptCanceled = true;
    LOGV2_DEBUG(7008425, 1, "End cancel remaining works");
}

void FileCopyBasedInitialSyncer::_shutdownFetcher_inlock(std::unique_ptr<Fetcher>& fetcher) {
    if (fetcher) {
        fetcher->shutdown();
    }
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
    _initialSyncState->getApproxSizes(approxTotalBytesCopied);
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

StatusWith<FileCopyBasedSyncSourceResolver::SyncSource>
FileCopyBasedInitialSyncer::_selectAndValidateSyncSource() {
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

StatusWith<OpTime> FileCopyBasedInitialSyncer::_getSyncSourceLastOpTime(std::unique_lock<Latch>& lock) {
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
        WithoutLockGuard guard(lock);
        LOGV2(7000002,
              "initial sync - fCBISHangAfterAttemptingGetLastApplied fail point "
              "enabled. Blocking until fail point is disabled.");
        while (MONGO_unlikely(fCBISHangAfterAttemptingGetLastApplied.shouldFail()) && !_isShuttingDown()) {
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
            reinitializeStorageEngine(opCtx, StorageEngineInitFlags(), [&newPath, opCtx]() {
                storageGlobalParams.dbpath = newPath;
                repl::clearLocalOplogPtr(opCtx->getServiceContext());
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

Status FileCopyBasedInitialSyncer::_prepareMovingPhase_inlock(std::unique_lock<Latch>& lock) {
    {
        WithoutLockGuard guard(lock);
        if (MONGO_unlikely(fCBISHangGetLocalFiles.shouldFail())) {
            LOGV2(7008012,
                  "initial sync - fCBISHangGetLocalFiles fail point "
                  "enabled. Blocking until fail point is disabled.");
            while (MONGO_unlikely(fCBISHangGetLocalFiles.shouldFail()) && !_isShuttingDown_unsafe()) {
                mongo::sleepsecs(1);
            }
        }
    }
    auto status = _getListOfOldFilesToBeDeleted(lock);
    if (!status.isOK()) {
        return status;
    }

    if (_isShuttingDown_inlock()) {
        LOGV2_INFO(7008013,
                   "Initial syncer is shutting down before moving files");
        return Status(ErrorCodes::CallbackCanceled, "initial syncer is shutting down");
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

        fs::path syncDBPath = _mover.getSyncDBPath();
        {
            WithoutLockGuard guard(lock);
            switchStorage_inGlobalXLock(opCtx.get(), syncDBPath, _storage, false);
        }

        status = _cleanUpLocalCollectionsAfterSync(opCtx.get(), replSetConfig);
    }
    _replicationStartupRecovery();

    return Status::OK();
}

void FileCopyBasedInitialSyncer::_replicationStartupRecovery() {
    _replicationProcess->getReplicationRecovery()
        ->recoverFromOplogAsStandalone(makeOpCtx().get(), true);
    _storage->setStableTimestamp(
        getGlobalServiceContext(), _initialSyncState->currentOplogEnd.getTimestamp());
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
    auto ns = NamespaceString::makeCollectionlessAggregateNSS(NamespaceString::kAdminDb);
    AggregateCommandRequest aggRequest(ns, {stage});
    aggRequest.setReadConcern(ReadConcernArgs::kImplicitDefault);
    aggRequest.setWriteConcern(WriteConcernOptions());

    auto opCtx = makeOpCtx();
    DBDirectClient localClient(opCtx.get());
    std::unique_ptr<DBClientCursor> cursor = uassertStatusOK(DBClientCursor::fromAggregationRequest(
        &localClient, std::move(aggRequest), true /* secondaryOk */, true));
    auto cursorId = cursor->getCursorId();
    try {
        std::vector<std::string> filesToDelete;
        if (cursor->more()) {
            cursor->nextSafe();
            while (cursor->more()) {
                auto fileInfo = cursor->nextSafe();
                filesToDelete.push_back(fileInfo.getField("filename").String());
            }
        }
        cursor->kill();
        // make sure cursor is killed
        if (MONGO_unlikely(globalInShutdownDeprecated())) {
            LOGV2_DEBUG(7008014, 2, "Shutting down while $backupCursor to fetch local files",
                        "cursorID"_attr = cursor->getCursorId(),
                        "files"_attr = filesToDelete.size());
            localClient.killCursor(ns, cursorId);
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

    auto syncSourceRes = [&] {
        WithoutLockGuard guard(lock);
        return _selectAndValidateSyncSource();
    } ();
    if (!syncSourceRes.isOK()) {
        if (chooseSyncSourceAttempt + 1 >= chooseSyncSourceMaxAttempts) {
            onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, syncSourceRes.getStatus());
            return;
        }

        auto when = (*_attemptExec)->now() + _opts.syncSourceRetryWait;
        LOGV2_DEBUG(7000025,
                    1,
                    "Error getting sync source: '{error}', trying again in "
                    "{syncSourceRetryWait} at {retryTime}. Attempt {chooseSyncSourceAttempt} of "
                    "{numInitialSyncConnectAttempts}",
                    "Error getting sync source. Waiting to retry",
                    "error"_attr = syncSourceRes.getStatus(),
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
    auto syncSource = syncSourceRes.getValue();
    _syncSource = syncSource.address;
    _keepBackupCursorAliveIntervalMS = syncSource.cursorTimeoutMillis / 2;
    if (_keepBackupCursorAliveIntervalMS < Milliseconds(1000)) {
        _keepBackupCursorAliveIntervalMS = Milliseconds(1000);
    }
    LOGV2_DEBUG(7000700,
                1,
                "Estimated backup cursor keep alive timeout",
                "source"_attr = _syncSource,
                "cursorKeepAliveIntervalMS"_attr = _keepBackupCursorAliveIntervalMS);

    status = _scheduleWorkAndSaveHandle_inlock(
        [=](const executor::TaskExecutor::CallbackArgs& args) {
            _prepareSyncingFilesCallback(args, onCompletionGuard);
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

void FileCopyBasedInitialSyncer::_prepareSyncingFilesCallback(
    const executor::TaskExecutor::CallbackArgs& callbackArgs,
    std::shared_ptr<OnCompletionGuard> onCompletionGuard) noexcept {
    stdx::unique_lock<Latch> lock(_mutex);
    auto status = _checkForShutdownAndConvertStatus_inlock(callbackArgs, "error while syncing files");
    if (!status.isOK()) {
        onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
        return;
    }

    status = _prepareSyncingFiles_inlock(lock);
    if (!status.isOK()) {
        onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
        return;
    }

    status = _scheduleWorkAndSaveHandle_inlock(
        [=](const executor::TaskExecutor::CallbackArgs& args) {
            _fetchBackupCursorCallback(args, onCompletionGuard);
        },
        &_fetchBackupCursorHandle,
        "_fetchBackupCursorCallback"
    );
    if (!status.isOK()) {
        onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
        return;
    }
}

void FileCopyBasedInitialSyncer::_fetchBackupCursorCallback(
    const executor::TaskExecutor::CallbackArgs& callbackArgs,
    std::shared_ptr<OnCompletionGuard> onCompletionGuard
) noexcept try {
    stdx::unique_lock<Latch> lock(_mutex);
    auto status = _checkForShutdownAndConvertStatus_inlock(
        callbackArgs, "error fetching backup cursor");
    if (!status.isOK()) {
        onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
        return;
    }

    const auto aggrCmdObj = [] {
        AggregateCommandRequest aggrReq(
            NamespaceString::makeCollectionlessAggregateNSS(NamespaceString::kAdminDb),
            {BSON("$backupCursor" << BSONObj())}
        );
        aggrReq.setReadConcern(ReadConcernArgs::kImplicitDefault);
        aggrReq.setWriteConcern(WriteConcernOptions());
        return aggrReq.toBSON(BSONObj());
    } ();

    auto fetchStatus = std::make_shared<boost::optional<Status>>();
    auto backupInfo = std::make_shared<BackupInfo>();
    const auto fetcherCallback = [this, fetchStatus, backupInfo] (
        const Fetcher::QueryResponseStatus& dataStatus,
        Fetcher::NextAction* nextAction,
        BSONObjBuilder* getMoreBob
    ) noexcept {
        try {
            uassertStatusOK(dataStatus);

            if (MONGO_unlikely(fCBISHangAfterOpeningBackupCursor.shouldFail())) {
                if (backupInfo->fileList.empty()) {
                    LOGV2(7000012,
                          "initial sync - fCBISHangAfterOpeningBackupCursor fail point "
                          "enabled. Blocking until fail point is disabled.");
                    while (MONGO_unlikely(fCBISHangAfterOpeningBackupCursor.shouldFail()) && !_isShuttingDown_unsafe()) {
                        mongo::sleepsecs(1);
                    }
                }
            }

            const auto& data = dataStatus.getValue();
            for (const BSONObj& doc : data.documents) {
                if (MONGO_unlikely(fCBISHangDuringBackupCursor.shouldFail())) {
                    LOGV2(7008422,
                          "initial sync - fCBISHangDuringBackupCursor fail point "
                          "enabled. Blocking until fail point is disabled.");
                    while (MONGO_unlikely(fCBISHangDuringBackupCursor.shouldFail()) && !_isShuttingDown_unsafe()) {
                        mongo::sleepsecs(1);
                    }
                }
                if (doc["metadata"]) {
                    // First batch must contain the metadata.
                    const auto& metadata = doc["metadata"].Obj();

                    LOGV2_DEBUG(7000011,
                                2,
                                "Opened backup cursor on sync source.",
                                "syncSrc"_attr = _syncSource,
                                "metadata"_attr = metadata,
                                "backupCursorId"_attr = data.cursorId,
                                "backupCursorCollection"_attr = data.nss);

                    backupInfo->cursorId = data.cursorId;
                    backupInfo->nss = data.nss;
                    backupInfo->backupId = UUID(uassertStatusOK(UUID::parse(metadata["backupId"])));
                    backupInfo->remoteDBPath = metadata.getField("dbpath").String();
                    backupInfo->oplogEnd = OpTime::parse(metadata.getObjectField("oplogEnd"));
                } else {
                    BackupFileCloner::FileMetadata metadata;
                    auto remoteFilename = doc.getField("filename").String();
                    metadata.remoteFilename = remoteFilename;
                    metadata.fileSize = doc.getField("fileSize").Long();
                    LOGV2_DEBUG(7008411,
                                1,
                                "Backup cursor entry",
                                "filename"_attr = metadata.remoteFilename,
                                "fileSize"_attr = metadata.fileSize,
                                "fetched"_attr = backupInfo->fileList.size()
                    );
                    backupInfo->fileList.push_back(std::move(metadata));
                    if (MONGO_unlikely(fCBISHangAfterBackupCursorDrains.shouldFail())) {
                        fs::path file(remoteFilename);
                        if (file.filename().string() == "WiredTiger") {
                            LOGV2(7008426,
                                  "initial sync - fCBISHangAfterBackupCursorDrains fail point "
                                  "enabled. Blocking until fail point is disabled.");
                            while (MONGO_unlikely(fCBISHangAfterBackupCursorDrains.shouldFail()) && !_isShuttingDown_unsafe()) {
                                mongo::sleepsecs(1);
                            }
                        }
                    }
                }
            }

            *fetchStatus = Status::OK();
            if (!getMoreBob || data.documents.empty()) {
                LOGV2_DEBUG(7008417,
                            1,
                            "Backup cursor ended");

                if (MONGO_unlikely(fCBISHangAfterBackupCursor.shouldFail())) {
                    LOGV2(7008421,
                          "initial sync - fCBISHangAfterBackupCursor fail point "
                          "enabled. Blocking until fail point is disabled.");
                    while (MONGO_unlikely(fCBISHangAfterBackupCursor.shouldFail()) && !_isShuttingDown_unsafe()) {
                        mongo::sleepsecs(1);
                    }
                }

                // Exit fetcher but keep the backupCursor alive to prevent WT on sync source
                // from modifying file bytes. backupCursor can be closed after all files are
                // copied
                *nextAction = Fetcher::NextAction::kExitAndKeepCursorAlive;
                return;
            }

            getMoreBob->append("getMore", data.cursorId);
            getMoreBob->append("collection", data.nss.coll());
        } catch (DBException& ex) {
            LOGV2_ERROR(
                128408, "Error fetching backup cursor entries", "error"_attr = ex.toString());
            *fetchStatus = ex.toStatus();
            // In case of following error:
            // "Location50886: The existing backup cursor must be closed before $backupCursor can
            // succeed." replace error code with InvalidSyncSource to ensure fallback to logical
            if (fetchStatus->get().code() == 50886) {
                *fetchStatus = Status{ErrorCodes::InvalidSyncSource, ex.reason()};
            }
        }
    };
    _backupCursorFetcher = std::make_unique<Fetcher>(
        *_attemptExec,
        _syncSource,
        NamespaceString::kAdminDb.toString(),
        aggrCmdObj,
        fetcherCallback,
        ReadPreferenceSetting(ReadPreference::PrimaryPreferred).toContainingBSON(),
        executor::RemoteCommandRequest::kNoTimeout,
        executor::RemoteCommandRequest::kNoTimeout,
        RemoteCommandRetryScheduler::makeRetryPolicy<ErrorCategory::RetriableError>(
            kBackupCursorFileFetcherRetryAttempts,
            executor::RemoteCommandRequest::kNoTimeout
        )
    );

    Status scheduleStatus = _backupCursorFetcher->schedule();
    if (!scheduleStatus.isOK()) {
        _backupCursorFetcher.reset();
        onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, scheduleStatus);
        return;
    }

    bool completionCalled = false;
    auto future = _backupCursorFetcher->onCompletion()
        .thenRunOn(**_attemptExec)
        .then([this, fetchStatus, backupInfo, onCompletionGuard, &completionCalled] {
            completionCalled = true;
            stdx::unique_lock<Latch> lock(_mutex);
            if (!*fetchStatus) {
                // the callback was never invoked
                uasserted(7008413, "Internal error running cursor callback in command");
            }
            auto status = fetchStatus->get();
            if (!status.isOK()) {
                LOGV2_DEBUG(7008419,
                            1,
                            "Backup cursor fetch error",
                            "status"_attr = status);
                onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
                // processed, so clear fetch status
                *fetchStatus = Status::OK();
                return;
            }
            if (_isShuttingDown_inlock()) {
                LOGV2_DEBUG(7008423, 1, "Initial sync is shutting down");
                status = Status(ErrorCodes::Interrupted, "Initial sync is shutting down");
                onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
                return;
            }

            _initialSyncState->backupCursorInfo =
                std::make_unique<BackupCursorInfo>(
                    backupInfo->cursorId,
                    backupInfo->nss,
                    backupInfo->backupId
                );
            _initialSyncState->remoteDBPath = backupInfo->remoteDBPath;
            _initialSyncState->expectingOplogEnd = backupInfo->oplogEnd;
            _initialSyncState->previousOplogEnd = backupInfo->oplogEnd;
            for (auto fileMetadata : backupInfo->fileList) {
                _initialSyncState->initialBackupDataSize += fileMetadata.fileSize;
                _initialSyncState->waitingList.push(fileMetadata);
            }
            uassert(7008415,
                    "Internal error: no file names collected from sync source",
                    !_initialSyncState->waitingList.empty());
            _scheduleKeepBackupCursorAlive_inlock(lock);

            // schedule clone file callback
            status = _scheduleWorkAndSaveHandle_inlock(
                [this, onCompletionGuard](const executor::TaskExecutor::CallbackArgs& args) {
                    _cloneFileCallback(args, onCompletionGuard);
                },
                &_cloneFileHandle,
                str::stream() << "_cloneFileCallback-" << _initialSyncState->finishedStats.size()
            );
            if (!status.isOK()) {
                onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
                return;
            }
        });
    {
        WithoutLockGuard guard(lock);
        future.wait();
    }
    if (!completionCalled) {
        if (!fetchStatus->value().isOK()) {
            LOGV2_DEBUG(
                7008015, 1,
                "Failed to run backup cursor fetcher",
                "status"_attr = fetchStatus->value()
            );
            onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, fetchStatus->value());
        } else if (_isShuttingDown_inlock()) {
            LOGV2_DEBUG(
                7008017, 1,
                "Shutting down during backup cursor fetcher"
            );
            onCompletionGuard->setResultAndCancelRemainingWork_inlock(
                lock,
                Status(ErrorCodes::Interrupted, "Initial sync is shutting down")
            );
        }
    }
} catch (const DBException&) {
    stdx::unique_lock<Latch> lock(_mutex);
    onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, exceptionToStatus());
}

void FileCopyBasedInitialSyncer::_fetchBackupExtendCursorCallback(
    const executor::TaskExecutor::CallbackArgs& callbackArgs,
    OpTime targetOpTime,
    std::shared_ptr<OnCompletionGuard> onCompletionGuard
) noexcept try {
    stdx::unique_lock<Latch> lock(_mutex);
    auto status = _checkForShutdownAndConvertStatus_inlock(
        callbackArgs, "error fetching backup extend cursor");
    if (!status.isOK()) {
        onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
        return;
    }

    if (MONGO_unlikely(fCBISHangBeforeExtendBackupCursor.shouldFail())) {
        WithoutLockGuard guard(lock);
        LOGV2(7000016,
              "initial sync - fCBISHangBeforeExtendBackupCursor fail point "
              "enabled. Blocking until fail point is disabled.");
        while (MONGO_unlikely(fCBISHangBeforeExtendBackupCursor.shouldFail()) && !_isShuttingDown_inlock()) {
            mongo::sleepsecs(1);
        }
    }

    LOGV2_DEBUG(7000015,
                2,
                "Trying to extend the backup cursor on sync source.",
                "SyncSrc"_attr = _syncSource,
                "backupId"_attr = _initialSyncState->getBackupId(),
                "extendTo"_attr = targetOpTime);

    _initialSyncState->expectingOplogEnd = targetOpTime;
    const auto aggrCmdObj = [this, targetOpTime] {
        AggregateCommandRequest aggrReq(
            NamespaceString::makeCollectionlessAggregateNSS(NamespaceString::kAdminDb),
            {BSON("$backupCursorExtend" <<
                    BSON("backupId" << _initialSyncState->getBackupId() <<
                         "timestamp" << targetOpTime.getTimestamp()))}
        );
        aggrReq.setReadConcern(ReadConcernArgs::kImplicitDefault);
        aggrReq.setWriteConcern(WriteConcernOptions());
        aggrReq.setMaxTimeMS(fileBasedInitialSyncExtendCursorTimeoutMS);
        return aggrReq.toBSON(BSONObj());
    } ();

    auto fetchStatus = std::make_shared<boost::optional<Status>>();
    auto fileList = std::make_shared<std::vector<BackupFileCloner::FileMetadata>>();
    const auto fetcherCallback = [fetchStatus, fileList] (
        const Fetcher::QueryResponseStatus& dataStatus,
        Fetcher::NextAction* nextAction,
        BSONObjBuilder* getMoreBob
    ) noexcept {
        try {
            uassertStatusOK(dataStatus);

            const auto& data = dataStatus.getValue();
            for (const BSONObj& doc : data.documents) {
                BackupFileCloner::FileMetadata metadata;
                metadata.remoteFilename = doc.getField("filename").String();
                // $backupCursorExtend would not return the filesize, the size of a journal file is
                // 100MB. However, in some cases it is not correct. We would not handle it.
                metadata.fileSize = 104857600;
                LOGV2_DEBUG(7008410,
                            1,
                            "Backup extend cursor entry",
                            "filename"_attr = metadata.remoteFilename,
                            "fileSize"_attr = metadata.fileSize);
                fileList->push_back(std::move(metadata));
            }

            *fetchStatus = Status::OK();
            if (!getMoreBob || data.documents.empty()) {
                LOGV2_DEBUG(7008418,
                            1,
                            "Backup extend cursor ended");
                return;
            }

            getMoreBob->append("getMore", data.cursorId);
            getMoreBob->append("collection", data.nss.coll());
        } catch (DBException& ex) {
            LOGV2_ERROR(
                128409, "Error fetching backup extend cursor entries", "error"_attr = ex.toString());
            *fetchStatus = ex.toStatus();
            // In case of following error:
            // "Location50886: The existing backup cursor must be closed before $backupCursor can
            // succeed." replace error code with InvalidSyncSource to ensure fallback to logical
            if (fetchStatus->get().code() == 50886) {
                *fetchStatus = Status{ErrorCodes::InvalidSyncSource, ex.reason()};
            }
        }
    };
    _backupCursorExtendFetcher = std::make_unique<Fetcher>(
        *_attemptExec,
        _syncSource,
        NamespaceString::kAdminDb.toString(),
        aggrCmdObj,
        fetcherCallback,
        ReadPreferenceSetting(ReadPreference::PrimaryPreferred).toContainingBSON(),
        executor::RemoteCommandRequest::kNoTimeout,
        executor::RemoteCommandRequest::kNoTimeout,
        RemoteCommandRetryScheduler::makeRetryPolicy<ErrorCategory::RetriableError>(
            kBackupCursorFileFetcherRetryAttempts,
            executor::RemoteCommandRequest::kNoTimeout
        )
    );

    Status scheduleStatus = _backupCursorExtendFetcher->schedule();
    if (!scheduleStatus.isOK()) {
        _backupCursorExtendFetcher.reset();
        onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, scheduleStatus);
        return;
    }

    bool completionCalled = false;
    auto future = _backupCursorExtendFetcher->onCompletion()
        .thenRunOn(**_attemptExec)
        .then([this, fetchStatus, fileList, onCompletionGuard, &completionCalled] {
            completionCalled = true;
            stdx::unique_lock<Latch> lock(_mutex);
            if (!*fetchStatus) {
                // the callback was never invoked
                uasserted(7008412, "Internal error running cursor callback in command");
            }
            auto status = fetchStatus->get();
            if (!status.isOK()) {
                LOGV2_DEBUG(7008420,
                            1,
                            "Backup extend cursor fetch error",
                            "status"_attr = status);
                onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
                // processed, so clear fetch status
                *fetchStatus = Status::OK();
                return;
            }

            for (auto fileMetadata : *fileList) {
                _initialSyncState->initialBackupDataSize += fileMetadata.fileSize;
                _initialSyncState->waitingList.push(fileMetadata);
            }
            uassert(7008414,
                    "Internal error: no file names collected from sync source",
                    !_initialSyncState->waitingList.empty());

            // schedule clone file callback
            status = _scheduleWorkAndSaveHandle_inlock(
                [this, onCompletionGuard](const executor::TaskExecutor::CallbackArgs& args) {
                    _cloneFileCallback(args, onCompletionGuard);
                },
                &_cloneFileHandle,
                str::stream() << "_cloneFileCallback-" << _initialSyncState->finishedStats.size()
            );
            if (!status.isOK()) {
                onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
                return;
            }
        });
    {
        WithoutLockGuard guard(lock);
        future.wait();
    }
    if (!completionCalled) {
        if (!fetchStatus->value().isOK()) {
            LOGV2_DEBUG(
                7008016, 1,
                "Failed to run backup extend cursor fetcher",
                "status"_attr = fetchStatus->value()
            );
            onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, fetchStatus->value());
        } else if (_isShuttingDown_inlock()) {
            LOGV2_DEBUG(
                7008018, 1,
                "Shutting down during backup extend cursor fetcher"
            );
            onCompletionGuard->setResultAndCancelRemainingWork_inlock(
                lock,
                Status(ErrorCodes::Interrupted, "Initial sync is shutting down")
            );
        }
    }
} catch (const DBException&) {
    stdx::unique_lock<Latch> lock(_mutex);
    onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, exceptionToStatus());
}

void FileCopyBasedInitialSyncer::_cloneFileCallback(
    const executor::TaskExecutor::CallbackArgs& callbackArgs,
    std::shared_ptr<OnCompletionGuard> onCompletionGuard
) noexcept try {
    // stdx::lock_guard<Latch> lock(_mutex);
    stdx::unique_lock<Latch> lock(_mutex);
    auto status = _checkForShutdownAndConvertStatus_inlock(callbackArgs, "error cloning file");
    if (!status.isOK()) {
        onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
        return;
    }

    uassert(7008416,
            "Internal error: no file names collected from sync source",
            !_initialSyncState->waitingList.empty());

    if (!_initialSyncState->waitingList.empty()) {
        // create connection to the sync source
        auto connRes = _createConnection_inlock(lock, "BackupFileCloner");
        if (!connRes.isOK()) {
            onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, connRes.getStatus());
            return;
        }
        auto syncSourceConn = std::move(connRes.getValue());

        auto& fileMetadata = _initialSyncState->waitingList.front();
        auto cloner = std::make_shared<BackupFileCloner>(
            _initialSyncState->getBackupId(),
            fileMetadata.remoteFilename,
            fileMetadata.fileSize,
            _initialSyncState->remoteDBPath,
            _mover.getSyncDBPath(),
            _sharedData.get(),
            _syncSource,
            syncSourceConn.get(),
            _storage,
            _writerPool
        );
        _initialSyncState->currentCloner = cloner;
        {
            WithoutLockGuard guard(lock);
            LOGV2_DEBUG(7000013,
                        1,
                        "Attempting to clone file in FileCopyBasedInitialSyncer",
                        "fileName"_attr = cloner->getRemoteFileName(),
                        "fileSize"_attr = cloner->getRemoteFileSize());
            status = cloner->run();
        }
        if (!status.isOK()) {
            if (status.code() == ErrorCodes::CursorKilled) {
                Milliseconds currentIntervalMS = _keepBackupCursorAliveIntervalMS;
                if (_keepBackupCursorAliveIntervalMS.count() > 1) {
                    _keepBackupCursorAliveIntervalMS /= 2;
                }
                LOGV2_WARNING(7000700,
                              "Failed to clone file due to cursor timeout",
                              "fileName"_attr = cloner->getRemoteFileName(),
                              "currentKeepAliveIntervalMS"_attr = currentIntervalMS,
                              "nextKeepAliveIntervalMS"_attr = _keepBackupCursorAliveIntervalMS,
                              "error"_attr = status);

            } else {
                LOGV2_WARNING(7000018,
                              "Failed to clone file",
                              "fileName"_attr = cloner->getRemoteFileName(),
                              "error"_attr = status);
            }
            onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
            return;
        } else {
            LOGV2_DEBUG(7000049,
                        1,
                        "Cloned file",
                        "fileName"_attr = cloner->getRemoteFileName());
        }
        _initialSyncState->finishedStats.push_back(cloner->getStats());
        _initialSyncState->currentCloner.reset();
        _initialSyncState->waitingList.pop();
    }

    if (_initialSyncState->waitingList.empty()) {
        if (!_initialSyncState->currentOplogEnd.isNull()) {
            _initialSyncState->previousOplogEnd = _initialSyncState->currentOplogEnd;
        }
        _initialSyncState->currentOplogEnd = _initialSyncState->expectingOplogEnd;
        ++(_initialSyncState->cycles);

        if (MONGO_unlikely(fCBISHangAfterExtendingBackupCursor.shouldFail()) && _initialSyncState->cycles > 1) {
            WithoutLockGuard guard(lock);
            LOGV2(7000020,
                  "initial sync - fCBISHangAfterExtendingBackupCursor fail point "
                  "enabled. Blocking until fail point is disabled.");
            while (MONGO_unlikely(fCBISHangAfterExtendingBackupCursor.shouldFail()) && !_isShuttingDown()) {
                mongo::sleepsecs(1);
            }
        }

        auto swSourceOpTime = _getSyncSourceLastOpTime(lock);
        if (!swSourceOpTime.isOK()) {
            onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, swSourceOpTime.getStatus());
            return;
        }
        OpTime sourceLastOpTime = swSourceOpTime.getValue();
        OpTime localLastOpTime = _initialSyncState->currentOplogEnd;

        if (((fileBasedInitialSyncMaxLagSec < sourceLastOpTime.getSecs() - localLastOpTime.getSecs()) &&
             (_initialSyncState->cycles < fileBasedInitialSyncMaxCyclesWithoutProgress)) ||
            ((MONGO_unlikely(fCBISForceExtendBackupCursor.shouldFail())) &&
             (_initialSyncState->cycles == 1))) {
            // schedule backup extend cursor
            auto status = _scheduleWorkAndSaveHandle_inlock(
                [this, sourceLastOpTime, onCompletionGuard](
                    const executor::TaskExecutor::CallbackArgs& args) {
                    _fetchBackupExtendCursorCallback(args, sourceLastOpTime, onCompletionGuard);
                },
                &_fetchBackupExtendCursorHandle,
                str::stream() << "_fetchBackupExtendCursorCallback-" << _initialSyncState->cycles
            );
            if (!status.isOK()) {
                onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
                return;
            }
        } else {
            _killBackupCursor_inlock();

            if (MONGO_unlikely(fCBISHangAfterFileCloning.shouldFail())) {
                WithoutLockGuard guard(lock);
                LOGV2(7000004,
                      "initial sync - fCBISHangAfterFileCloning fail point "
                      "enabled. Blocking until fail point is disabled.");
                while (MONGO_unlikely(fCBISHangAfterFileCloning.shouldFail()) && !_isShuttingDown()) {
                    mongo::sleepsecs(1);
                }
            }

            if (fileBasedInitialSyncMaxLagSec <
                sourceLastOpTime.getSecs() - localLastOpTime.getSecs()) {
                onCompletionGuard->setResultAndCancelRemainingWork_inlock(
                    lock,
                    Status(
                        ErrorCodes::InvalidSyncSource,
                        str::stream() << "the syncing node has not caught up the sync source " << _syncSource
                    )
                );
                return;
            }
            status = _scheduleWorkAndSaveHandle_inlock(
                [=](const executor::TaskExecutor::CallbackArgs& args) {
                    _movingPhaseCallback(args, onCompletionGuard);
                },
                &_movingPhaseHandle,
                "_movingPhaseCallback"
            );
            if (!status.isOK()) {
                onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
                return;
            }
        }
    } else {
        // schedule next file cloning
        auto status = _scheduleWorkAndSaveHandle_inlock(
            [this, onCompletionGuard](
                const executor::TaskExecutor::CallbackArgs& args) {
                _cloneFileCallback(args, onCompletionGuard);
            },
            &_cloneFileHandle,
            str::stream() << "_cloneFileCallback-" << _initialSyncState->finishedStats.size()
        );
        if (!status.isOK()) {
            onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
            return;
        }
    }
} catch (const DBException&) {
    // Report exception as an initial syncer failure.
    stdx::unique_lock<Latch> lock(_mutex);
    onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, exceptionToStatus());
}


void FileCopyBasedInitialSyncer::_movingPhaseCallback(
    const executor::TaskExecutor::CallbackArgs& callbackArgs,
    std::shared_ptr<OnCompletionGuard> onCompletionGuard) noexcept {
    stdx::unique_lock<Latch> lock(_mutex);
    auto status = _checkForShutdownAndConvertStatus_inlock(
        callbackArgs, "error while moving files");
    if (!status.isOK()) {
        onCompletionGuard->setResultAndCancelRemainingWork_inlock(lock, status);
        return;
    }

    // prepare moving phase
    status = _prepareMovingPhase_inlock(lock);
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

        fs::path dummyDBPath = _mover.prepareDummyDBPath();
        {
            WithoutLockGuard guard(lock);
            switchStorage_inGlobalXLock(opCtx.get(), dummyDBPath, _storage, true);
        }

        try {
            _startMovingFiles(lock);
        } catch (...) {
            Status err = mongo::exceptionToStatus();
            LOGV2_FATAL(7000041, "Occur exception while moving files", "error"_attr = err);
        }

        {
            WithoutLockGuard guard(lock);
            switchStorage_inGlobalXLock(opCtx.get(), _mover.getOriginDBPath(), _storage, false);
        }

        try {
            _mover.removeTheMoveMarker();
            _mover.removeSyncDir();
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
        WithoutLockGuard guard(lock);
        LOGV2(7000027,
              "initial sync - fCBISHangBeforeDeletingOldStorageFiles fail point "
              "enabled. Blocking until fail point is disabled.");
        while (MONGO_unlikely(fCBISHangBeforeDeletingOldStorageFiles.shouldFail()) && !_isShuttingDown()) {
            mongo::sleepsecs(1);
        }
    }

    _mover.writeDeleteMarker();
    _mover.deleteOldStorageFiles();

    if (MONGO_unlikely(fCBISHangAfterDeletingOldStorageFiles.shouldFail())) {
        WithoutLockGuard guard(lock);
        LOGV2(7000028,
              "initial sync - fCBISHangAfterDeletingOldStorageFiles fail point "
              "enabled. Blocking until fail point is disabled.");
        while (MONGO_unlikely(fCBISHangAfterDeletingOldStorageFiles.shouldFail()) && !_isShuttingDown()) {
            mongo::sleepsecs(1);
        }
    }

    auto movingFiles = _mover.writeMoveMarker();

    if (MONGO_unlikely(fCBISHangBeforeDeletingTheDeleteMarker.shouldFail())) {
        WithoutLockGuard guard(lock);
        LOGV2(7000029,
              "initial sync - fCBISHangBeforeDeletingTheDeleteMarker fail point "
              "enabled. Blocking until fail point is disabled.");
        while (MONGO_unlikely(fCBISHangBeforeDeletingTheDeleteMarker.shouldFail()) && !_isShuttingDown()) {
            mongo::sleepsecs(1);
        }
    }

    _mover.removeTheDeleteMarker();

    if (MONGO_unlikely(fCBISHangBeforeMovingTheNewFiles.shouldFail())) {
        WithoutLockGuard guard(lock);
        LOGV2(7000030,
              "initial sync - fCBISHangBeforeMovingTheNewFiles fail point "
              "enabled. Blocking until fail point is disabled.");
        while (MONGO_unlikely(fCBISHangBeforeMovingTheNewFiles.shouldFail()) && !_isShuttingDown()) {
            mongo::sleepsecs(1);
        }
    }

    _mover.moveFiles(movingFiles);

    if (MONGO_unlikely(fCBISHangAfterMovingTheNewFiles.shouldFail())) {
        WithoutLockGuard guard(lock);
        LOGV2(7000031,
              "initial sync - fCBISHangAfterMovingTheNewFiles fail point "
              "enabled. Blocking until fail point is disabled.");
        while (MONGO_unlikely(fCBISHangAfterMovingTheNewFiles.shouldFail()) && !_isShuttingDown()) {
            mongo::sleepsecs(1);
        }
    }
}

StatusWith<std::unique_ptr<DBClientConnection>>
FileCopyBasedInitialSyncer::_createConnection_inlock(WithLock, StringData name) {
    auto syncSourceConn = _createClientFn();
    auto connStatus = syncSourceConn->connect(_syncSource, name, boost::none);
    if (!connStatus.isOK()) {
        return connStatus;
    }
    connStatus = replAuthenticate(syncSourceConn.get())
        .withContext(str::stream() << "Failed to authenticate to " << _syncSource);
    if (!connStatus.isOK()) {
        return connStatus;
    }
    return {std::move(syncSourceConn)};
}

Status FileCopyBasedInitialSyncer::_prepareSyncingFiles_inlock(WithLock lock) {
    fs::path initialSyncDir = _mover.prepareSyncDBPath();
    _sharedData = std::make_unique<InitialSyncSharedData>(
        0, _allowedOutageDuration, getGlobalServiceContext()->getFastClockSource());
    _initialSyncState = std::make_unique<FileCopyBasedInitialSyncState>();
    auto connRes = _createConnection_inlock(lock, "FileCopyBasedInitialSyncer");
    if (!connRes.isOK()) {
        return connRes.getStatus();
    }
    _client = std::move(connRes.getValue());
    return Status::OK();
}

void FileCopyBasedInitialSyncer::_scheduleKeepBackupCursorAlive_inlock(WithLock) {
    LOGV2_DEBUG(7003430,
                2,
                "Schedule keep backup cursor alive task");
    executor::RemoteCommandRequest getMoreRequest(
        _syncSource,
        _initialSyncState->getBackupNSS().db().toString(),
        BSON("getMore" << _initialSyncState->getBackupCursorId() <<
             "collection" << _initialSyncState->getBackupNSS().coll().toString()),
        nullptr);
    getMoreRequest.fireAndForgetMode = executor::RemoteCommandRequest::FireAndForgetMode::kOn;
    _backupCursorKeepAliveFuture = AsyncTry(
        [executor = **_attemptExec, getMoreRequest, cancellationSource = _backupCursorKeepAliveCancellation] {
            LOGV2_DEBUG(7003431,
                        2,
                        "Schedule get more coomand to keep backup cursor alive");
            return executor->scheduleRemoteCommand(std::move(getMoreRequest),
                                                   cancellationSource.token());
        })
        .until([](auto&&) { return false; })
        .withDelayBetweenIterations(_keepBackupCursorAliveIntervalMS)
        .on(**_attemptExec, _backupCursorKeepAliveCancellation.token())
        .onCompletion([](auto&&) {})
        .semi();
}

void FileCopyBasedInitialSyncer::_killBackupCursor_inlock() {
    if (!_backupCursorKeepAliveFuture) {
        return;
    }
    _backupCursorKeepAliveCancellation.cancel();
    LOGV2_INFO(7003421,
               "Killing backup cursor",
               "cursorId"_attr = _initialSyncState->getBackupCursorId());
    executor::RemoteCommandRequest request(
        _syncSource,
        _initialSyncState->getBackupNSS().db().toString(),
        BSON("killCursors" << _initialSyncState->getBackupNSS().coll().toString() <<
             "cursors" << BSON_ARRAY(_initialSyncState->getBackupCursorId())),
        nullptr);
    auto scheduleResult = (*_attemptExec)->scheduleRemoteCommand(
        request,
        [](const executor::TaskExecutor::RemoteCommandCallbackArgs& args) {
            if (!args.response.isOK()) {
                LOGV2_WARNING(7003005,
                              "killCursors command task failed",
                              "error"_attr = redact(args.response.status));
                return;
            }
            auto status = getStatusFromCommandResult(args.response.data);
            if (status.isOK()) {
                LOGV2_INFO(7003415, "Killed backup cursor");
            } else {
                LOGV2_WARNING(7003006,
                              "killCursors command failed",
                              "error"_attr = redact(status));
            }
        }
    );
    if (!scheduleResult.isOK()) {
        LOGV2_WARNING(7003004,
                      "Failed to run killCursors command on backup cursor",
                      "status"_attr = scheduleResult.getStatus());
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
