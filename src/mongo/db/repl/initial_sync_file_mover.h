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

#include "mongo/base/string_data.h"
#include "mongo/util/concurrency/with_lock.h"

#include <string>
#include <vector>
#include <filesystem>
namespace mongo {
namespace repl {

class InitialSyncFileMover {
public:
    InitialSyncFileMover(std::filesystem::path originDBPath);
    void addFilesToDelete(std::vector<std::string>&&) noexcept;
    void completeCrashRecovery();
    void deleteOldStorageFiles() const;
    void moveFiles(const std::vector<std::string>& files) const;
    void writeDeleteMarker() const;
    std::vector<std::string> writeMoveMarker() const;
    std::vector<std::string> readDeleteMarker() const;
    std::vector<std::string> readMoveMarker() const;
    void removeTheDeleteMarker() const;
    void removeTheMoveMarker() const;
    void removeSyncDir() const;
    const std::filesystem::path& prepareSyncDBPath() const;
    const std::filesystem::path& prepareDummyDBPath() const;

    const std::filesystem::path& getOriginDBPath() const {
        return _originDBPath;
    }

    const std::filesystem::path& getSyncDBPath() const {
        return _syncDBPath;
    }

    const std::filesystem::path& getDummyDBPath() const {
        return _dummyDBPath;
    }

private:
    bool _initialsyncDirExists() const;
    bool _deleteMarkerExists() const;
    bool _moveMarkerExists() const;

    static constexpr StringData kSyncTargetTempDBPath = ".initialsync"_sd;
    static constexpr StringData kDummyPath = ".dummy"_sd;

    static constexpr StringData kDeleteMarkerFilename = "INITIAL_SYNC_FILES_TO_DELETE"_sd;
    static constexpr StringData kMoveMarkerFilename = "INITIAL_SYNC_MOVING_FILES"_sd;

    std::filesystem::path _originDBPath;
    std::filesystem::path _syncDBPath;
    std::filesystem::path _dummyDBPath;
    std::filesystem::path _deleteMarkerPath;
    std::filesystem::path _tempDeleteMarkerPath;
    std::filesystem::path _moveMarkerPath;
    std::filesystem::path _tempMoveMarkerPath;
    std::vector<std::string> _filesToDelete;
};
}  // namespace repl
}  // namespace mongo