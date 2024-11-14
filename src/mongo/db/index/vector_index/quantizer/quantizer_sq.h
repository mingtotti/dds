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

#include "mongo/db/index/vector_index/quantizer/quantizer_interface.h"
#include <cmath>
#include <memory>

namespace mongo {
namespace vector_index {

template<typename TO_TYPE>
class QuantizerSQBase : public QuantizerInterface {
protected:
    typedef QuantizerInterface BASE;
public:
    QuantizerSQBase(
        size_t dim,
        ScalarType quantizedType
    ) : BASE(ScalarType::kFloat, dim, quantizedType, dim),
        _step(std::pow(2.0, 8 * getScalarSize(quantizedType) - 1) - 1.0),
        _step2(_step * _step) {
        dassert(getScalarSize(quantizedType) == sizeof(TO_TYPE));
    }

    virtual ~QuantizerSQBase() = default;

    virtual inline float fixup(float dist) override {
        return dist / _step2;
    }

protected:
    virtual void _encode(const void *from, void *to) const override {
        const float* from_ptr = static_cast<const float*>(from);
        TO_TYPE* toPtr = static_cast<TO_TYPE*>(to);
        for (size_t i = 0; i < _dim; ++i) {
            toPtr[i] = _calcQuantizedValue(from_ptr[i]);
        }
    }

    inline TO_TYPE _calcQuantizedValue(float value) const {
        if (value > 1.0) {
            value = 1.0;
        } else if (value < -1.0) {
            value = -1.0;
        }
        return static_cast<TO_TYPE>(std::round(value * _step));
    }

protected:
    float _step;
    float _step2;
};

class QuantizerSQ8 : public QuantizerSQBase<int8_t> {
public:
    QuantizerSQ8(size_t dim)
    : QuantizerSQBase(dim, ScalarType::kInt8) {
    }

    virtual ~QuantizerSQ8() = default;

protected:
    bool _canEncodeOnSelf() const override {
        return true;
    }
};

} // namespace vector_index
} // namespace mongo