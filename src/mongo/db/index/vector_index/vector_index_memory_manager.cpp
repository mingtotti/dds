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

#define MONGO_LOGV2_DEFAULT_COMPONENT ::mongo::logv2::LogComponent::kVectorIndex

#include "mongo/db/index/vector_index/vector_index_memory_manager.h"

#include "mongo/db/index/vector_index_gen.h"
#include "mongo/util/fail_point.h"

namespace mongo {

namespace {
MONGO_FAIL_POINT_DEFINE(vectorIndexMemoryReserveFailed);
}

namespace vector_index {

// VectorIndexMemoryManager
bool VectorIndexMemoryManager::reserveMemory(size_t size) {
    if (MONGO_unlikely(vectorIndexMemoryReserveFailed.shouldFail())) {
        return false;
    }
    int limitGB = gVectorIndexMaxCacheSizeGB.load();
    if (MONGO_unlikely(limitGB > 0)) {
        size_t limit = static_cast<size_t>(limitGB) << 30;
        if (_used.load() + size > limit) {
            return false;
        }
    }
    _used += size;
    return true;
}

void VectorIndexMemoryManager::releaseMemory(size_t size) {
    // subtract size from memory used in atomic, avoid underflow
    while (true) {
        size_t oldMemoryUsed = _used.load();
        size_t newMemoryUsed =
            (oldMemoryUsed > size) ? (oldMemoryUsed - size) : (0);
        if (_used.compare_exchange_weak(oldMemoryUsed, newMemoryUsed)) {
            break;
        }
    }
}

void VectorIndexMemoryManager::_usedMemory(size_t size) {
    _used += size;
}

// helper functions
VectorIndexMemoryManager& getVectorIndexMemoryManager() {
    static VectorIndexMemoryManager manager;
    return manager;
}

double getVectorIndexMemoryUsedGB() {
    return
        (double)(getVectorIndexMemoryManager().getMemoryUsed()) /
        (1024.0 * 1024.0 * 1024.0);
}

}  // namespace vector_index
}  // namespace mongo
