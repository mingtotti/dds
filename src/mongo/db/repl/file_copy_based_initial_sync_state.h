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

#include "mongo/bson/timestamp.h"
#include "mongo/db/cursor_id.h"
#include "mongo/db/repl/backup_file_cloner.h"
#include <queue>

namespace mongo {
namespace repl {

struct BackupCursorInfo {
    BackupCursorInfo() = default;
    BackupCursorInfo(CursorId cursorId,
                     NamespaceString nss,
                     boost::optional<UUID> backupId)
        : cursorId(cursorId),
          nss(std::move(nss)),
          backupId(backupId) {}

    CursorId cursorId = 0;
    NamespaceString nss;
    boost::optional<UUID> backupId;
};

struct BackupInfo {
    CursorId cursorId = 0;
    NamespaceString nss;
    boost::optional<UUID> backupId;
    std::vector<BackupFileCloner::FileMetadata> fileList;
    std::string remoteDBPath;
    OpTime oplogEnd;
};

/**
 * Holder of state for file copy based initial sync (FileCopyBasedInitialSyncer).
 */
struct FileCopyBasedInitialSyncState {
    FileCopyBasedInitialSyncState() {}

    void appendStats(BSONObjBuilder& bob) {
        if (!finishedStats.empty() || currentCloner) {
            BSONArrayBuilder filesBuilder(bob.subarrayStart("files"));
            for (auto& stats : finishedStats) {
                BSONObjBuilder subBuilder(filesBuilder.subobjStart());
                stats.append(&subBuilder);
                subBuilder.doneFast();
            }
            if (currentCloner) {
                BSONObjBuilder subBuilder(filesBuilder.subobjStart());
                currentCloner->getStats().append(&subBuilder);
                subBuilder.doneFast();
            }
            filesBuilder.doneFast();
        }
    }

    void getApproxSizes(long long& approxTotalBytesCopied) {
        if (!finishedStats.empty() || currentCloner) {
            for (auto& stats : finishedStats) {
                approxTotalBytesCopied += stats.bytesCopied;
            }
            if (currentCloner) {
                approxTotalBytesCopied += currentCloner->getStats().bytesCopied;
            }
        }
    }

    const UUID& getBackupId() const {
        invariant(backupCursorInfo && backupCursorInfo->backupId);
        return backupCursorInfo->backupId.get();
    }

    const NamespaceString& getBackupNSS() const {
        invariant(backupCursorInfo);
        return backupCursorInfo->nss;
    }

    const CursorId& getBackupCursorId() {
        invariant(backupCursorInfo);
        return backupCursorInfo->cursorId;
    }

    std::unique_ptr<BackupCursorInfo> backupCursorInfo;
    std::queue<BackupFileCloner::FileMetadata> waitingList;
    std::shared_ptr<BackupFileCloner> currentCloner;
    std::vector<BackupFileCloner::Stats> finishedStats;
    std::string remoteDBPath;
    long long initialBackupDataSize = 0;
    int cycles = 0;
    OpTime previousOplogEnd;
    OpTime expectingOplogEnd;
    OpTime currentOplogEnd;
    Timer timer;
};
}  // namespace repl
}  // namespace mongo