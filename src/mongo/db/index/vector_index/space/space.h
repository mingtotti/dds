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

#include "mongo/db/index/vector_index/util/hardware.h"
#include "mongo/db/index/vector_index/distance/distance.h"

namespace mongo {
namespace vector_index {

template<typename MTYPE>
using DIST_FUNC = float(*)(const MTYPE *, const MTYPE *, size_t);

template<typename MTYPE>
class SpaceInterface {
public:
    SpaceInterface(size_t dim, DIST_FUNC<MTYPE> distFunc)
    : _dim(dim),
      _dataSize(dim * sizeof(MTYPE)),
      _distFunc(distFunc) {}

    virtual ~SpaceInterface() = default;

    size_t getDataSize() const {
        return _dataSize;
    }

    size_t getDim() const {
        return _dim;
    }

    inline float calcDist(const void* pVect1, const void* pVect2) {
        return _fixup(
            _distFunc(
                static_cast<const MTYPE*>(pVect1),
                static_cast<const MTYPE*>(pVect2),
                _dim
            )
        );
    }

    virtual float normalize(float dist) = 0;

protected:
    virtual float _fixup(float dist) = 0;

    size_t _dim;
    size_t _dataSize;
    DIST_FUNC<MTYPE> _distFunc;
};

} // namespace vector_index
} // namespace mongo