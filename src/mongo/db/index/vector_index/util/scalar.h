/**
 *    Copyright (C) 2023-present SequoaDB, Inc.
 *
 *    This program is free software: you can redistribute it and/or modify
 *    it under the terms of the Server Side Public License, version 1,
 *    as published by SequoaDB, Inc.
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

#include "mongo/util/assert_util.h"

namespace mongo {
namespace vector_index {

enum class ScalarType {
    kInt8 = 0,
    kInt16,
    kInt32,
    kInt64,
    kUint8,
    kUint16,
    kUint32,
    kUint64,
    kFloat,
    kDouble,
};

const size_t kVectorScalarSize[] = {
    1, // kInt8
    2, // kInt16
    4, // kInt32
    8, // kInt64
    1, // kUint8
    2, // kUint16
    4, // kUint32
    8, // kUint64
    4, // kFloat
    8, // kDouble
};

inline size_t getScalarSize(ScalarType type) {
    return kVectorScalarSize[static_cast<int>(type)];
}

#pragma pack(1)

typedef uint32_t ScalarIndexType;

template<typename T>
struct SparseScalar {
    ScalarIndexType index;
    T value;

    inline bool operator <(const SparseScalar<T>& other) const {
        return index < other.index;
    }
};

typedef SparseScalar<float> SparseScalarFloat;

template<typename T>
struct SparseVectorData {
    uint32_t nonZeroDim;
    SparseScalar<T> data[0];
};

typedef SparseVectorData<float> SparseVectorDataFloat;

#pragma pack()

inline size_t getSparseScalarSize(ScalarType type) {
    return sizeof(ScalarIndexType) + getScalarSize(type);
}

} // namespace vector_index
} // namespace mongo