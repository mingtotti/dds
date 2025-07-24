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

#pragma once

#include "mongo/base/status.h"

namespace mongo {

namespace vector_index {

// manager for vector index memory
class VectorIndexMemoryManager {
    friend class VectorIndexMemoryContext;
public:
    VectorIndexMemoryManager() = default;
    ~VectorIndexMemoryManager() = default;

    VectorIndexMemoryManager(const VectorIndexMemoryManager&) = delete;
    VectorIndexMemoryManager& operator=(const VectorIndexMemoryManager&) = delete;
    VectorIndexMemoryManager(VectorIndexMemoryManager&&) = delete;
    VectorIndexMemoryManager& operator=(VectorIndexMemoryManager&&) = delete;

    bool reserveMemory(size_t size);
    void releaseMemory(size_t size);

    size_t getMemoryUsed() const {
        return _used.load();
    }

protected:
    void _usedMemory(size_t size);

protected:
    std::atomic<size_t> _used{0};
};

// helper functions
VectorIndexMemoryManager& getVectorIndexMemoryManager();
double getVectorIndexMemoryUsedGB();

class VectorIndexAllocError : public std::exception {
public:
    VectorIndexAllocError(size_t allocateSize, bool limitReached)
    : _allocateSize(allocateSize),
      _limitReached(limitReached) {
    }

    ~VectorIndexAllocError() = default;

public:
    size_t _allocateSize;
    bool _limitReached;
};

// memory context for vector index
class VectorIndexMemoryContext {
public:
    VectorIndexMemoryContext()
    : _manager(getVectorIndexMemoryManager()) {
    }

    ~VectorIndexMemoryContext() {
        releaseAllMemory();
    }

    void* allocate(size_t size, bool setZero = false) {
        reserveMemory(size);
        void* ptr = malloc(size);
        if (ptr == nullptr) {
            releaseMemory(size);
            throw VectorIndexAllocError(size, false);
        }
        if (setZero) {
            memset(ptr, 0, size);
        }
        return ptr;
    }

    void* reallocate(
        void* ptr, size_t oldSize, size_t newSize, bool setZero = false
    ) {
        if (oldSize >= newSize) {
            dassert(false);
            return ptr;
        }
        size_t requiredSize = newSize - oldSize;
        reserveMemory(requiredSize);
        void* newPtr = realloc(ptr, newSize);
        if (newPtr == nullptr) {
            releaseMemory(requiredSize);
            throw VectorIndexAllocError(requiredSize, false);
        }
        if (setZero) {
            memset((char*)newPtr + oldSize, 0, requiredSize);
        }
        return newPtr;
    }

    void reserveMemory(size_t size) {
        if (_manager.reserveMemory(size)) {
            _reserved += size;
        } else {
            throw VectorIndexAllocError(size, true);
        }
    }

    void releaseMemory(size_t size) {
        dassert(_reserved >= size);
        _manager.releaseMemory(size);
        _reserved -= size;
    }

    void releaseAllMemory() {
        if (_reserved > 0) {
            _manager.releaseMemory(_reserved);
            _reserved = 0;
        }
    }

    size_t getReservedMemory() const {
        return _reserved;
    }

protected:
    VectorIndexMemoryManager& _manager;
    std::atomic<size_t> _reserved{0};
};

}  // namespace vector_index
}  // namespace mongo
