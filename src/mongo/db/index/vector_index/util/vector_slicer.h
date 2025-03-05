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

#include "mongo/db/index/vector_index/util/vector.h"
#include <boost/optional.hpp>

namespace mongo {
namespace vector_index {

class VectorSlicer {
public:
    VectorSlicer(size_t dim, size_t count)
    : _dim(dim),
      _count(count) {
        _offsets = std::make_unique<uint32_t[]>(count + 1);
        uassert(ErrorCodes::InternalError, "Failed to allocate memory for offsets", _offsets);
    }

    virtual ~VectorSlicer() = default;

    size_t getDim() const {
        return _dim;
    }

    size_t getSlices() const {
        return _count;
    }

    size_t getSliceOffset(size_t slice) const {
        dassert(slice < _count);
        return _offsets[slice];
    }

    size_t getSliceSize(size_t slice) const {
        dassert(slice < _count);
        return _offsets[slice + 1] - _offsets[slice];
    }

    DenseVectorView getSlice(size_t slice, const DenseVectorView& vec) const {
        dassert(slice < _count);
        return DenseVectorView(
            vec.getType(),
            getSliceSize(slice),
            ((const char*)vec.getRawData()) +
                getSliceOffset(slice) * getScalarSize(vec.getType())
        );
    }

    void setSliceOffset(size_t slice, size_t offset) {
        dassert(slice <= _count);
        _offsets[slice] = offset;
    }

protected:
    size_t _dim = 0;
    size_t _count = 0;
    std::unique_ptr<uint32_t[]> _offsets;
};

} // namespace vector_index
} // namespace mongo