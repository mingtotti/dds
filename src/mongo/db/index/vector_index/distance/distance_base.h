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
#include "mongo/db/index/vector_index/util/scalar.h"

#include <limits>
#include <math.h>

namespace mongo {
namespace vector_index {

static inline float
_normScalarProductResultFix(float sum, float norm1, float norm2) {
    static const float eps = std::numeric_limits<float>::min() * 2;
    if (norm1 < eps || norm2 < eps) {
      // Issue #321, let's make computation scikitlearn-compatible,
      // We return 0 if at least one vector has nearly zero norm,
      // to be compatible with sklearn
      return 0;
    }
    /*
     * Sometimes due to rounding errors, we get values > 1 or < -1.
     * This throws off other functions that use scalar product, e.g., acos
     */
    return std::max<float>(-1.0, std::min<float>(1.0, sum / sqrt(norm1) / sqrt(norm2)));
}

// cosine similarity
static float
NormScalarProduct(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);
    float sum = 0;
    float norm1 = 0;
    float norm2 = 0;
    const float* pEnd = pVect1 + qty;
    while (pVect1 < pEnd) {
        sum += (*pVect1) * (*pVect2);
        norm1 += (*pVect1) * (*pVect1);
        norm2 += (*pVect2) * (*pVect2);
        ++pVect1;
        ++pVect2;
    }
    return _normScalarProductResultFix(sum, norm1, norm2);
}

static float
NormScalarProductI8(const void* p1, const void* p2, size_t qty) {
    const int8_t* pVect1 = static_cast<const int8_t*>(p1);
    const int8_t* pVect2 = static_cast<const int8_t*>(p2);
    int32_t sum = 0;
    int32_t norm1 = 0;
    int32_t norm2 = 0;
    const int8_t* pEnd = pVect1 + qty;
    while (pVect1 < pEnd) {
        sum += (int32_t)(*pVect1) * (*pVect2);
        norm1 += (int32_t)(*pVect1) * (*pVect1);
        norm2 += (int32_t)(*pVect2) * (*pVect2);
        ++pVect1;
        ++pVect2;
    }
    return _normScalarProductResultFix((float)sum, (float)norm1, (float)norm2);
}

static float
NormScalarProductSparse(const void* p1, const void* p2, size_t qty) {
    const SparseVectorDataFloat* pVect1 =
        reinterpret_cast<const SparseVectorDataFloat*>(p1);
    const SparseVectorDataFloat* pVect2 =
        reinterpret_cast<const SparseVectorDataFloat*>(p2);
    float sum = 0;
    float norm1 = 0;
    float norm2 = 0;
    uint32_t i1 = 0, i2 = 0;
    while (i1 < pVect1->nonZeroDim && i2 < pVect2->nonZeroDim) {
        if (pVect1->data[i1].index == pVect2->data[i2].index) {
            sum += pVect1->data[i1].value * pVect2->data[i2].value;
            norm1 += pVect1->data[i1].value * pVect1->data[i1].value;
            norm2 += pVect2->data[i2].value * pVect2->data[i2].value;
            ++i1;
            ++i2;
        } else if (pVect1->data[i1].index < pVect2->data[i2].index) {
            norm1 += pVect1->data[i1].value * pVect1->data[i1].value;
            ++i1;
        } else {
            norm2 += pVect2->data[i2].value * pVect2->data[i2].value;
            ++i2;
        }
    }
    while (i1 < pVect1->nonZeroDim) {
        norm1 += pVect1->data[i1].value * pVect1->data[i1].value;
        ++i1;
    }
    while (i2 < pVect2->nonZeroDim) {
        norm2 += pVect2->data[i2].value * pVect2->data[i2].value;
        ++i2;
    }
    return _normScalarProductResultFix(sum, norm1, norm2);
}

// inner product similarity

static float
InnerProduct(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);
    float res = 0;
    const float* pEnd = pVect1 + qty;
    while (pVect1 < pEnd) {
        res += (*pVect1) * (*pVect2);
        ++pVect1;
        ++pVect2;
    }
    return res;
}

static float
InnerProductI8(const void* p1, const void* p2, size_t qty) {
    const int8_t* pVect1 = static_cast<const int8_t*>(p1);
    const int8_t* pVect2 = static_cast<const int8_t*>(p2);
    int32_t res = 0;
    const int8_t* pEnd = pVect1 + qty;
    while (pVect1 < pEnd) {
        res += (int32_t)(*pVect1) * (*pVect2);
        ++pVect1;
        ++pVect2;
    }
    return (float)res;
}

static float
InnerProductSparse(const void* p1, const void* p2, size_t qty) {
    const SparseVectorDataFloat* pVect1 =
        reinterpret_cast<const SparseVectorDataFloat*>(p1);
    const SparseVectorDataFloat* pVect2 =
        reinterpret_cast<const SparseVectorDataFloat*>(p2);
    float res = 0;
    uint32_t i1 = 0, i2 = 0;
    while (i1 < pVect1->nonZeroDim && i2 < pVect2->nonZeroDim) {
        if (pVect1->data[i1].index == pVect2->data[i2].index) {
            res += pVect1->data[i1].value * pVect2->data[i2].value;
            ++i1;
            ++i2;
        } else if (pVect1->data[i1].index < pVect2->data[i2].index) {
            ++i1;
        } else {
            ++i2;
        }
    }
    return res;
}

// l2 similarity

static float
L2Square(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);
    float res = 0;
    const float* pEnd = pVect1 + qty;
    while (pVect1 < pEnd) {
        float t = *pVect1 - *pVect2;
        res += t * t;
        ++pVect1;
        ++pVect2;
    }
    return res;
}

static float
L2SquareI8(const void* p1, const void* p2, size_t qty) {
    const int8_t* pVect1 = static_cast<const int8_t*>(p1);
    const int8_t* pVect2 = static_cast<const int8_t*>(p2);
    int32_t res = 0;
    const int8_t* pEnd = pVect1 + qty;
    while (pVect1 < pEnd) {
        int32_t t = (int32_t)(*pVect1) - (*pVect2);
        res += t * t;
        ++pVect1;
        ++pVect2;
    }
    return (float)res;
}


static float
L2SquareSparse(const void* p1, const void* p2, size_t qty) {
    const SparseVectorDataFloat* pVect1 =
        reinterpret_cast<const SparseVectorDataFloat*>(p1);
    const SparseVectorDataFloat* pVect2 =
        reinterpret_cast<const SparseVectorDataFloat*>(p2);
    float res = 0;
    uint32_t i1 = 0, i2 = 0;
    while (i1 < pVect1->nonZeroDim && i2 < pVect2->nonZeroDim) {
        if (pVect1->data[i1].index == pVect2->data[i2].index) {
            float t = pVect1->data[i1].value - pVect2->data[i2].value;
            res += t * t;
            ++i1;
            ++i2;
        } else if (pVect1->data[i1].index < pVect2->data[i2].index) {
            res += pVect1->data[i1].value * pVect1->data[i1].value;
            ++i1;
        } else {
            res += pVect2->data[i2].value * pVect2->data[i2].value;
            ++i2;
        }
    }
    while (i1 < pVect1->nonZeroDim) {
        res += pVect1->data[i1].value * pVect1->data[i1].value;
        ++i1;
    }
    while (i2 < pVect2->nonZeroDim) {
        res += pVect2->data[i2].value * pVect2->data[i2].value;
        ++i2;
    }
    return res;
}

// normalization

static float
NormalizeSquare(const void* p, size_t qty) {
    const float* pVect = static_cast<const float*>(p);
    float res = 0;
    const float* pEnd = pVect + qty;
    while (pVect < pEnd) {
        res += (*pVect) * (*pVect);
        ++pVect;
    }
    return res;
}

static float
NormalizeSquareSparse(const void* p, size_t qty) {
    const SparseVectorDataFloat* pVect =
        reinterpret_cast<const SparseVectorDataFloat*>(p);
    float res = 0;
    for (uint32_t i = 0; i < pVect->nonZeroDim; ++i) {
        res += pVect->data[i].value * pVect->data[i].value;
    }
    return res;
}

} // namespace vector_index
} // namespace mongo