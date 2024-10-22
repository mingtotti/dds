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

#if defined (USE_SSE)

static inline __m128
_maskedReadSSE(int d, const float* x) {
    float PORTABLE_ALIGN16 buf[4];
    memset(buf, 0, 4 * sizeof(float));
    memcpy(buf, x, d * sizeof(float));
    return _mm_load_ps(buf);
}

static inline float
_mergeResultSSE(__m128& result) {
    float PORTABLE_ALIGN16 tmpRes[4];
    _mm_store_ps(tmpRes, result);
    return tmpRes[0] + tmpRes[1] + tmpRes[2] + tmpRes[3];
}

static inline __m128i
_maskedReadI8SSE(int d, const int8_t* x) {
    int8_t PORTABLE_ALIGN16 buf[16];
    memset(buf, 0, 16 * sizeof(int8_t));
    memcpy(buf, x, d * sizeof(int8_t));
    return _mm_load_si128((__m128i*)buf);
}

static inline int32_t
_mergeResultI8SSE(__m128i& result) {
    int32_t PORTABLE_ALIGN16 tmpRes[4];
    _mm_store_si128((__m128i*)tmpRes, result);
    return tmpRes[0] + tmpRes[1] + tmpRes[2] + tmpRes[3];
}

static inline void
_multiplyAndAddI8SSE(__m128i& v1, __m128i& v2, __m128i& result) {
    __m128i v1l = _mm_cvtepi8_epi16(v1);
    __m128i v2l = _mm_cvtepi8_epi16(v2);
    __m128i mulll = _mm_mullo_epi16(v1l, v2l);
    __m128i mullh = _mm_mulhi_epi16(v1l, v2l);
    __m128i res1 = _mm_unpacklo_epi16(mulll, mullh);
    __m128i res2 = _mm_unpackhi_epi16(mulll, mullh);
    __m128i v1h = _mm_cvtepi8_epi16(_mm_srli_si128(v1, 8));
    __m128i v2h = _mm_cvtepi8_epi16(_mm_srli_si128(v2, 8));
    __m128i mulhl = _mm_mullo_epi16(v1h, v2h);
    __m128i mulhh = _mm_mulhi_epi16(v1h, v2h);
    __m128i res3 = _mm_unpacklo_epi16(mulhl, mulhh);
    __m128i res4 = _mm_unpackhi_epi16(mulhl, mulhh);
    result = _mm_add_epi32(result, res1);
    result = _mm_add_epi32(result, res2);
    result = _mm_add_epi32(result, res3);
    result = _mm_add_epi32(result, res4);
}

static inline void
_l2SquareAndAddI8SSE(__m128i& v1, __m128i& v2, __m128i& result) {
    __m128i v1l = _mm_cvtepi8_epi16(v1);
    __m128i v2l = _mm_cvtepi8_epi16(v2);
    __m128i diffl = _mm_sub_epi16(v1l, v2l);
    __m128i mulll = _mm_mullo_epi16(diffl, diffl);
    __m128i mullh = _mm_mulhi_epi16(diffl, diffl);
    __m128i res1 = _mm_unpacklo_epi16(mulll, mullh);
    __m128i res2 = _mm_unpackhi_epi16(mulll, mullh);
    __m128i v1h = _mm_cvtepi8_epi16(_mm_srli_si128(v1, 8));
    __m128i v2h = _mm_cvtepi8_epi16(_mm_srli_si128(v2, 8));
    __m128i diffh = _mm_sub_epi16(v1h, v2h);
    __m128i mulhl = _mm_mullo_epi16(diffh, diffh);
    __m128i mulhh = _mm_mulhi_epi16(diffh, diffh);
    __m128i res3 = _mm_unpacklo_epi16(mulhl, mulhh);
    __m128i res4 = _mm_unpackhi_epi16(mulhl, mulhh);
    result = _mm_add_epi32(result, res1);
    result = _mm_add_epi32(result, res2);
    result = _mm_add_epi32(result, res3);
    result = _mm_add_epi32(result, res4);
}

// cosine similarity

static inline float
_normScalarProductResultSSE(
    __m128& sumProd,
    __m128& sumSquare1,
    __m128& sumSquare2
) {
    float sum = _mergeResultSSE(sumProd);
    float norm1 = _mergeResultSSE(sumSquare1);
    float norm2 = _mergeResultSSE(sumSquare2);
    return _normScalarProductResultFix(sum, norm1, norm2);
}

static inline void
_normScalarProduct16SSE(
    const float*& pVect1,
    const float*& pVect2,
    size_t qty,
    __m128 &sumProd,
    __m128 &sumSquare1,
    __m128 &sumSquare2
) {
    const float* pEnd = pVect1 + qty;
    __m128 v1, v2;
    while (pVect1 < pEnd) {
        v1 = _mm_loadu_ps(pVect1);
        pVect1 += 4;
        v2 = _mm_loadu_ps(pVect2);
        pVect2 += 4;
        sumProd = _mm_add_ps(sumProd, _mm_mul_ps(v1, v2));
        sumSquare1 = _mm_add_ps(sumSquare1, _mm_mul_ps(v1, v1));
        sumSquare2 = _mm_add_ps(sumSquare2, _mm_mul_ps(v2, v2));

        v1 = _mm_loadu_ps(pVect1);
        pVect1 += 4;
        v2 = _mm_loadu_ps(pVect2);
        pVect2 += 4;
        sumProd = _mm_add_ps(sumProd, _mm_mul_ps(v1, v2));
        sumSquare1 = _mm_add_ps(sumSquare1, _mm_mul_ps(v1, v1));
        sumSquare2 = _mm_add_ps(sumSquare2, _mm_mul_ps(v2, v2));

        v1 = _mm_loadu_ps(pVect1);
        pVect1 += 4;
        v2 = _mm_loadu_ps(pVect2);
        pVect2 += 4;
        sumProd = _mm_add_ps(sumProd, _mm_mul_ps(v1, v2));
        sumSquare1 = _mm_add_ps(sumSquare1, _mm_mul_ps(v1, v1));
        sumSquare2 = _mm_add_ps(sumSquare2, _mm_mul_ps(v2, v2));

        v1 = _mm_loadu_ps(pVect1);
        pVect1 += 4;
        v2 = _mm_loadu_ps(pVect2);
        pVect2 += 4;
        sumProd = _mm_add_ps(sumProd, _mm_mul_ps(v1, v2));
        sumSquare1 = _mm_add_ps(sumSquare1, _mm_mul_ps(v1, v1));
        sumSquare2 = _mm_add_ps(sumSquare2, _mm_mul_ps(v2, v2));
    }
}

static inline void
_normScalarProduct4SSE(
    const float*& pVect1,
    const float*& pVect2,
    size_t qty,
    __m128& sumProd,
    __m128& sumSquare1,
    __m128& sumSquare2
) {
    const float* pEnd = pVect1 + qty;
    __m128 v1, v2;
    while (pVect1 < pEnd) {
        v1 = _mm_loadu_ps(pVect1);
        pVect1 += 4;
        v2 = _mm_loadu_ps(pVect2);
        pVect2 += 4;
        sumProd = _mm_add_ps(sumProd, _mm_mul_ps(v1, v2));
        sumSquare1 = _mm_add_ps(sumSquare1, _mm_mul_ps(v1, v1));
        sumSquare2 = _mm_add_ps(sumSquare2, _mm_mul_ps(v2, v2));
    }
}

static float
NormScalarProduct16SSE(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);
    __m128 sumProd = _mm_set1_ps(0);
    __m128 sumSquare1 = sumProd;
    __m128 sumSquare2 = sumProd;
    _normScalarProduct16SSE(pVect1, pVect2, qty, sumProd, sumSquare1, sumSquare2);
    return _normScalarProductResultSSE(sumProd, sumSquare1, sumSquare2);
}

static float
NormScalarProduct4SSE(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);
    __m128 sumProd = _mm_set1_ps(0);
    __m128 sumSquare1 = sumProd;
    __m128 sumSquare2 = sumProd;
    if (qty >= 16) {
        _normScalarProduct16SSE(pVect1, pVect2, qty & ~0xF, sumProd, sumSquare1, sumSquare2);
    }
    _normScalarProduct4SSE(pVect1, pVect2, qty & 0xF, sumProd, sumSquare1, sumSquare2);
    return _normScalarProductResultSSE(sumProd, sumSquare1, sumSquare2);
}

static float
NormScalarProductSSE(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);
    __m128 sumProd = _mm_set1_ps(0);
    __m128 sumSquare1 = sumProd;
    __m128 sumSquare2 = sumProd;

    if (qty >= 16) {
        _normScalarProduct16SSE(pVect1, pVect2, qty & ~0xF, sumProd, sumSquare1, sumSquare2);
    }

    size_t remain4 = qty & 0xF;
    if (remain4 >= 4) {
        _normScalarProduct4SSE(pVect1, pVect2, remain4 & ~0x3, sumProd, sumSquare1, sumSquare2);
    }

    size_t remain = qty & 0x3;
    __m128 v1 = _maskedReadSSE(remain, pVect1);
    __m128 v2 = _maskedReadSSE(remain, pVect2);
    sumProd = _mm_add_ps(sumProd, _mm_mul_ps(v1, v2));
    sumSquare1 = _mm_add_ps(sumSquare1, _mm_mul_ps(v1, v1));
    sumSquare2 = _mm_add_ps(sumSquare2, _mm_mul_ps(v2, v2));

    return _normScalarProductResultSSE(sumProd, sumSquare1, sumSquare2);
}

static inline void
_normScalarProduct16I8SSE(
    const int8_t*& pVect1,
    const int8_t*& pVect2,
    size_t qty,
    __m128i& sumProd,
    __m128i& sumSquare1,
    __m128i& sumSquare2
) {
    const int8_t* pEnd = pVect1 + qty;
    __m128i v1, v2;
    while (pVect1 < pEnd) {
        v1 = _mm_loadu_si128((const __m128i*)pVect1);
        pVect1 += 16;
        v2 = _mm_loadu_si128((const __m128i*)pVect2);
        pVect2 += 16;
        _multiplyAndAddI8SSE(v1, v2, sumProd);
        _multiplyAndAddI8SSE(v1, v1, sumSquare1);
        _multiplyAndAddI8SSE(v2, v2, sumSquare2);
    }
}

static float
NormScalarProduct16I8SSE(const void* p1, const void* p2, size_t qty) {
    const int8_t* pVect1 = static_cast<const int8_t*>(p1);
    const int8_t* pVect2 = static_cast<const int8_t*>(p2);
    __m128i sumProd = _mm_set1_epi8(0);
    __m128i sumSquare1 = sumProd;
    __m128i sumSquare2 = sumProd;
    _normScalarProduct16I8SSE(pVect1, pVect2, qty, sumProd, sumSquare1, sumSquare2);
    return _normScalarProductResultFix(
        (float)_mergeResultI8SSE(sumProd),
        (float)_mergeResultI8SSE(sumSquare1),
        (float)_mergeResultI8SSE(sumSquare2)
    );
}

static float
NormScalarProductI8SSE(const void* p1, const void* p2, size_t qty) {
    const int8_t* pVect1 = static_cast<const int8_t*>(p1);
    const int8_t* pVect2 = static_cast<const int8_t*>(p2);
    __m128i sumProd = _mm_set1_epi8(0);
    __m128i sumSquare1 = sumProd;
    __m128i sumSquare2 = sumProd;

    if (qty >= 16) {
        _normScalarProduct16I8SSE(pVect1, pVect2, qty & ~0xF, sumProd, sumSquare1, sumSquare2);
    }

    size_t remain = qty & 0xF;
    __m128i v1 = _maskedReadI8SSE(remain, pVect1);
    __m128i v2 = _maskedReadI8SSE(remain, pVect2);
    _multiplyAndAddI8SSE(v1, v2, sumProd);
    _multiplyAndAddI8SSE(v1, v1, sumSquare1);
    _multiplyAndAddI8SSE(v2, v2, sumSquare2);

    return _normScalarProductResultFix(
        (float)_mergeResultI8SSE(sumProd),
        (float)_mergeResultI8SSE(sumSquare1),
        (float)_mergeResultI8SSE(sumSquare2)
    );
}

// inner product similarity

static inline void
_innerProduct16SSE(
    const float*& pVect1,
    const float*& pVect2,
    size_t qty,
    __m128& sumProd
) {
    const float* pEnd = pVect1 + qty;
    __m128 v1, v2;
    while (pVect1 < pEnd) {
        v1 = _mm_loadu_ps(pVect1);
        pVect1 += 4;
        v2 = _mm_loadu_ps(pVect2);
        pVect2 += 4;
        sumProd = _mm_add_ps(sumProd, _mm_mul_ps(v1, v2));

        v1 = _mm_loadu_ps(pVect1);
        pVect1 += 4;
        v2 = _mm_loadu_ps(pVect2);
        pVect2 += 4;
        sumProd = _mm_add_ps(sumProd, _mm_mul_ps(v1, v2));

        v1 = _mm_loadu_ps(pVect1);
        pVect1 += 4;
        v2 = _mm_loadu_ps(pVect2);
        pVect2 += 4;
        sumProd = _mm_add_ps(sumProd, _mm_mul_ps(v1, v2));

        v1 = _mm_loadu_ps(pVect1);
        pVect1 += 4;
        v2 = _mm_loadu_ps(pVect2);
        pVect2 += 4;
        sumProd = _mm_add_ps(sumProd, _mm_mul_ps(v1, v2));
    }
}

static inline void
_innerProduct4SSE(
    const float*& pVect1,
    const float*& pVect2,
    size_t qty,
    __m128& sumProd
) {
    const float* pEnd = pVect1 + qty;
    __m128 v1, v2;
    while (pVect1 < pEnd) {
        v1 = _mm_loadu_ps(pVect1);
        pVect1 += 4;
        v2 = _mm_loadu_ps(pVect2);
        pVect2 += 4;
        sumProd = _mm_add_ps(sumProd, _mm_mul_ps(v1, v2));
    }
}

static float
InnerProduct16SSE(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);
    __m128 sumProd = _mm_set1_ps(0);
    _innerProduct16SSE(pVect1, pVect2, qty, sumProd);
    return _mergeResultSSE(sumProd);
}

static float
InnerProduct4SSE(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);
    __m128 sumProd = _mm_set1_ps(0);
    if (qty >= 16) {
        _innerProduct16SSE(pVect1, pVect2, qty & ~0xF, sumProd);
    }
    _innerProduct4SSE(pVect1, pVect2, qty & 0xF, sumProd);
    return _mergeResultSSE(sumProd);
}

static float
InnerProductSSE(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);

    __m128 sumProd = _mm_set1_ps(0);

    if (qty >= 16) {
        _innerProduct16SSE(pVect1, pVect2, qty & ~0xF, sumProd);
    }

    size_t remain4 = qty & 0xF;
    if (remain4 >= 4) {
        _innerProduct4SSE(pVect1, pVect2, remain4 & ~0x3, sumProd);
    }

    size_t remain = qty & 0x3;
    __m128 v1, v2;
    v1 = _maskedReadSSE(remain, pVect1);
    v2 = _maskedReadSSE(remain, pVect2);
    sumProd = _mm_add_ps(sumProd, _mm_mul_ps(v1, v2));

    return _mergeResultSSE(sumProd);
}

static inline void
_innerProduct16I8SSE(
    const int8_t*& pVect1,
    const int8_t*& pVect2,
    size_t qty,
    __m128i& sumProd
) {
    const int8_t* pEnd = pVect1 + qty;
    __m128i v1, v2;
    while (pVect1 < pEnd) {
        v1 = _mm_loadu_si128((const __m128i*)pVect1);
        pVect1 += 16;
        v2 = _mm_loadu_si128((const __m128i*)pVect2);
        pVect2 += 16;
        _multiplyAndAddI8SSE(v1, v2, sumProd);
    }
}

static float
InnerProduct16I8SSE(const void* p1, const void* p2, size_t qty) {
    const int8_t* pVect1 = static_cast<const int8_t*>(p1);
    const int8_t* pVect2 = static_cast<const int8_t*>(p2);
    __m128i sumProd = _mm_set1_epi8(0);
    _innerProduct16I8SSE(pVect1, pVect2, qty, sumProd);
    return (float)_mergeResultI8SSE(sumProd);
}

static float
InnerProductI8SSE(const void* p1, const void* p2, size_t qty) {
    const int8_t* pVect1 = static_cast<const int8_t*>(p1);
    const int8_t* pVect2 = static_cast<const int8_t*>(p2);

    __m128i sumProd = _mm_set1_epi8(0);

    if (qty >= 16) {
        _innerProduct16I8SSE(pVect1, pVect2, qty & ~0xF, sumProd);
    }

    size_t remain = qty & 0xF;
    __m128i v1 = _maskedReadI8SSE(remain, pVect1);
    __m128i v2 = _maskedReadI8SSE(remain, pVect2);
    _multiplyAndAddI8SSE(v1, v2, sumProd);

    return (float)_mergeResultI8SSE(sumProd);
}

// l2 similarity

static inline void
_l2Square16SSE(
    const float*& pVect1,
    const float*& pVect2,
    size_t qty,
    __m128& sum
) {
    const float* pEnd = pVect1 + qty;
    __m128 diff, v1, v2;
    while (pVect1 < pEnd) {
        v1 = _mm_loadu_ps(pVect1);
        pVect1 += 4;
        v2 = _mm_loadu_ps(pVect2);
        pVect2 += 4;
        diff = _mm_sub_ps(v1, v2);
        sum = _mm_add_ps(sum, _mm_mul_ps(diff, diff));

        v1 = _mm_loadu_ps(pVect1);
        pVect1 += 4;
        v2 = _mm_loadu_ps(pVect2);
        pVect2 += 4;
        diff = _mm_sub_ps(v1, v2);
        sum = _mm_add_ps(sum, _mm_mul_ps(diff, diff));

        v1 = _mm_loadu_ps(pVect1);
        pVect1 += 4;
        v2 = _mm_loadu_ps(pVect2);
        pVect2 += 4;
        diff = _mm_sub_ps(v1, v2);
        sum = _mm_add_ps(sum, _mm_mul_ps(diff, diff));

        v1 = _mm_loadu_ps(pVect1);
        pVect1 += 4;
        v2 = _mm_loadu_ps(pVect2);
        pVect2 += 4;
        diff = _mm_sub_ps(v1, v2);
        sum = _mm_add_ps(sum, _mm_mul_ps(diff, diff));
    }
}

static inline void
_l2Square4SSE(
    const float*& pVect1,
    const float*& pVect2,
    size_t qty,
    __m128& sum
) {
    const float* pEnd = pVect1 + qty;
    __m128 diff, v1, v2;
    while (pVect1 < pEnd) {
        v1 = _mm_loadu_ps(pVect1);
        pVect1 += 4;
        v2 = _mm_loadu_ps(pVect2);
        pVect2 += 4;
        diff = _mm_sub_ps(v1, v2);
        sum = _mm_add_ps(sum, _mm_mul_ps(diff, diff));
    }
}

static float
L2Square16SSE(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);
    __m128 sum = _mm_set1_ps(0);
    _l2Square16SSE(pVect1, pVect2, qty, sum);
    return _mergeResultSSE(sum);
}

static float
L2Square4SSE(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);
    __m128 sum = _mm_set1_ps(0);
    if (qty >= 16) {
        _l2Square16SSE(pVect1, pVect2, qty & ~0xF, sum);
    }
    _l2Square4SSE(pVect1, pVect2, qty & 0xF, sum);
    return _mergeResultSSE(sum);
}

static float
L2SquareSSE(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);

    __m128 sum = _mm_set1_ps(0);

    if (qty >= 16) {
        _l2Square16SSE(pVect1, pVect2, qty & ~0xF, sum);
    }

    size_t remain4 = qty & 0xF;
    if (remain4 >= 4) {
        _l2Square4SSE(pVect1, pVect2, remain4 & ~0x3, sum);
    }

    size_t remain = qty & 0x3;
    __m128 diff, v1, v2;
    v1 = _maskedReadSSE(remain, pVect1);
    v2 = _maskedReadSSE(remain, pVect2);
    diff = _mm_sub_ps(v1, v2);
    sum = _mm_add_ps(sum, _mm_mul_ps(diff, diff));

    return _mergeResultSSE(sum);
}

static inline void
_l2Squire16I8SSE(
    const int8_t*& pVect1,
    const int8_t*& pVect2,
    size_t qty,
    __m128i& sum
) {
    const int8_t* pEnd = pVect1 + qty;
    __m128i v1, v2;
    while (pVect1 < pEnd) {
        v1 = _mm_loadu_si128((const __m128i*)pVect1);
        pVect1 += 16;
        v2 = _mm_loadu_si128((const __m128i*)pVect2);
        pVect2 += 16;
        _l2SquareAndAddI8SSE(v1, v2, sum);
    }
}

static float
L2Square16I8SSE(const void* p1, const void* p2, size_t qty) {
    const int8_t* pVect1 = static_cast<const int8_t*>(p1);
    const int8_t* pVect2 = static_cast<const int8_t*>(p2);
    __m128i sum = _mm_set1_epi8(0);
    _l2Squire16I8SSE(pVect1, pVect2, qty, sum);
    return (float)_mergeResultI8SSE(sum);
}

static float
L2SquareI8SSE(const void* p1, const void* p2, size_t qty) {
    const int8_t* pVect1 = static_cast<const int8_t*>(p1);
    const int8_t* pVect2 = static_cast<const int8_t*>(p2);

    __m128i sum = _mm_set1_epi8(0);

    if (qty >= 16) {
        _l2Squire16I8SSE(pVect1, pVect2, qty & ~0xF, sum);
    }

    size_t remain = qty & 0xF;
    __m128i v1 = _maskedReadI8SSE(remain, pVect1);
    __m128i v2 = _maskedReadI8SSE(remain, pVect2);
    _l2SquareAndAddI8SSE(v1, v2, sum);

    return (float)_mergeResultI8SSE(sum);
}

// normalization

static inline void
_normalizeSquare16SSE(
    const float*& pVect,
    size_t qty,
    __m128& sumProd
) {
    const float* pEnd = pVect + qty;
    __m128 v;
    while (pVect < pEnd) {
        v = _mm_loadu_ps(pVect);
        pVect += 4;
        sumProd = _mm_add_ps(sumProd, _mm_mul_ps(v, v));

        v = _mm_loadu_ps(pVect);
        pVect += 4;
        sumProd = _mm_add_ps(sumProd, _mm_mul_ps(v, v));

        v = _mm_loadu_ps(pVect);
        pVect += 4;
        sumProd = _mm_add_ps(sumProd, _mm_mul_ps(v, v));

        v = _mm_loadu_ps(pVect);
        pVect += 4;
        sumProd = _mm_add_ps(sumProd, _mm_mul_ps(v, v));
    }
}

static inline void
_normalizeSquare4SSE(
    const float*& pVect,
    size_t qty,
    __m128& sumProd
) {
    const float* pEnd = pVect + qty;
    __m128 v;
    while (pVect < pEnd) {
        v = _mm_loadu_ps(pVect);
        pVect += 4;
        sumProd = _mm_add_ps(sumProd, _mm_mul_ps(v, v));
    }
}

static float
NormalizeSquare16SSE(const void* p, size_t qty) {
    const float* pVect = static_cast<const float*>(p);
    __m128 sumProd = _mm_set1_ps(0);
    _normalizeSquare16SSE(pVect, qty, sumProd);
    return _mergeResultSSE(sumProd);
}

static float
NormalizeSquare4SSE(const void* p, size_t qty) {
    const float* pVect = static_cast<const float*>(p);
    __m128 sumProd = _mm_set1_ps(0);
    if (qty >= 16) {
        _normalizeSquare16SSE(pVect, qty & ~0xF, sumProd);
    }
    _normalizeSquare4SSE(pVect, qty & 0xF, sumProd);
    return _mergeResultSSE(sumProd);
}

static float
NormalizeSquareSSE(const void* p, size_t qty) {
    const float* pVect = static_cast<const float*>(p);

    __m128 sumProd = _mm_set1_ps(0);

    if (qty >= 16) {
        _normalizeSquare16SSE(pVect, qty & ~0xF, sumProd);
    }

    size_t remain4 = qty & 0xF;
    if (remain4 >= 4) {
        _normalizeSquare4SSE(pVect, remain4 & ~0x3, sumProd);
    }

    size_t remain = qty & 0x3;
    __m128 v;
    v = _maskedReadSSE(remain, pVect);
    sumProd = _mm_add_ps(sumProd, _mm_mul_ps(v, v));

    return _mergeResultSSE(sumProd);
}

#endif

} // namespace vector_index
} // namespace mongo