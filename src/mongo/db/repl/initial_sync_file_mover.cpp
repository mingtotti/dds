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

constexpr auto kDeleteMarkerFilename = "INITIAL_SYNC_FILES_TO_DELETE"_sd;
constexpr auto kMoveMarkerFilename = "INITIAL_SYNC_MOVING_FILES"_sd;

namespace fs = std::filesystem;

InitialSyncFileMover::InitialSyncFileMover(fs::path originDBPath)
    : _originDBPath(std::move(originDBPath)),
      _syncDBPath(_originDBPath / kSyncTargetTempDBPath.toString()),
      _dummyDBPath(_syncDBPath / kDummyPath.toString()) {}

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
        if (!_moveMarkerExists() && !_deleteMarkerExists()) {
            LOGV2_WARNING(7000154,
                          "A previous file based initial sync was in progress when the server "
                          "stopped, but it cannot be completed.",
                          "dbpath"_attr = _originDBPath.string(),
                          "initialSyncDir"_attr = _syncDBPath.string());
            mover::remove_all(_syncDBPath);
            return;
        }

        LOGV2_INFO(7000155,
                   "A previous file based initial sync was in progress when the server stopped.  "
                   "Attempting to complete it.",
                   "dbpath"_attr = _originDBPath.string(),
                   "initialSyncDir"_attr = _syncDBPath.string());

        if (_moveMarkerExists()) {
            auto movingFiles = readMoveMarker();
            moveFiles(movingFiles);
        } else {  // only the delete marker exists
            auto filesToDelete = readDeleteMarker();
            addFilesToDelete(std::move(filesToDelete));
            deleteOldStorageFiles();
            auto movingFiles = writeMoveMarker();
            removeTheDeleteMarker();
            moveFiles(movingFiles);
        }
    }
}

void InitialSyncFileMover::addFilesToDelete(std::vector<std::string> filesToDelete) noexcept {
    _filesToDelete = std::move(filesToDelete);
}

bool InitialSyncFileMover::_initialsyncDirExists() const {
    return fs::exists(_syncDBPath);
}

fs::path InitialSyncFileMover::getOriginDBPath() const {
    return _originDBPath;
}

bool InitialSyncFileMover::_deleteMarkerExists() const {
    return fs::exists(_originDBPath / kDeleteMarkerFilename.toString());
}
bool InitialSyncFileMover::_moveMarkerExists() const {
    return fs::exists(_originDBPath / kMoveMarkerFilename.toString());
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
        uassert(6113303,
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
                LOGV2_FATAL(7000158,
                            "A file to be moved does not exist in either the source or the "
                            "destination directory. This is unrecoverable; the node must be "
                            "resynced from the beginning.",
                            "filename"_attr = src.filename().string(),
                            "fullSourcePath"_attr = src.string(),
                            "destinationPath"_attr = dest.string());
                mover::remove_all(_syncDBPath);
                fassertFailed(7000159);
            }
        }
    }
}

void InitialSyncFileMover::writeDeleteMarker() const {
    auto temp = fs::temp_directory_path() /
        (kDeleteMarkerFilename.toString() + '.' + ProcessId::getCurrent().toString());
    std::ofstream marker(temp, std::ios_base::binary | std::ios_base::trunc);
    for (auto& p : _filesToDelete) {
        marker << p << '\0';
    }
    marker.flush();
    marker.close();
    fs::copy_file(temp, _originDBPath / kDeleteMarkerFilename.toString());
}

std::vector<std::string> InitialSyncFileMover::writeMoveMarker() const {
    auto temp = fs::temp_directory_path() /
        (kMoveMarkerFilename.toString() + '.' + ProcessId::getCurrent().toString());
    std::vector<std::string> movingFiles;
    for (auto& entry : fs::recursive_directory_iterator(_syncDBPath)) {
        if (entry.is_regular_file()) {
            auto path = entry.path();
            const std::string filename = path.filename().string();
            const auto relative = fs::relative(path, _syncDBPath);

            if (filename.find("WiredTigerPreplog") != 0 && filename.find("WiredTigerTmpLog") != 0 &&
                relative.string().find(kDummyPath.rawData()) != 0) {
                movingFiles.push_back(std::move(path));
            }
        }
    }
    std::ofstream marker(temp, std::ios_base::binary | std::ios_base::trunc);
    for (auto& p : movingFiles) {
        marker << p << '\0';
    }
    marker.flush();
    marker.close();
    fs::copy_file(temp, _originDBPath / kMoveMarkerFilename.toString());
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
    return _readMarker(_originDBPath / kDeleteMarkerFilename.toString());
}

std::vector<std::string> InitialSyncFileMover::readMoveMarker() const {
    return _readMarker(_originDBPath / kMoveMarkerFilename.toString());
}

void InitialSyncFileMover::removeTheDeleteMarker() const {
    mover::remove(_originDBPath / kDeleteMarkerFilename.toString());
}
void InitialSyncFileMover::removeTheMoveMarkerAndSyncDir() const {
    mover::remove(_originDBPath / kMoveMarkerFilename.toString());
    mover::remove_all(_originDBPath / kSyncTargetTempDBPath.toString());
}

}  // namespace repl
}  // namespace mongo