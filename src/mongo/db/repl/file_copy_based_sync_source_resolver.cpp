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

#define MONGO_LOGV2_DEFAULT_COMPONENT ::mongo::logv2::LogComponent::kReplication

#include "file_copy_based_sync_source_resolver.h"

#include "mongo/db/encryption/encryption_options.h"
#include "mongo/db/jsobj.h"
#include "mongo/db/repl/oplog_entry.h"
#include "mongo/db/repl/sync_source_selector.h"
#include "mongo/db/storage/wiredtiger/wiredtiger_global_options.h"
#include "mongo/logv2/log.h"
#include "mongo/platform/basic.h"
#include "mongo/rpc/get_status_from_command_result.h"
#include "mongo/util/assert_util.h"
#include "mongo/util/destructor_guard.h"
#include "mongo/util/str.h"

#include <memory>

namespace mongo {
namespace repl {

namespace {

constexpr Seconds kCommandTimeout(30);
constexpr Seconds kCommandErrorDenylistDuration(10);
constexpr Seconds kNotPrimaryAndSecondaryDenylistDuration(60);
constexpr Seconds kWireVersionDenylistDuration(600);
constexpr Seconds kDirectoryOrEncryptionDenylistDuration(600);

MONGO_FAIL_POINT_DEFINE(fCBISSkipDetectCursorTimeout);

}

FileCopyBasedSyncSourceResolver::FileCopyBasedSyncSourceResolver(
    executor::TaskExecutor* taskExecutor,
    SyncSourceSelector* syncSourceSelector,
    const OnCompletionFn& onCompletion)
    : _taskExecutor(taskExecutor),
      _syncSourceSelector(syncSourceSelector),
      _onCompletion(onCompletion) {
    uassert(ErrorCodes::BadValue, "task executor cannot be null", taskExecutor);
    uassert(ErrorCodes::BadValue, "sync source selector cannot be null", syncSourceSelector);
    uassert(ErrorCodes::BadValue, "callback function cannot be null", onCompletion);
}

FileCopyBasedSyncSourceResolver::~FileCopyBasedSyncSourceResolver() {
    DESTRUCTOR_GUARD(shutdown(); join(););
}

bool FileCopyBasedSyncSourceResolver::isActive() const {
    stdx::lock_guard<Latch> lock(_mutex);
    return _isActive_inlock();
}

bool FileCopyBasedSyncSourceResolver::_isActive_inlock() const {
    return State::kRunning == _state || State::kShuttingDown == _state;
}

Status FileCopyBasedSyncSourceResolver::startup() {
    {
        stdx::lock_guard<Latch> lock(_mutex);
        switch (_state) {
            case State::kPreStart:
                _state = State::kRunning;
                break;
            case State::kRunning:
                return Status(ErrorCodes::IllegalOperation, "sync source resolver already started");
            case State::kShuttingDown:
                return Status(ErrorCodes::ShutdownInProgress, "sync source resolver shutting down");
            case State::kComplete:
                return Status(ErrorCodes::ShutdownInProgress, "sync source resolver completed");
        }
    }

    return _chooseAndProbeNextSyncSource();
}

void FileCopyBasedSyncSourceResolver::shutdown() {
    stdx::lock_guard<Latch> lock(_mutex);
    // Transition directly from PreStart to Complete if not started yet.
    if (State::kPreStart == _state) {
        _state = State::kComplete;
        return;
    }

    // Nothing to do if we are already in ShuttingDown or Complete state.
    if (State::kShuttingDown == _state || State::kComplete == _state) {
        return;
    }

    invariant(_state == State::kRunning);
    _state = State::kShuttingDown;
}

void FileCopyBasedSyncSourceResolver::join() {
    stdx::unique_lock<Latch> lk(_mutex);
    _condition.wait(lk, [this]() { return !_isActive_inlock(); });
}

bool FileCopyBasedSyncSourceResolver::_isShuttingDown() const {
    stdx::lock_guard<Latch> lock(_mutex);
    return State::kShuttingDown == _state;
}

StatusWith<HostAndPort> FileCopyBasedSyncSourceResolver::_chooseNewSyncSource() {
    HostAndPort candidate;
    try {
        candidate = _syncSourceSelector->chooseNewSyncSource(OpTime{});
    } catch (...) {
        return exceptionToStatus();
    }

    if (_isShuttingDown()) {
        return Status(
            ErrorCodes::CallbackCanceled,
            str::stream()
                << "File copy based sync source resolver shut down before probing candidate: "
                << candidate);
    }

    return candidate;
}

Status FileCopyBasedSyncSourceResolver::_scheduleCommand(
    HostAndPort candidate,
    const executor::RemoteCommandRequest& request,
    const executor::TaskExecutor::RemoteCommandCallbackFn& cb) {
    // Once a work is scheduled, nothing prevents it finishing. We need the mutex to protect the
    // access of member variables after scheduling, because otherwise the scheduled callback could
    // finish and allow the destructor to fire before we access the member variables.
    stdx::lock_guard<Latch> lk(_mutex);
    if (_state == State::kShuttingDown) {
        return Status(ErrorCodes::CallbackCanceled,
                      str::stream()
                          << "sync source resolver shut down when schedule command on candidate: "
                          << candidate);
    }

    invariant(_state == State::kRunning);
    auto handle = _taskExecutor->scheduleRemoteCommand(request, cb);
    if (!handle.isOK()) {
        return handle.getStatus();
    }

    _helloCommandHandle = std::move(handle.getValue());
    return Status::OK();
}

void FileCopyBasedSyncSourceResolver::_helloCommandCallback(
    HostAndPort candidate, const executor::TaskExecutor::RemoteCommandCallbackArgs& reply) {
    if (reply.response.status == ErrorCodes::CallbackCanceled) {
        _finishCallback(reply.response.status).transitional_ignore();
        return;
    }

    bool isWritablePrimary = false;
    bool isSecondary = false;
    WireVersionInfo remoteInfo;
    try {
        uassertStatusOK(reply.response.status);
        uassertStatusOK(getStatusFromCommandResult(reply.response.data));
        isWritablePrimary = reply.response.data["isWritablePrimary"].booleanSafe();
        isSecondary = reply.response.data["secondary"].booleanSafe();
        remoteInfo =
            uassertStatusOK(wire_version::parseWireVersionFromHelloReply(reply.response.data));
    } catch (const DBException& ex) {
        const auto until = _taskExecutor->now() + kCommandErrorDenylistDuration;
        LOGV2(7000100,
              "Denylisting {candidate} due to error: '{error}' for {denylistDuration} "
              "until: {denylistUntil}",
              "Denylisting candidate due to error",
              "candidate"_attr = candidate,
              "error"_attr = ex,
              "denylistDuration"_attr = kCommandErrorDenylistDuration,
              "denylistUntil"_attr = until);
        _syncSourceSelector->denylistSyncSource(candidate, until);
        _chooseAndProbeNextSyncSource().transitional_ignore();
        return;
    }

    if (!isWritablePrimary && !isSecondary) {
        _syncSourceSelector->denylistSyncSource(
            candidate, _taskExecutor->now() + kNotPrimaryAndSecondaryDenylistDuration);
        _finishCallback(Status(ErrorCodes::InvalidSyncSource,
                               str::stream()
                                   << "The candidate sync source " << candidate
                                   << " is invalid because it is not primary or secondary"))
            .transitional_ignore();
        return;
    }

    auto status =
        wire_version::validateWireVersion(WireSpec::instance().get()->outgoing, remoteInfo);
    if (!status.isOK()) {
        _syncSourceSelector->denylistSyncSource(
            candidate, _taskExecutor->now() + kWireVersionDenylistDuration);
        _finishCallback(Status(ErrorCodes::InvalidSyncSource,
                               str::stream()
                                   << "The wire version ranges of the candidate " << candidate
                                   << " and the syncing node do not intersect."))
            .transitional_ignore();
        return;
    }

    status = _scheduleCommand(candidate,
                              {candidate,
                               "admin",
                               BSON("getParameter" << 1 <<
                                    "cursorTimeoutMillis" << 1 <<
                                    "storageGlobalParams.directoryperdb" << 1 <<
                                    "wiredTigerDirectoryForIndexes" << 1),
                               nullptr,
                               kCommandTimeout},
                              [=](const executor::TaskExecutor::RemoteCommandCallbackArgs& reply) {
                                  _getParameterCommandCallback(candidate, reply);
                              });
    if (!status.isOK()) {
        _finishCallback(status).transitional_ignore();
        return;
    }
}

void FileCopyBasedSyncSourceResolver::_getParameterCommandCallback(
    HostAndPort candidate, const executor::TaskExecutor::RemoteCommandCallbackArgs& reply) {
    if (reply.response.status == ErrorCodes::CallbackCanceled) {
        _finishCallback(reply.response.status).transitional_ignore();
        return;
    }

    bool directoryperdb = false;
    bool directoryForIndexes = false;
    Milliseconds cursorTimeoutMillis = getDefaultCursorTimeoutMillis();
    try {
        uassertStatusOK(reply.response.status);
        BSONObj data = reply.response.data;
        uassertStatusOK(getStatusFromCommandResult(data));
        directoryperdb = data["storageGlobalParams.directoryperdb"].booleanSafe();
        directoryForIndexes = data["wiredTigerDirectoryForIndexes"].booleanSafe();
        if (MONGO_unlikely(fCBISSkipDetectCursorTimeout.shouldFail())) {
            LOGV2_INFO(7003322,
                       "fCBISSkipDetectCursorTimeout is on, skip detect cursor timeout");
        } else if (data.hasField("cursorTimeoutMillis")) {
            long long timeoutValue = data.getField("cursorTimeoutMillis").Long();
            cursorTimeoutMillis = Milliseconds(timeoutValue);
        }
    } catch (const DBException& ex) {
        const auto until = _taskExecutor->now() + kCommandErrorDenylistDuration;
        LOGV2(7000101,
              "Denylisting {candidate} due to error: '{error}' for {denylistDuration} "
              "until: {denylistUntil}",
              "Denylisting candidate due to error",
              "candidate"_attr = candidate,
              "error"_attr = ex,
              "denylistDuration"_attr = kCommandErrorDenylistDuration,
              "denylistUntil"_attr = until);
        _syncSourceSelector->denylistSyncSource(candidate, until);
        _chooseAndProbeNextSyncSource().transitional_ignore();
        return;
    }

    if (directoryperdb != storageGlobalParams.directoryperdb ||
        directoryForIndexes != wiredTigerGlobalOptions.directoryForIndexes) {
        _syncSourceSelector->denylistSyncSource(
            candidate, _taskExecutor->now() + kDirectoryOrEncryptionDenylistDuration);
        _finishCallback(Status(ErrorCodes::InvalidSyncSource,
                               str::stream() << "The configurations 'directoryperdb' and "
                                                "'directoryForIndexes' must be same. Candidate: "
                                             << candidate))
            .transitional_ignore();
        return;
    }

    auto status = _scheduleCommand(
        candidate,
        {candidate, "admin", BSON("getCmdLineOpts" << 1), nullptr, kCommandTimeout},
        [=](const executor::TaskExecutor::RemoteCommandCallbackArgs& reply) {
            SyncSource syncSource{candidate, cursorTimeoutMillis};
            _getCmdLineOptsCommandCallback(syncSource, reply);
        });
    if (!status.isOK()) {
        _finishCallback(status).transitional_ignore();
        return;
    }
}

void FileCopyBasedSyncSourceResolver::_getCmdLineOptsCommandCallback(
    SyncSource candidate, const executor::TaskExecutor::RemoteCommandCallbackArgs& reply) {
    if (reply.response.status == ErrorCodes::CallbackCanceled) {
        _finishCallback(reply.response.status).transitional_ignore();
        return;
    }

    bool remoteEnableEncryption = false;
    try {
        uassertStatusOK(reply.response.status);
        uassertStatusOK(getStatusFromCommandResult(reply.response.data));
        BSONElement field;
        field = reply.response.data["parsed"];
        if (field.isABSONObj()) {
            field = field["security"];
            if (field.isABSONObj()) {
                field = field["enableEncryption"];
            }
        }
        remoteEnableEncryption = field.booleanSafe();
    } catch (const DBException& ex) {
        const auto until = _taskExecutor->now() + kCommandErrorDenylistDuration;
        LOGV2(7000102,
              "Denylisting {candidate} due to error: '{error}' for {denylistDuration} "
              "until: {denylistUntil}",
              "Denylisting candidate due to error",
              "candidate"_attr = candidate.address,
              "error"_attr = ex,
              "denylistDuration"_attr = kCommandErrorDenylistDuration,
              "denylistUntil"_attr = until);
        _syncSourceSelector->denylistSyncSource(candidate.address, until);
        _chooseAndProbeNextSyncSource().transitional_ignore();
        return;
    }

    if (encryptionGlobalParams.enableEncryption != remoteEnableEncryption) {
        _syncSourceSelector->denylistSyncSource(
            candidate.address, _taskExecutor->now() + kDirectoryOrEncryptionDenylistDuration);
        _finishCallback(Status(ErrorCodes::InvalidSyncSource,
                               str::stream()
                                   << "Encryption is turned on differently between the candidate "
                                   << candidate.address << " and the syncing node."))
            .transitional_ignore();
        return;
    }

    _finishCallback(candidate).ignore();
}

Status FileCopyBasedSyncSourceResolver::_chooseAndProbeNextSyncSource() {
    auto candidateResult = _chooseNewSyncSource();
    if (!candidateResult.isOK()) {
        return _finishCallback(candidateResult.getStatus());
    }

    if (candidateResult.getValue().empty()) {
        Response response;
        response.syncSourceStatus = {ErrorCodes::InvalidSyncSource, "can not find any sync source"};
        return _finishCallback(response);
    }

    auto candidate = candidateResult.getValue();
    auto status =
        _scheduleCommand(candidateResult.getValue(),
                         {candidate, "admin", BSON("hello" << 1), nullptr, kCommandTimeout},
                         [=](const executor::TaskExecutor::RemoteCommandCallbackArgs& reply) {
                             _helloCommandCallback(candidate, reply);
                         });
    if (!status.isOK()) {
        return _finishCallback(status);
    }

    return status;
}

Status FileCopyBasedSyncSourceResolver::_finishCallback(SyncSource candidate) {
    Response response;
    response.syncSourceStatus = std::move(candidate);
    return _finishCallback(response);
}

Status FileCopyBasedSyncSourceResolver::_finishCallback(Status status) {
    invariant(!status.isOK());
    Response response;
    response.syncSourceStatus = std::move(status);
    return _finishCallback(response);
}

Status FileCopyBasedSyncSourceResolver::_finishCallback(const Response& response) {
    try {
        _onCompletion(response);
    } catch (...) {
        LOGV2_WARNING(7000103,
                      "sync source resolver finish callback threw exception: {error}",
                      "Sync source resolver finish callback threw exception",
                      "error"_attr = exceptionToStatus());
    }

    stdx::lock_guard<Latch> lock(_mutex);
    invariant(_state != State::kComplete);
    _state = State::kComplete;
    _condition.notify_all();
    return response.syncSourceStatus.getStatus();
}

}  // namespace repl
}  // namespace mongo
