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

#include "mongo/base/status.h"
#include "mongo/base/status_with.h"
#include "mongo/db/cursor_server_params.h"
#include "mongo/db/repl/optime.h"
#include "mongo/db/repl/replication_process.h"
#include "mongo/db/repl/sync_source_selector.h"
#include "mongo/executor/remote_command_request.h"
#include "mongo/executor/task_executor.h"
#include "mongo/platform/mutex.h"
#include "mongo/stdx/condition_variable.h"
#include "mongo/util/net/hostandport.h"
#include "mongo/util/time_support.h"

namespace mongo {
namespace repl {
class FileCopyBasedSyncSourceResolver {
public:
    struct SyncSource {
        HostAndPort address;
        Milliseconds cursorTimeoutMillis = getDefaultCursorTimeoutMillis();
    };

    struct Response {
        // Contains the new syncSource if syncSourceStatus is OK and the HostAndPort is not empty.
        StatusWith<SyncSource> syncSourceStatus = {ErrorCodes::BadValue, "status not populated"};

        bool isOK() {
            return syncSourceStatus.isOK();
        }

        SyncSource getSyncSource() {
            invariant(syncSourceStatus.isOK());
            return syncSourceStatus.getValue();
        }
    };

    /**
     * Callback function to report final status of resolving sync source.
     */
    typedef std::function<void(const Response&)> OnCompletionFn;

    FileCopyBasedSyncSourceResolver(executor::TaskExecutor* taskExecutor,
                                    SyncSourceSelector* syncSourceSelector,
                                    const OnCompletionFn& onCompletion);
    virtual ~FileCopyBasedSyncSourceResolver();

    /**
     * Returns true if we are currently probing sync source candidates.
     */
    bool isActive() const;

    /**
     * Starts probing sync source candidates returned by the sync source selector.
     */
    Status startup();

    /**
     * Cancels all remote commands.
     */
    void shutdown();

    /**
     * Block until inactive.
     */
    void join();

private:
    bool _isActive_inlock() const;
    bool _isShuttingDown() const;

    /**
     * Returns new sync source from selector.
     */
    StatusWith<HostAndPort> _chooseNewSyncSource();

    Status _scheduleCommand(HostAndPort candidate,
                            const executor::RemoteCommandRequest& request,
                            const executor::TaskExecutor::RemoteCommandCallbackFn& cb);
    void _helloCommandCallback(HostAndPort candidate,
                               const executor::TaskExecutor::RemoteCommandCallbackArgs& reply);
    void _getParameterCommandCallback(
        HostAndPort candidate, const executor::TaskExecutor::RemoteCommandCallbackArgs& reply);
    void _getCmdLineOptsCommandCallback(
        SyncSource candidate, const executor::TaskExecutor::RemoteCommandCallbackArgs& reply);

    /**
     * Obtains new sync source candidate and schedules remote commands to check .
     * May transition state to Complete.
     * Returns status that could be used as result for startup().
     */
    Status _chooseAndProbeNextSyncSource();

    /**
     * Invokes completion callback and transitions state to State::kComplete.
     * Returns result.getStatus().
     */
    Status _finishCallback(SyncSource candidate);
    Status _finishCallback(Status status);
    Status _finishCallback(const Response& response);

    // Executor used to send remote commands to sync source candidates.
    executor::TaskExecutor* const _taskExecutor;

    // Sync source selector used to obtain sync source candidates and for us to denylist non-viable
    // candidates.
    SyncSourceSelector* const _syncSourceSelector;

    // This is invoked exactly once after startup. The caller gets the results of the sync source
    // resolver via this callback in a FileCopyBasedSyncSourceResolverResponse struct when the
    // resolver finishes.
    const OnCompletionFn _onCompletion;

    // Protects members of this sync source resolver defined below.
    mutable Mutex _mutex = MONGO_MAKE_LATCH("FileCopyBasedSyncSourceResolverResponse::_mutex");
    mutable stdx::condition_variable _condition;

    // State transitions:
    // PreStart --> Running --> ShuttingDown --> Complete
    // It is possible to skip intermediate states. For example,
    // Calling shutdown() when the resolver has not started will transition from PreStart directly
    // to Complete.
    enum class State { kPreStart, kRunning, kShuttingDown, kComplete };
    State _state = State::kPreStart;

    executor::TaskExecutor::CallbackHandle _helloCommandHandle;
    executor::TaskExecutor::CallbackHandle _getParameterCommandHandle;
    executor::TaskExecutor::CallbackHandle _getCmdLineOptCommandHandle;
};
}  // namespace repl
}  // namespace mongo