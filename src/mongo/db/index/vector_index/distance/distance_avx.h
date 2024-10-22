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

#if defined (USE_AVX)

static inline __m256
_maskedReadAVX(int d, const float* x) {
    float PORTABLE_ALIGN32 buf[8];
    memset(buf, 0, 8 * sizeof(float));
    memcpy(buf, x, d * sizeof(float));
    return _mm256_load_ps(buf);
}

static inline float
_mergeResultAVX(__m256& result) {
    float PORTABLE_ALIGN32 tmpRes[8];
    _mm256_store_ps(tmpRes, result);
    return tmpRes[0] + tmpRes[1] + tmpRes[2] + tmpRes[3] +
           tmpRes[4] + tmpRes[5] + tmpRes[6] + tmpRes[7];
}

// cosine similarity

static inline float
_normScalarProductResultAVX(
    __m256& sumProd,
    __m256& sumSquare1,
    __m256& sumSquare2
) {
    float sum = _mergeResultAVX(sumProd);
    float norm1 = _mergeResultAVX(sumSquare1);
    float norm2 = _mergeResultAVX(sumSquare2);
    return _normScalarProductResultFix(sum, norm1, norm2);
}

static inline void
_normScalarProduct16AVX(
    const float*& pVect1,
    const float*& pVect2,
    size_t qty,
    __m256& sumProd,
    __m256& sumSquare1,
    __m256& sumSquare2
) {
    const float* pEnd = pVect1 + qty;
    __m256 v1, v2;
    while (pVect1 < pEnd) {
        v1 = _mm256_loadu_ps(pVect1);
        pVect1 += 8;
        v2 = _mm256_loadu_ps(pVect2);
        pVect2 += 8;
        sumProd = _mm256_add_ps(sumProd, _mm256_mul_ps(v1, v2));
        sumSquare1 = _mm256_add_ps(sumSquare1, _mm256_mul_ps(v1, v1));
        sumSquare2 = _mm256_add_ps(sumSquare2, _mm256_mul_ps(v2, v2));

        v1 = _mm256_loadu_ps(pVect1);
        pVect1 += 8;
        v2 = _mm256_loadu_ps(pVect2);
        pVect2 += 8;
        sumProd = _mm256_add_ps(sumProd, _mm256_mul_ps(v1, v2));
        sumSquare1 = _mm256_add_ps(sumSquare1, _mm256_mul_ps(v1, v1));
        sumSquare2 = _mm256_add_ps(sumSquare2, _mm256_mul_ps(v2, v2));
    }
}

static inline void
_normScalarProduct8AVX(
    const float*& pVect1,
    const float*& pVect2,
    size_t qty,
    __m256& sumProd,
    __m256& sumSquare1,
    __m256& sumSquare2
) {
    const float* pEnd = pVect1 + qty;
    __m256 v1, v2;
    while (pVect1 < pEnd) {
        v1 = _mm256_loadu_ps(pVect1);
        pVect1 += 8;
        v2 = _mm256_loadu_ps(pVect2);
        pVect2 += 8;
        sumProd = _mm256_add_ps(sumProd, _mm256_mul_ps(v1, v2));
        sumSquare1 = _mm256_add_ps(sumSquare1, _mm256_mul_ps(v1, v1));
        sumSquare2 = _mm256_add_ps(sumSquare2, _mm256_mul_ps(v2, v2));
    }
}

static float
NormScalarProduct16AVX(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);
    __m256 sumProd = _mm256_set1_ps(0);
    __m256 sumSquare1 = sumProd;
    __m256 sumSquare2 = sumProd;
    _normScalarProduct16AVX(pVect1, pVect2, qty, sumProd, sumSquare1, sumSquare2);
    return _normScalarProductResultAVX(sumProd, sumSquare1, sumSquare2);
}

static float
NormScalarProduct8AVX(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);
    __m256 sumProd = _mm256_set1_ps(0);
    __m256 sumSquare1 = sumProd;
    __m256 sumSquare2 = sumProd;
    if (qty >= 16) {
        _normScalarProduct16AVX(pVect1, pVect2, qty & ~0xF, sumProd, sumSquare1, sumSquare2);
    }
    _normScalarProduct8AVX(pVect1, pVect2, qty & 0xF, sumProd, sumSquare1, sumSquare2);
    return _normScalarProductResultAVX(sumProd, sumSquare1, sumSquare2);
}

static float
NormScalarProductAVX(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);

    __m256 sumProd = _mm256_set1_ps(0);
    __m256 sumSquare1 = sumProd;
    __m256 sumSquare2 = sumProd;

    if (qty >= 16) {
        _normScalarProduct16AVX(pVect1, pVect2, qty & ~0xF, sumProd, sumSquare1, sumSquare2);
    }

    size_t remain8 = qty & 0xF;
    if (remain8 >= 8) {
        _normScalarProduct8AVX(pVect1, pVect2, remain8 & ~0x7, sumProd, sumSquare1, sumSquare2);
    }

    size_t remain = qty & 0x7;
    __m256 v1 = _maskedReadAVX(remain, pVect1);
    __m256 v2 = _maskedReadAVX(remain, pVect2);
    sumProd = _mm256_add_ps(sumProd, _mm256_mul_ps(v1, v2));
    sumSquare1 = _mm256_add_ps(sumSquare1, _mm256_mul_ps(v1, v1));
    sumSquare2 = _mm256_add_ps(sumSquare2, _mm256_mul_ps(v2, v2));

    return _normScalarProductResultAVX(sumProd, sumSquare1, sumSquare2);
}

// inner product similarity

static inline void
_innerProduct16AVX(
    const float*& pVect1,
    const float*& pVect2,
    size_t qty,
    __m256& sumProd
) {
    const float* pEnd = pVect1 + qty;
    __m256 v1, v2;
    while (pVect1 < pEnd) {
        v1 = _mm256_loadu_ps(pVect1);
        pVect1 += 8;
        v2 = _mm256_loadu_ps(pVect2);
        pVect2 += 8;
        sumProd = _mm256_add_ps(sumProd, _mm256_mul_ps(v1, v2));

        v1 = _mm256_loadu_ps(pVect1);
        pVect1 += 8;
        v2 = _mm256_loadu_ps(pVect2);
        pVect2 += 8;
        sumProd = _mm256_add_ps(sumProd, _mm256_mul_ps(v1, v2));
    }
}

static inline void
_innerProduct8AVX(
    const float*& pVect1,
    const float*& pVect2,
    size_t qty,
    __m256& sumProd
) {
    const float* pEnd = pVect1 + qty;
    __m256 v1, v2;
    while (pVect1 < pEnd) {
        v1 = _mm256_loadu_ps(pVect1);
        pVect1 += 8;
        v2 = _mm256_loadu_ps(pVect2);
        pVect2 += 8;
        sumProd = _mm256_add_ps(sumProd, _mm256_mul_ps(v1, v2));
    }
}

static float
InnerProduct16AVX(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);
    __m256 sumProd = _mm256_set1_ps(0);
    _innerProduct16AVX(pVect1, pVect2, qty, sumProd);
    return _mergeResultAVX(sumProd);
}

static float
InnerProduct8AVX(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);
    __m256 sumProd = _mm256_set1_ps(0);
    if (qty >= 16) {
        _innerProduct16AVX(pVect1, pVect2, qty & ~0xF, sumProd);
    }
    _innerProduct8AVX(pVect1, pVect2, qty & 0xF, sumProd);
    return _mergeResultAVX(sumProd);
}

static float
InnerProductAVX(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);

    __m256 sumProd = _mm256_set1_ps(0);

    if (qty >= 16) {
        _innerProduct16AVX(pVect1, pVect2, qty & ~0xF, sumProd);
    }

    size_t remain8 = qty & 0xF;
    if (remain8 >= 8) {
        _innerProduct8AVX(pVect1, pVect2, remain8 & ~0x7, sumProd);
    }

    size_t remain = qty & 0x7;
    __m256 v1 = _maskedReadAVX(remain, pVect1);
    __m256 v2 = _maskedReadAVX(remain, pVect2);
    sumProd = _mm256_add_ps(sumProd, _mm256_mul_ps(v1, v2));

    return _mergeResultAVX(sumProd);
}

// l2 similarity

static inline void
_l2Square16AVX(
    const float*& pVect1,
    const float*& pVect2,
    size_t qty,
    __m256& sum
) {
    const float* pEnd = pVect1 + qty;
    __m256 diff, v1, v2;
    while (pVect1 < pEnd) {
        v1 = _mm256_loadu_ps(pVect1);
        pVect1 += 8;
        v2 = _mm256_loadu_ps(pVect2);
        pVect2 += 8;
        diff = _mm256_sub_ps(v1, v2);
        sum = _mm256_add_ps(sum, _mm256_mul_ps(diff, diff));

        v1 = _mm256_loadu_ps(pVect1);
        pVect1 += 8;
        v2 = _mm256_loadu_ps(pVect2);
        pVect2 += 8;
        diff = _mm256_sub_ps(v1, v2);
        sum = _mm256_add_ps(sum, _mm256_mul_ps(diff, diff));
    }
}

static inline void
_l2Square8AVX(
    const float*& pVect1,
    const float*& pVect2,
    size_t qty,
    __m256& sum
) {
    const float* pEnd = pVect1 + qty;
    __m256 diff, v1, v2;
    while (pVect1 < pEnd) {
        v1 = _mm256_loadu_ps(pVect1);
        pVect1 += 8;
        v2 = _mm256_loadu_ps(pVect2);
        pVect2 += 8;
        diff = _mm256_sub_ps(v1, v2);
        sum = _mm256_add_ps(sum, _mm256_mul_ps(diff, diff));
    }
}

static float
L2Square16AVX(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);
    __m256 sum = _mm256_set1_ps(0);
    _l2Square16AVX(pVect1, pVect2, qty, sum);
    return _mergeResultAVX(sum);
}

static float
L2Square8AVX(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);
    __m256 sum = _mm256_set1_ps(0);
    if (qty >= 16) {
        _l2Square16AVX(pVect1, pVect2, qty & ~0xF, sum);
    }
    _l2Square8AVX(pVect1, pVect2, qty & 0xF, sum);
    return _mergeResultAVX(sum);
}

static float
L2SquareAVX(const void* p1, const void* p2, size_t qty) {
    const float* pVect1 = static_cast<const float*>(p1);
    const float* pVect2 = static_cast<const float*>(p2);

    __m256 sum = _mm256_set1_ps(0);

    if (qty >= 16) {
        _l2Square16AVX(pVect1, pVect2, qty & ~0xF, sum);
    }

    size_t remain8 = qty & 0xF;
    if (remain8 >= 8) {
        _l2Square8AVX(pVect1, pVect2, remain8 & ~0x7, sum);
    }

    size_t remain = qty & 0x7;
    __m256 v1 = _maskedReadAVX(remain, pVect1);
    __m256 v2 = _maskedReadAVX(remain, pVect2);
    __m256 diff = _mm256_sub_ps(v1, v2);
    sum = _mm256_add_ps(sum, _mm256_mul_ps(diff, diff));

    return _mergeResultAVX(sum);
}

// normalization

static inline void
_normalizeSquare16AVX(
    const float*& pVect,
    size_t qty,
    __m256& sumProd
) {
    const float* pEnd = pVect + qty;
    __m256 v;
    while (pVect < pEnd) {
        v = _mm256_loadu_ps(pVect);
        pVect += 8;
        sumProd = _mm256_add_ps(sumProd, _mm256_mul_ps(v, v));

        v = _mm256_loadu_ps(pVect);
        pVect += 8;
        sumProd = _mm256_add_ps(sumProd, _mm256_mul_ps(v, v));
    }
}

static inline void
_normalizeSquare8AVX(
    const float*& pVect,
    size_t qty,
    __m256& sumProd
) {
    const float* pEnd = pVect + qty;
    __m256 v;
    while (pVect < pEnd) {
        v = _mm256_loadu_ps(pVect);
        pVect += 8;
        sumProd = _mm256_add_ps(sumProd, _mm256_mul_ps(v, v));
    }
}

static float
NormalizeSquare16AVX(const void* p, size_t qty) {
    const float* pVect = static_cast<const float*>(p);
    __m256 sumProd = _mm256_set1_ps(0);
    _normalizeSquare16AVX(pVect, qty, sumProd);
    return _mergeResultAVX(sumProd);
}

static float
NormalizeSquare8AVX(const void* p, size_t qty) {
    const float* pVect = static_cast<const float*>(p);
    __m256 sumProd = _mm256_set1_ps(0);
    if (qty >= 16) {
        _normalizeSquare16AVX(pVect, qty & ~0xF, sumProd);
    }
    _normalizeSquare8AVX(pVect, qty & 0xF, sumProd);
    return _mergeResultAVX(sumProd);
}

static float
NormalizeSquareAVX(const void* p, size_t qty) {
    const float* pVect = static_cast<const float*>(p);
    __m256 sumProd = _mm256_set1_ps(0);

    if (qty >= 16) {
        _normalizeSquare16AVX(pVect, qty & ~0xF, sumProd);
    }

    size_t remain8 = qty & 0xF;
    if (remain8 >= 8) {
        _normalizeSquare8AVX(pVect, remain8 & ~0x7, sumProd);
    }

    size_t remain = qty & 0x7;
    __m256 v = _maskedReadAVX(remain, pVect);
    sumProd = _mm256_add_ps(sumProd, _mm256_mul_ps(v, v));

    return _mergeResultAVX(sumProd);
}

#endif

} // namespace vector_index
} // namespace mongo