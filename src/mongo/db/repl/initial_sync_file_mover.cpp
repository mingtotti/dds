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

#include "initial_sync_file_mover.h"

#include "mongo/base/string_data.h"
#include "mongo/db/repl/file_copy_based_initial_sync_state.h"
#include "mongo/db/storage/storage_options.h"
#include "mongo/logv2/log.h"
#include "mongo/util/assert_util_core.h"
#include "mongo/util/fail_point.h"

namespace mongo {
namespace repl {

namespace fs = std::filesystem;

InitialSyncFileMover::InitialSyncFileMover(fs::path originDBPath)
    : _originDBPath(std::move(originDBPath)),
      _syncDBPath(_originDBPath / kSyncTargetTempDBPath.toString()),
      _dummyDBPath(_syncDBPath / kDummyPath.toString()),
      _deleteMarkerPath(_originDBPath / kDeleteMarkerFilename.toString()),
      _tempDeleteMarkerPath(_deleteMarkerPath),
      _moveMarkerPath(_originDBPath / kMoveMarkerFilename.toString()),
      _tempMoveMarkerPath(_moveMarkerPath) {
    _tempDeleteMarkerPath.replace_extension("tmp");
    _tempMoveMarkerPath.replace_extension("tmp");
}

inline namespace mover {
auto remove(const fs::path& p) {
    bool r = fs::remove(p);
    if (r) {
        LOGV2_DEBUG(7000150,
                    2,
                    "Deleting file",
                    "filename"_attr = p.filename().string(),
                    "fullPath"_attr = p.string());
    } else {
        LOGV2_DEBUG(7000151,
                    2,
                    "Not deleting because file does not exist",
                    "filename"_attr = p.filename().string(),
                    "fullPath"_attr = p.string());
    }
    return r;
}

auto remove_all(const fs::path& p) {
    uintmax_t r = fs::remove_all(p);
    if (r) {
        LOGV2_DEBUG(7000152, 2, "Deleting directory", "fullPath"_attr = p.string());
    } else {
        LOGV2_DEBUG(7000153,
                    2,
                    "Not deleting because directory does not exist",
                    "fullPath"_attr = p.string());
    }
    return r;
}
}  // namespace mover

void InitialSyncFileMover::completeCrashRecovery() {
    if (_initialsyncDirExists()) {
        bool moveMarkerExists = _moveMarkerExists();
        bool deleteMarkerExists = _deleteMarkerExists();
        if (!moveMarkerExists && !deleteMarkerExists) {
            LOGV2_WARNING(7000154,
                          "A previous file based initial sync was in progress when the server "
                          "stopped, but it cannot be completed.",
                          "dbpath"_attr = _originDBPath.string(),
                          "initialSyncDir"_attr = _syncDBPath.string());
        } else {
        LOGV2_INFO(7000155,
                   "A previous file based initial sync was in progress when the server stopped.  "
                   "Attempting to complete it.",
                   "dbpath"_attr = _originDBPath.string(),
                   "initialSyncDir"_attr = _syncDBPath.string(),
                   "moveMarkerExists"_attr = moveMarkerExists,
                   "deleteMarkerExists"_attr = deleteMarkerExists);
        if (moveMarkerExists) {
            auto movingFiles = readMoveMarker();
            moveFiles(movingFiles);
        } else {
            // only the delete marker exists
            auto filesToDelete = readDeleteMarker();
            addFilesToDelete(std::move(filesToDelete));
            deleteOldStorageFiles();
            auto movingFiles = writeMoveMarker();
            moveFiles(movingFiles);
        }
    }
    }
    // make sure to remove markers and sync directory
    removeTheDeleteMarker();
    removeTheMoveMarker();
    removeSyncDir();
}

void InitialSyncFileMover::addFilesToDelete(std::vector<std::string>&& filesToDelete) noexcept {
    _filesToDelete = std::move(filesToDelete);
}

bool InitialSyncFileMover::_initialsyncDirExists() const {
    return fs::exists(_syncDBPath);
}

bool InitialSyncFileMover::_deleteMarkerExists() const {
    return fs::exists(_deleteMarkerPath);
}
bool InitialSyncFileMover::_moveMarkerExists() const {
    return fs::exists(_moveMarkerPath);
}

void InitialSyncFileMover::deleteOldStorageFiles() const {
    for (const auto& file : _filesToDelete) {
        mover::remove(file);
    }
    mover::remove_all(_originDBPath / "journal");
}

void InitialSyncFileMover::moveFiles(const std::vector<std::string>& files) const {
    for (auto& file : files) {
        fs::path src(file);
        const auto relative = fs::relative(src, _syncDBPath);
        auto dest = _originDBPath / relative;
        std::error_code ec;
        fs::create_directories(dest.parent_path(), ec);
        uassert(7003303,
                str::stream() << "Failed to create directory " << src.parent_path().string()
                              << " Error " << ec.message(),
                !ec);

        if (fs::exists(src)) {
            fs::rename(src, dest);
            LOGV2_DEBUG(7000156,
                        2,
                        "Moving file",
                        "fullSourcePath"_attr = src.string(),
                        "destinationPath"_attr = dest.string());
        } else {
            if (fs::exists(dest)) {
                LOGV2_DEBUG(7000157,
                            2,
                            "A file to be moved does not exist.  It may have been moved previously",
                            "filename"_attr = src.filename().string(),
                            "fullSourcePath"_attr = src.string(),
                            "destinationPath"_attr = dest.string());
            } else {
                mover::remove_all(_syncDBPath);
                LOGV2_FATAL(7000158,
                            "A file to be moved does not exist in either the source or the "
                            "destination directory. This is unrecoverable; the node must be "
                            "resynced from the beginning.",
                            "filename"_attr = src.filename().string(),
                            "fullSourcePath"_attr = src.string(),
                            "destinationPath"_attr = dest.string());
                fassertFailed(7000159);
            }
        }
    }
}

void InitialSyncFileMover::writeDeleteMarker() const {
    std::ofstream marker(_tempDeleteMarkerPath, std::ios_base::binary | std::ios_base::trunc);
    for (auto& p : _filesToDelete) {
        marker << p << '\0';
    }
    marker.flush();
    marker.close();
    fs::rename(_tempDeleteMarkerPath, _deleteMarkerPath);
}

std::vector<std::string> InitialSyncFileMover::writeMoveMarker() const {
    std::vector<std::string> movingFiles;
    for (auto& entry : fs::recursive_directory_iterator(_syncDBPath)) {
        if (entry.is_regular_file()) {
            auto path = entry.path();
            const std::string filename = path.filename().string();
            const auto relative = fs::relative(path, _syncDBPath);

            if (filename.find("WiredTigerPreplog") != 0 &&
                filename.find("WiredTigerTmpLog") != 0 &&
                relative.string().find(kDummyPath.rawData()) != 0) {
                movingFiles.push_back(std::move(path));
            }
        }
    }
    std::ofstream marker(_tempMoveMarkerPath, std::ios_base::binary | std::ios_base::trunc);
    for (auto& p : movingFiles) {
        marker << p << '\0';
    }
    marker.flush();
    marker.close();
    fs::rename(_tempMoveMarkerPath, _moveMarkerPath);
    return movingFiles;
}

std::vector<std::string> _readMarker(const fs::path& path) {
    std::vector<std::string> files;
    std::ifstream marker(path, std::ios_base::binary);
    std::string file;
    while (std::getline(marker, file, '\0')) {
        files.push_back(std::move(file));
    }
    return files;
}

std::vector<std::string> InitialSyncFileMover::readDeleteMarker() const {
    return _readMarker(_deleteMarkerPath);
}

std::vector<std::string> InitialSyncFileMover::readMoveMarker() const {
    return _readMarker(_moveMarkerPath);
}

void InitialSyncFileMover::removeTheDeleteMarker() const {
    mover::remove(_tempDeleteMarkerPath);
    mover::remove(_deleteMarkerPath);
}

void InitialSyncFileMover::removeTheMoveMarker() const {
    mover::remove(_tempMoveMarkerPath);
    mover::remove(_moveMarkerPath);
}

void InitialSyncFileMover::removeSyncDir() const {
    mover::remove_all(_syncDBPath);
}

const fs::path& InitialSyncFileMover::prepareSyncDBPath() const {
    removeTheDeleteMarker();
    removeTheMoveMarker();
    if (fs::exists(_syncDBPath)) {
        try {
            fs::remove_all(_syncDBPath);
        } catch (...) {
            Status err = mongo::exceptionToStatus();
            LOGV2_FATAL(7000003,
                        "Occur exception while remove sync db path",
                        "error"_attr = err);
        }
    }
    return _syncDBPath;
}

const fs::path& InitialSyncFileMover::prepareDummyDBPath() const {
    try {
        fs::remove_all(_dummyDBPath);
        fs::create_directory(_dummyDBPath);
    } catch (...) {
        Status err = mongo::exceptionToStatus();
        LOGV2_FATAL(7000040,
                    "Occur exception while creating dummy db path",
                    "error"_attr = err);
    }
    return _dummyDBPath;
}

}  // namespace repl
}  // namespace mongo