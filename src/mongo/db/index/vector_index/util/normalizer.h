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

namespace mongo {
namespace vector_index {

using NORM_FUNC = float(*)(const void*, size_t);

class Normalizer {
public:
    Normalizer(size_t dim, VectorHardwareSupport support = VectorHardwareSupport::kMax)
    : _dim(dim),
      _normFunc(NormalizeSquare) {
        if (0 == dim) {
            _normFunc = NormalizeSquareSparse;
        } else {
        #if defined(__aarch64__)
            if (support >= VectorHardwareSupport::kAVX512) {
                if (dim % 16 == 0) {
                    _normFunc = NormalizeSquare16AVX512;
                } else {
                    _normFunc = NormalizeSquareAVX512;
                }
            } else if (support >= VectorHardwareSupport::kSSE) {
                if (dim % 16 == 0) {
                    _normFunc = NormalizeSquare16SSE;
                } else if (dim % 4 == 0) {
                    _normFunc = NormalizeSquare4SSE;
                } else {
                    _normFunc = NormalizeSquareSSE;
                }
            }
        #elif defined(USE_AVX512)
            if (support >= VectorHardwareSupport::kAVX512) {
                if (dim % 16 == 0) {
                    _normFunc = NormalizeSquare16AVX512;
                } else {
                    _normFunc = NormalizeSquareAVX512;
                }
            } else if (support >= VectorHardwareSupport::kAVX) {
                if (dim % 16 == 0) {
                    _normFunc = NormalizeSquare16AVX;
                } else if (dim % 8 == 0) {
                    _normFunc = NormalizeSquare8AVX;
                } else {
                    _normFunc = NormalizeSquareAVX;
                }
            } else if (support >= VectorHardwareSupport::kSSE) {
                if (dim % 16 == 0) {
                    _normFunc = NormalizeSquare16SSE;
                } else if (dim % 4 == 0) {
                    _normFunc = NormalizeSquare4SSE;
                } else {
                    _normFunc = NormalizeSquareSSE;
                }
            }
        #elif defined(USE_AVX)
            if (support >= VectorHardwareSupport::kAVX) {
                if (dim % 16 == 0) {
                    _normFunc = NormalizeSquare16AVX;
                } else if (dim % 8 == 0) {
                    _normFunc = NormalizeSquare8AVX;
                } else {
                    _normFunc = NormalizeSquareAVX;
                }
            } else if (support >= VectorHardwareSupport::kSSE) {
                if (dim % 16 == 0) {
                    _normFunc = NormalizeSquare16SSE;
                } else if (dim % 4 == 0) {
                    _normFunc = NormalizeSquare4SSE;
                } else {
                    _normFunc = NormalizeSquareSSE;
                }
            }
        #elif defined(USE_SSE)
            if (support >= VectorHardwareSupport::kSSE) {
                if (dim % 16 == 0) {
                    _normFunc = NormalizeSquare16SSE;
                } else if (dim % 4 == 0) {
                    _normFunc = NormalizeSquare4SSE;
                } else {
                    _normFunc = NormalizeSquareSSE;
                }
            }
        #endif
        }
    }

    ~Normalizer() = default;

    void normalize(DenseVector& vector) {
        dassert(vector.getType() == ScalarType::kFloat);
        dassert(vector.getDim() == _dim);
        _normalizeDenseVector(static_cast<float*>(vector.getRawData()));
    }

    void normalize(SparseVector& vector) {
        dassert(vector.getType() == ScalarType::kFloat);
        dassert(_dim == 0);
        if (vector.getNonZeroDim() > 0) {
            _normalizeSparseVector(vector.getRawData());
        }
    }

    bool isSparse() const {
        return 0 == _dim;
    }

    void resize(size_t dim) {
        dassert(dim > 0);
        if (dim > 0 && _dim > 0) {
            _dim = dim;
        }
    }

protected:
    void _normalizeDenseVector(float* vect) {
        static const float eps = std::numeric_limits<float>::min() * 2;
        float normSqr = _normFunc(vect, _dim);
        if (normSqr > 0.0 && std::abs(1.0f - normSqr) > eps) {
            float norm = std::sqrt(normSqr);
            for (size_t i = 0; i < _dim; i++) {
                vect[i] = vect[i] / norm;
            }
        }
    }

    void _normalizeSparseVector(void *vect) {
        static const float eps = std::numeric_limits<float>::min() * 2;
        float normSqr = _normFunc(vect, 0);
        if (normSqr > 0.0 && std::abs(1.0f - normSqr) > eps) {
            float norm = std::sqrt(normSqr);
            SparseVectorDataFloat* pVectData =
                reinterpret_cast<SparseVectorDataFloat*>(vect);
            for (uint32_t i = 0; i < pVectData->nonZeroDim; i++) {
                pVectData->data[i].value /= norm;
            }
        }
    }

protected:
    size_t _dim;
    NORM_FUNC _normFunc;
};

} // namespace vector_index
} // namespace mongo