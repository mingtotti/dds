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
#include "mongo/db/index/vector_index/distance/distance_base.h"

#include <cstring>
#include <limits>
#include <math.h>

namespace mongo {
namespace vector_index {

#if defined (USE_AVX512)

static inline __m512
_maskedReadAVX512(int d, const float* x) {
    float PORTABLE_ALIGN64 buf[16];
    memset(buf, 0, 16 * sizeof(float));
    memcpy(buf, x, d * sizeof(float));
    return _mm512_load_ps(buf);
}

static inline float
_mergeResultAVX512(__m512& result) {
#if defined(__aarch64__)
    float PORTABLE_ALIGN64 tmpRes[16];
    _mm512_store_ps(tmpRes, result);
    return tmpRes[0] + tmpRes[1] + tmpRes[2] + tmpRes[3] +
           tmpRes[4] + tmpRes[5] + tmpRes[6] + tmpRes[7] +
           tmpRes[8] + tmpRes[9] + tmpRes[10] + tmpRes[11] +
           tmpRes[12] + tmpRes[13] + tmpRes[14] + tmpRes[15];
#else
    return _mm512_reduce_add_ps(result);
#endif
}

// cosine similarity

static inline float
_normScalarProductResultAVX512(
    __m512& sumProd,
    __m512& sumSquare1,
    __m512& sumSquare2
) {
    float sum = _mergeResultAVX512(sumProd);
    float norm1 = _mergeResultAVX512(sumSquare1);
    float norm2 = _mergeResultAVX512(sumSquare2);
    return _normScalarProductResultFix(sum, norm1, norm2);
}

static inline void
_normScalarProduct16AVX512(
    const float*& pVect1,
    const float*& pVect2,
    size_t qty,
    __m512& sumProd,
    __m512& sumSquare1,
    __m512& sumSquare2
) {
    const float* pEnd = pVect1 + qty;
    __m512 v1, v2;
    while (pVect1 < pEnd) {
        v1 = _mm512_loadu_ps(pVect1);
        pVect1 += 16;
        v2 = _mm512_loadu_ps(pVect2);
        pVect2 += 16;
        sumProd = _mm512_add_ps(sumProd, _mm512_mul_ps(v1, v2));
        sumSquare1 = _mm512_add_ps(sumSquare1, _mm512_mul_ps(v1, v1));
        sumSquare2 = _mm512_add_ps(sumSquare2, _mm512_mul_ps(v2, v2));
    }
}

static float
NormScalarProduct16AVX512(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);
    __m512 sumProd = _mm512_set1_ps(0);
    __m512 sumSquare1 = sumProd;
    __m512 sumSquare2 = sumProd;
    _normScalarProduct16AVX512(pVect1, pVect2, qty, sumProd, sumSquare1, sumSquare2);
    return _normScalarProductResultAVX512(sumProd, sumSquare1, sumSquare2);
}

static float
NormScalarProductAVX512(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);

    __m512 sumProd = _mm512_set1_ps(0);
    __m512 sumSquare1 = sumProd;
    __m512 sumSquare2 = sumProd;

    if (qty >= 16) {
        _normScalarProduct16AVX512(pVect1, pVect2, qty & ~0xF, sumProd, sumSquare1, sumSquare2);
    }

    size_t remain = qty & 0xF;
    __m512 v1 = _maskedReadAVX512(remain, pVect1);
    __m512 v2 = _maskedReadAVX512(remain, pVect2);
    sumProd = _mm512_add_ps(sumProd, _mm512_mul_ps(v1, v2));
    sumSquare1 = _mm512_add_ps(sumSquare1, _mm512_mul_ps(v1, v1));
    sumSquare2 = _mm512_add_ps(sumSquare2, _mm512_mul_ps(v2, v2));

    return _normScalarProductResultAVX512(sumProd, sumSquare1, sumSquare2);
}

// inner product similarity

static inline void
_innerProduct16AVX512(
    const float*& pVect1,
    const float*& pVect2,
    size_t qty,
    __m512& sumProd
) {
    const float* pEnd = pVect1 + qty;
    __m512 v1, v2;
    while (pVect1 < pEnd) {
        v1 = _mm512_loadu_ps(pVect1);
        pVect1 += 16;
        v2 = _mm512_loadu_ps(pVect2);
        pVect2 += 16;
        sumProd = _mm512_add_ps(sumProd, _mm512_mul_ps(v1, v2));
    }
}

static float
InnerProduct16AVX512(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);
    __m512 sumProd = _mm512_set1_ps(0);
    _innerProduct16AVX512(pVect1, pVect2, qty, sumProd);
    return _mergeResultAVX512(sumProd);
}

static float
InnerProductAVX512(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);

    __m512 sumProd = _mm512_set1_ps(0);

    if (qty >= 16) {
        _innerProduct16AVX512(pVect1, pVect2, qty & ~0xF, sumProd);
    }

    size_t remain = qty & 0xF;
    __m512 v1 = _maskedReadAVX512(remain, pVect1);
    __m512 v2 = _maskedReadAVX512(remain, pVect2);
    sumProd = _mm512_add_ps(sumProd, _mm512_mul_ps(v1, v2));

    return _mergeResultAVX512(sumProd);
}

// l2 similarity

static inline void
_l2Square16AVX512(
    const float*& pVect1,
    const float*& pVect2,
    size_t qty,
    __m512& sum
) {
    const float* pEnd = pVect1 + qty;
    __m512 diff, v1, v2;
    while (pVect1 < pEnd) {
        v1 = _mm512_loadu_ps(pVect1);
        pVect1 += 16;
        v2 = _mm512_loadu_ps(pVect2);
        pVect2 += 16;
        diff = _mm512_sub_ps(v1, v2);
        sum = _mm512_add_ps(sum, _mm512_mul_ps(diff, diff));
    }
}

static float
L2Square16AVX512(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);
    __m512 sum = _mm512_set1_ps(0);
    _l2Square16AVX512(pVect1, pVect2, qty, sum);
    return _mergeResultAVX512(sum);
}

static float
L2SquareAVX512(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);

    __m512 sum = _mm512_set1_ps(0);

    if (qty >= 16) {
        _l2Square16AVX512(pVect1, pVect2, qty & ~0xF, sum);
    }

    size_t remain = qty & 0xF;
    __m512 v1 = _maskedReadAVX512(remain, pVect1);
    __m512 v2 = _maskedReadAVX512(remain, pVect2);
    __m512 diff = _mm512_sub_ps(v1, v2);
    sum = _mm512_add_ps(sum, _mm512_mul_ps(diff, diff));

    return _mergeResultAVX512(sum);
}

// normalization

static inline void
_normalizeSquare16AVX512(
    const float*& pVect,
    size_t qty,
    __m512& sumProd
) {
    const float* pEnd = pVect + qty;
    __m512 v;
    while (pVect < pEnd) {
        v = _mm512_loadu_ps(pVect);
        pVect += 16;
        sumProd = _mm512_add_ps(sumProd, _mm512_mul_ps(v, v));
    }
}

static float
NormalizeSquare16AVX512(const void* p, size_t qty) {
    const float* pVect = static_cast<const float*>(p);
    __m512 sumProd = _mm512_set1_ps(0);
    _normalizeSquare16AVX512(pVect, qty, sumProd);
    return _mergeResultAVX512(sumProd);
}

static float
NormalizeSquareAVX512(const void* p, size_t qty) {
    const float* pVect = static_cast<const float*>(p);

    __m512 sumProd = _mm512_set1_ps(0);

    if (qty >= 16) {
        _normalizeSquare16AVX512(pVect, qty & ~0xF, sumProd);
    }

    size_t remain = qty & 0xF;
    __m512 v = _maskedReadAVX512(remain, pVect);
    sumProd = _mm512_add_ps(sumProd, _mm512_mul_ps(v, v));

    return _mergeResultAVX512(sumProd);
}

#endif

} // namespace vector_index
} // namespace mongo