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

#include "mongo/db/index/vector_index/quantizer/quantizer.h"
#include <cmath>
#include <memory>

namespace mongo {
namespace vector_index {

template<typename FROM_TYPE, typename TO_TYPE>
class QuantizerSQBase : public QuantizerInterface<FROM_TYPE> {
protected:
    typedef QuantizerInterface<FROM_TYPE> BASE;
public:
    QuantizerSQBase(SpaceInterface<FROM_TYPE>* fromSpace,
                    std::unique_ptr<SpaceInterface<TO_TYPE>>&& toSpace)
    : BASE(fromSpace),
      _quantizedSpace(std::move(toSpace)),
      _step(std::pow(2.0, 8 * sizeof(TO_TYPE) - 1) - 1.0),
      _step2(_step * _step) {
    }

    virtual ~QuantizerSQBase() = default;

    virtual size_t getQuantizedDim() const {
        return _quantizedSpace->getDim();
    }

    virtual size_t getQuantizedSize() const {
        return _quantizedSpace->getDataSize();
    }

    virtual void encode(const void *from, void *to) const {
        const FROM_TYPE *from_ptr = static_cast<const FROM_TYPE *>(from);
        TO_TYPE *toPtr = static_cast<TO_TYPE *>(to);
        for (size_t i = 0; i < _quantizedSpace->getDim(); ++i) {
            toPtr[i] = _calcQuantizedValue(from_ptr[i]);
        }
    }

    virtual float calcDist(const void* pVect1, const void* pVect2) {
        return _quantizedSpace->calcDist(pVect1, pVect2) / _step2;
    }

    virtual bool isTheSame(const void *encoded, const void *decoded) {
        const TO_TYPE *encoded_ptr = static_cast<const TO_TYPE *>(encoded);
        const FROM_TYPE *decoded_ptr = static_cast<const FROM_TYPE *>(decoded);
        for (size_t i = 0; i < _quantizedSpace->getDim(); ++i) {
            if (encoded_ptr[i] != _calcQuantizedValue(decoded_ptr[i])) {
                return false;
            }
        }
        return true;
    }

protected:
    inline TO_TYPE _calcQuantizedValue(FROM_TYPE value) const {
        if (value > 1.0) {
            value = 1.0;
        } else if (value < -1.0) {
            value = -1.0;
        }
        return static_cast<TO_TYPE>(std::round(value * _step));
    }

protected:
    std::unique_ptr<SpaceInterface<TO_TYPE>> _quantizedSpace;
    float _step;
    // squared step
    float _step2;
};

template<typename FROM_TYPE>
class QuantizerSQ8 : public QuantizerSQBase<FROM_TYPE, int8_t> {
public:
    QuantizerSQ8(SpaceInterface<FROM_TYPE>* fromSpace,
                 std::unique_ptr<SpaceInterface<int8_t>>&& toSpace)
    : QuantizerSQBase<FROM_TYPE, int8_t>(fromSpace, std::move(toSpace)) {
    }

    virtual ~QuantizerSQ8() = default;
};

} // namespace vector_index
} // namespace mongo