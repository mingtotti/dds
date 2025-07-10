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

#pragma once

#include "mongo/base/error_codes.h"
#include "mongo/db/repl/backup_file_cloner.h"
#include "mongo/db/repl/file_copy_based_initial_sync_state.h"
#include "mongo/db/repl/file_copy_based_sync_source_resolver.h"
#include "mongo/db/repl/initial_sync_file_mover.h"
#include "mongo/db/repl/initial_syncer_base.h"
#include <optional>

namespace mongo {
namespace repl {
class FileCopyBasedInitialSyncer : public InitialSyncerBase {
public:
    FileCopyBasedInitialSyncer(
        InitialSyncerInterface::Options opts,
        std::unique_ptr<DataReplicatorExternalState> dataReplicatorExternalState,
        ThreadPool* writerPool,
        StorageInterface* storage,
        ReplicationProcess* replicationProcess,
        const OnCompletionFn& onCompletion);

    virtual ~FileCopyBasedInitialSyncer();

    Status startup(OperationContext* opCtx, std::uint32_t maxAttempts) noexcept final;

    Status shutdown() final;

    void join() final;

    BSONObj getInitialSyncProgress() const final;

    void cancelCurrentAttempt() final;

    std::string getInitialSyncMethod() const final;

    bool allowLocalDbAccess() const final;

private:
    void _cancelRemainingWork_inlock();
    void _shutdownFetcher_inlock(std::unique_ptr<Fetcher>& fetcher);

    /**
     * Callback to start a single initial sync attempt.
     */
    void _startInitialSyncAttemptCallback(const executor::TaskExecutor::CallbackArgs& callbackArgs,
                                          std::uint32_t initialSyncAttempt,
                                          std::uint32_t initialSyncMaxAttempts) noexcept;

    /**
     * Callback to obtain sync source from sync source selector.
     * For every initial sync attempt, we will try up to 'numInitialSyncConnectAttempts' times (at
     * an interval of '_opts.syncSourceRetryWait' ms) to obtain a valid sync source before giving up
     * and returning ErrorCodes::InitialSyncOplogSourceMissing.
     */
    void _chooseSyncSourceCallback(const executor::TaskExecutor::CallbackArgs& callbackArgs,
                                   std::uint32_t chooseSyncSourceAttempt,
                                   std::uint32_t chooseSyncSourceMaxAttempts,
                                   std::shared_ptr<OnCompletionGuard> onCompletionGuard) noexcept;
    /**
     * Callback to syncing files from sync source
     */
    void _prepareSyncingFilesCallback(const executor::TaskExecutor::CallbackArgs& callbackArgs,
                                      std::shared_ptr<OnCompletionGuard> onCompletionGuard) noexcept;

    /**
     * Callback to fetch backup cursor from sync source
     */
    void _fetchBackupCursorCallback(const executor::TaskExecutor::CallbackArgs& callbackArgs,
                                    std::shared_ptr<OnCompletionGuard> onCompletionGuard) noexcept;

    /**
     * Callback to fetch backup extend cursor from sync source
     */
    void _fetchBackupExtendCursorCallback(const executor::TaskExecutor::CallbackArgs& callbackArgs,
                                          OpTime targetOpTime,
                                          std::shared_ptr<OnCompletionGuard> onCompletionGuard) noexcept;

    /**
     * Callback to clone file from sync source
     */
    void _cloneFileCallback(const executor::TaskExecutor::CallbackArgs& callbackArgs,
                            std::shared_ptr<OnCompletionGuard> onCompletionGuard) noexcept;

    /**
     * Callback to start to delete old storage files
     */
    void _movingPhaseCallback(const executor::TaskExecutor::CallbackArgs& callbackArgs,
                              std::shared_ptr<OnCompletionGuard> onCompletionGuard) noexcept;

    /**
     * Reports result of current initial sync attempt. May schedule another initial sync attempt
     * depending on shutdown state and whether we've exhausted all initial sync retries.
     */
    void _finishInitialSyncAttempt(const StatusWith<OpTimeAndWallTime>& lastApplied);

    /**
     * Invokes completion callback and transitions state to State::kComplete.
     */
    void _finishCallback(StatusWith<OpTimeAndWallTime> lastApplied);

    /**
     * Sets up internal state to begin initial sync.
     */
    void _setUp_inlock(OperationContext* opCtx, std::uint32_t maxAttempts);

    /**
     * Tears down internal state before reporting final status to caller.
     */
    void _tearDown_inlock(OperationContext* opCtx,
                          const StatusWith<OpTimeAndWallTime>& lastApplied);

    BSONObj _getInitialSyncProgress_inlock() const;

    void _appendInitialSyncProgressMinimal_inlock(BSONObjBuilder* bob) const;

    // must called without _mutex
    StatusWith<FileCopyBasedSyncSourceResolver::SyncSource> _selectAndValidateSyncSource();

    StatusWith<OpTime> _getSyncSourceLastOpTime(std::unique_lock<Latch>& lock);

    Status _getListOfOldFilesToBeDeleted(WithLock);

    Status _prepareMovingPhase_inlock(std::unique_lock<Latch>& lock);

    Status _cleanUpLocalCollectionsAfterSync(OperationContext* opCtx, const BSONObj& replSetConfig);

    void _replicationStartupRecovery();

    StatusWith<OpTimeAndWallTime> _updateLastAppliedOpTime();

    void _startMovingFiles(std::unique_lock<Latch>& lock);

    StatusWith<std::unique_ptr<DBClientConnection>> _createConnection_inlock(WithLock, StringData name);

    Status _prepareSyncingFiles_inlock(WithLock);

    void _scheduleKeepBackupCursorAlive_inlock(WithLock);
    void _killBackupCursor_inlock();

    //
    // All member variables are labeled with one of the following codes indicating the
    // synchronization rules for accessing them.
    //
    // (R)  Read-only in concurrent operation; no synchronization required.
    // (S)  Self-synchronizing; access in any way from any context.
    // (M)  Reads and writes guarded by _mutex
    // (X)  Reads and writes must be performed in a callback in _exec
    // (MX) Must hold _mutex and be in a callback in _exec to write; must either hold
    //      _mutex or be in a callback in _exec to read.

    // Handle to currently scheduled _startInitialSyncAttemptCallback() task.
    executor::TaskExecutor::CallbackHandle _startInitialSyncAttemptHandle;  // (M)

    // Handle to currently scheduled _chooseSyncSourceCallback() task.
    executor::TaskExecutor::CallbackHandle _chooseSyncSourceHandle;  // (M)

    // Handle to currently scheduled _syncingFilesCallback() task.
    executor::TaskExecutor::CallbackHandle _syncingFilesHandle;  // (M)

    executor::TaskExecutor::CallbackHandle _fetchBackupCursorHandle;  // (M)
    executor::TaskExecutor::CallbackHandle _fetchBackupExtendCursorHandle;  // (M)

    // Handle to currently scheduled _movingPhaseCallback() task.
    executor::TaskExecutor::CallbackHandle _movingPhaseHandle;  // (M)

    executor::TaskExecutor::CallbackHandle _cloneFileHandle;  // (M)

    // The operation, if any, currently being retried because of a network error.
    InitialSyncSharedData::RetryableOperation _retryingOperation;  // (M)

    std::unique_ptr<FileCopyBasedInitialSyncState> _initialSyncState;  // (M)

    // Data shared by cloners and syncer.  Follow InitialSyncSharedData synchronization rules.
    std::unique_ptr<InitialSyncSharedData> _sharedData;  // (S)

    std::unique_ptr<Fetcher> _backupCursorFetcher; // (M)
    std::unique_ptr<Fetcher> _backupCursorExtendFetcher; // (M)

    CancellationSource _backupCursorKeepAliveCancellation; // (X)
    boost::optional<SemiFuture<void>> _backupCursorKeepAliveFuture; // (M)
    // Interval to keep backup cursor alive
    Milliseconds _keepBackupCursorAliveIntervalMS; // (M)

    // File mover after clone from remote
    InitialSyncFileMover _mover;  // (X)

    // The initial sync attempt has been canceled
    bool _attemptCanceled = false;  // (X)

    BSONObj _completedProgress; // (M)
};
}  // namespace repl
}  // namespace mongo