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

#ifndef NO_MANUAL_VECTORIZATION
#if (defined(__SSE__) || _M_IX86_FP > 0 || defined(_M_AMD64) || defined(_M_X64) || defined(__aarch64__))
#if defined(__aarch64__)
#define USE_AVX512
#define USE_SSE
#else
#define USE_SSE
#ifdef __AVX__
#define USE_AVX
#ifdef __AVX512F__
#define USE_AVX512
#endif
#endif
#endif
#endif
#endif

#if defined(USE_AVX) || defined(USE_SSE) || defined(USE_AVX512)
#ifdef _MSC_VER
#include <intrin.h>
#include <stdexcept>
static void cpuid(int32_t out[4], int32_t eax, int32_t ecx) {
    __cpuidex(out, eax, ecx);
}
static __int64 xgetbv(unsigned int x) {
    return _xgetbv(x);
}

#if defined(USE_AVX512)
#include <immintrin.h>
#endif

#define DETECT_AVX

#elif defined(__aarch64__)
#include "mongo/db/index/vector_index/neon/avx2neon.h"
#else
#include <x86intrin.h>
#include <cpuid.h>
#include <cstdint>
static void cpuid(int32_t cpuInfo[4], int32_t eax, int32_t ecx) {
    __cpuid_count(eax, ecx, cpuInfo[0], cpuInfo[1], cpuInfo[2], cpuInfo[3]);
}
static uint64_t xgetbv(unsigned int index) {
    uint32_t eax, edx;
    __asm__ __volatile__("xgetbv" : "=a"(eax), "=d"(edx) : "c"(index));
    return ((uint64_t)edx << 32) | eax;
}

#if defined(USE_AVX512)
#include <immintrin.h>
#endif

#define DETECT_AVX

#endif

#if defined(__GNUC__)
#define PORTABLE_ALIGN16 __attribute__((aligned(16)))
#define PORTABLE_ALIGN32 __attribute__((aligned(32)))
#define PORTABLE_ALIGN64 __attribute__((aligned(64)))
#else
#define PORTABLE_ALIGN16 __declspec(align(16))
#define PORTABLE_ALIGN32 __declspec(align(32))
#define PORTABLE_ALIGN64 __declspec(align(64))
#endif

#if defined (DETECT_AVX)

// Adapted from https://github.com/Mysticial/FeatureDetector
#define _XCR_XFEATURE_ENABLED_MASK  0

static bool AVXCapable() {
#if defined (DISABLE_AVX)
    return false;
#else
    int cpuInfo[4];

    // CPU support
    cpuid(cpuInfo, 0, 0);
    int nIds = cpuInfo[0];

    bool HW_AVX = false;
    if (nIds >= 0x00000001) {
        cpuid(cpuInfo, 0x00000001, 0);
        HW_AVX = (cpuInfo[2] & ((int)1 << 28)) != 0;
    }

    // OS support
    cpuid(cpuInfo, 1, 0);

    bool osUsesXSAVE_XRSTORE = (cpuInfo[2] & (1 << 27)) != 0;
    bool cpuAVXSuport = (cpuInfo[2] & (1 << 28)) != 0;

    bool avxSupported = false;
    if (osUsesXSAVE_XRSTORE && cpuAVXSuport) {
        uint64_t xcrFeatureMask = xgetbv(_XCR_XFEATURE_ENABLED_MASK);
        avxSupported = (xcrFeatureMask & 0x6) == 0x6;
    }
    return HW_AVX && avxSupported;
#endif
}

static bool AVX512Capable() {
    if (!AVXCapable()) return false;

    int cpuInfo[4];

    // CPU support
    cpuid(cpuInfo, 0, 0);
    int nIds = cpuInfo[0];

    bool HW_AVX512F = false;
    if (nIds >= 0x00000007) {  //  AVX512 Foundation
        cpuid(cpuInfo, 0x00000007, 0);
        HW_AVX512F = (cpuInfo[1] & ((int)1 << 16)) != 0;
    }

    // OS support
    cpuid(cpuInfo, 1, 0);

    bool osUsesXSAVE_XRSTORE = (cpuInfo[2] & (1 << 27)) != 0;
    bool cpuAVXSuport = (cpuInfo[2] & (1 << 28)) != 0;

    bool avx512Supported = false;
    if (osUsesXSAVE_XRSTORE && cpuAVXSuport) {
        uint64_t xcrFeatureMask = xgetbv(_XCR_XFEATURE_ENABLED_MASK);
        avx512Supported = (xcrFeatureMask & 0xe6) == 0xe6;
    }
    return HW_AVX512F && avx512Supported;
}

#endif

#endif

namespace mongo {
namespace vector_index {

enum class VectorHardwareSupport {
    kNone = 0,
    kSSE = 1,
    kAVX = 2,
    kAVX512 = 3,
    kMax = 4
};

static VectorHardwareSupport getVectorHardwareSupport(VectorHardwareSupport expected) {
#if defined(__aarch64__)
    if (expected >= VectorHardwareSupport::kAVX512) {
        return VectorHardwareSupport::kAVX512;
    } else if (expected >= VectorHardwareSupport::kSSE) {
        return VectorHardwareSupport::kSSE;
    } else {
        return VectorHardwareSupport::kNone;
    }
#elif defined(USE_AVX512)
    if (AVX512Capable() && expected >= VectorHardwareSupport::kAVX512) {
        return VectorHardwareSupport::kAVX512;
    } else if (AVXCapable() && expected >= VectorHardwareSupport::kAVX) {
        return VectorHardwareSupport::kAVX;
    } else if (expected >= VectorHardwareSupport::kSSE) {
        return VectorHardwareSupport::kSSE;
    } else {
        return VectorHardwareSupport::kNone;
    }
#elif defined(USE_AVX)
    if (AVXCapable() && expected >= VectorHardwareSupport::kAVX) {
        return VectorHardwareSupport::kAVX;
    } else if (expected >= VectorHardwareSupport::kSSE) {
        return VectorHardwareSupport::kSSE;
    } else {
        return VectorHardwareSupport::kNone;
    }
#elif defined(USE_SSE)
    if (expected >= VectorHardwareSupport::kSSE) {
        return VectorHardwareSupport::kSSE;
    } else {
        return VectorHardwareSupport::kNone;
    }
#else
    return VectorHardwareSupport::kNone;
#endif
}

} // namespace vector_index
} // namespace mongo