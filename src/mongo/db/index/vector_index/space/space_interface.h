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
#include "mongo/db/index/vector_index/util/vector.h"
#include "mongo/db/index/vector_index/distance/distance.h"
#include "mongo/db/search_index_commands_gen.h"

namespace mongo {
namespace vector_index {

class SpaceInterface {
public:
    SpaceInterface(ScalarType type, size_t dim)
    : _type(type),
      _dim(dim),
      _dataSize(dim > 0 ? dim * getScalarSize(type) : 0) {
    }

    virtual ~SpaceInterface() = default;

    virtual VectorSimilarityEnum getSimilarity() const = 0;

    ScalarType getType() const {
        return _type;
    }

    size_t getDataSize() const {
        return _dataSize;
    }

    size_t getDim() const {
        return _dim;
    }

    inline float calcDist(const DenseVectorView& vec1, const DenseVectorView& vec2) {
        dassert(vec1.getType() == _type);
        dassert(vec2.getType() == _type);
        dassert(vec1.getDim() == _dim);
        dassert(vec2.getDim() == _dim);
        return fixup(_calcDist(vec1.getRawData(), vec2.getRawData()));
    }

    inline float calcDist(const void* pVect1, const void* pVect2) {
        return fixup(_calcDist(pVect1, pVect2));
    }

    inline float calcDistWithoutFixup(const DenseVectorView& vec1, const DenseVectorView& vec2) {
        dassert(vec1.getType() == _type);
        dassert(vec2.getType() == _type);
        dassert(vec1.getDim() == _dim);
        dassert(vec2.getDim() == _dim);
        return _calcDist(vec1.getRawData(), vec2.getRawData());
    }

    inline float calcDistWithoutFixup(const void* pVect1, const void* pVect2) {
        return _calcDist(pVect1, pVect2);
    }

    virtual float toScore(float dist) = 0;
    virtual float fixup(float dist) = 0;
    virtual bool needDequantize() const = 0;

protected:
    virtual float _calcDist(const void* pVect1, const void* pVect2) = 0;

protected:
    ScalarType _type;
    size_t _dim;
    size_t _dataSize;
};

using DIST_FUNC = float(*)(const void*, const void*, size_t);

class SpaceFuncInterface : public SpaceInterface {
public:
    SpaceFuncInterface(ScalarType type, size_t dim, DIST_FUNC distFunc)
    : SpaceInterface(type, dim),
      _distFunc(distFunc) {
    }

    virtual ~SpaceFuncInterface() = default;

protected:
    virtual inline float _calcDist(const void* pVect1, const void* pVect2) override {
        return _distFunc(pVect1, pVect2, _dim);
    }

protected:
    DIST_FUNC _distFunc;
};

} // namespace vector_index
} // namespace mongo