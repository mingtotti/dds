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
using NORM_FUNC = float(*)(const MTYPE *, size_t);

template<typename MTYPE>
class NormalizerInterface {
public:
    NormalizerInterface(size_t dim, NORM_FUNC<MTYPE> normFunc)
    : _dim(dim),
      _normFunc(normFunc) {}

    ~NormalizerInterface() = default;

    size_t getDim() const {
        return _dim;
    }

    void normalize(MTYPE* vect) {
        static const float eps = std::numeric_limits<float>::min() * 2;
        float normSqr = _normFunc(vect, _dim);
        if (normSqr > 0.0 && std::abs(1.0f - normSqr) > eps) {
            float norm = std::sqrt(normSqr);
            for (size_t i = 0; i < _dim; i++) {
                vect[i] = (MTYPE)((float)vect[i] / norm);
            }
        }
    }

protected:
    size_t _dim;
    NORM_FUNC<MTYPE> _normFunc;
};

class Normalizer : public NormalizerInterface<float> {
public:
    Normalizer(size_t dim)
    : NormalizerInterface<float>(dim, NormalizeSquare) {
        #if defined(__aarch64__)
            if (dim % 16 == 0) {
                _normFunc = NormalizeSquare16AVX512;
            } else {
                _normFunc = NormalizeSquareAVX512;
            }
        #elif defined(USE_AVX512)
            if (AVX512Capable()) {
                if (dim % 16 == 0) {
                    _normFunc = NormalizeSquare16AVX512;
                } else {
                    _normFunc = NormalizeSquareAVX512;
                }
            } else if (AVXCapable()) {
                if (dim % 16 == 0) {
                    _normFunc = NormalizeSquare16AVX;
                } else if (dim % 8 == 0) {
                    _normFunc = NormalizeSquare8AVX;
                } else {
                    _normFunc = NormalizeSquareAVX;
                }
            }
        #elif defined(USE_AVX)
            if (AVXCapable()) {
                if (dim % 16 == 0) {
                    _normFunc = NormalizeSquare16AVX;
                } else if (dim % 8 == 0) {
                    _normFunc = NormalizeSquare8AVX;
                } else {
                    _normFunc = NormalizeSquareAVX;
                }
            }
        #elif defined(USE_SSE)
            if (dim % 16 == 0) {
                _normFunc = NormalizeSquare16SSE;
            } else if (dim % 4 == 0) {
                _normFunc = NormalizeSquare4SSE;
            } else {
                _normFunc = NormalizeSquareSSE;
            }
        #endif
    }

    ~Normalizer() = default;
};

} // namespace vector_index
} // namespace mongo