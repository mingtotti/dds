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
#include "mongo/db/index/vector_index/space/space.h"

namespace mongo {
namespace vector_index {

class QuantizerInterface {
public:
    QuantizerInterface(
        ScalarType type,
        size_t dim,
        ScalarType quantizedType,
        size_t quantizedDim
    ) : _type(type),
        _quantizedType(quantizedType),
        _dim(dim),
        _size(dim * getScalarSize(type)),
        _quantizedDim(quantizedDim),
        _quantizedSize(quantizedDim * getScalarSize(quantizedType)) {
    };

    virtual ~QuantizerInterface() = default;

    virtual ScalarType getType() const {
        return _type;
    }

    virtual size_t getDim() const {
        return _dim;
    }

    virtual size_t getSize() const {
        return _size;
    }

    virtual ScalarType getQuantizedType() const {
        return _quantizedType;
    }

    virtual size_t getQuantizedDim() const {
        return _quantizedDim;
    }

    virtual size_t getQuantizedSize() const {
        return _quantizedSize;
    }

    virtual void encode(Vector& vector) const {
        dassert(vector.getType() == _type);
        dassert(vector.getDim() == _dim);
        if (_canEncodeOnSelf()) {
            _encode(vector.getRawData(), vector.getRawData());
            vector.force(_quantizedType, _quantizedDim);
        } else {
            Vector quantized(_quantizedType, _quantizedDim);
            _encode(vector.getRawData(), quantized.getRawData());
            vector = std::move(quantized);
        }
    }

    virtual float fixup(float dist) {
        return dist;
    }

protected:
    virtual bool _canEncodeOnSelf() const = 0;
    virtual void _encode(const void *from, void *to) const = 0;

protected:
    ScalarType _type;
    ScalarType _quantizedType;
    size_t _dim;
    size_t _size;
    size_t _quantizedDim;
    size_t _quantizedSize;
};

typedef float (*FIXUP_FUNC)(
    std::unique_ptr<SpaceInterface>&,
    QuantizerInterface&,
    float
);

inline float fixupWithDequantize(
    std::unique_ptr<SpaceInterface>& space,
    QuantizerInterface& quantizer,
    float dist
) {
    return space->fixup(quantizer.fixup(dist));
}

inline float fixupWithoutDequantize(
    std::unique_ptr<SpaceInterface>& space,
    QuantizerInterface& quantizer,
    float dist
) {
    return space->fixup(dist);
}

class SpaceQuantized : public SpaceInterface {
public:
    SpaceQuantized(
        QuantizerInterface& quantizer,
        VectorSimilarityEnum similarity,
        VectorHardwareSupport support
    ) : SpaceInterface(quantizer.getQuantizedType(), quantizer.getQuantizedDim()),
        _quantizer(quantizer),
        _space(SpaceFactory::createSpace(
            quantizer.getQuantizedType(),
            similarity,
            quantizer.getQuantizedDim(),
            support
        )) {
        if (_space->needDequantize()) {
            _fixupFunc = fixupWithDequantize;
        } else {
            _fixupFunc = fixupWithoutDequantize;
        }
    }

    virtual ~SpaceQuantized() = default;

    virtual inline float toScore(float dist) override {
        return _space->toScore(dist);
    }

    virtual inline float fixup(float dist) override {
        return _fixupFunc(_space, _quantizer, dist);
    }

    virtual inline bool needDequantize() const override {
        return false;
    }

protected:
    virtual inline float _calcDist(const void* pVect1, const void* pVect2) override {
        return _space->calcDistWithoutFixup(pVect1, pVect2);
    }

protected:
    QuantizerInterface& _quantizer;
    std::unique_ptr<SpaceInterface> _space;
    FIXUP_FUNC _fixupFunc;
};

} // namespace vector_index
} // namespace mongo