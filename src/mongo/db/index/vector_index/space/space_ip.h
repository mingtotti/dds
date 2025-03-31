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

#include "mongo/db/index/vector_index/space/space_interface.h"

namespace mongo {
namespace vector_index {

class InnerProductSpaceInterface : public SpaceFuncInterface {
public:
    InnerProductSpaceInterface(ScalarType type, size_t dim, DIST_FUNC simFunc)
    : SpaceFuncInterface(type, dim, simFunc) {
    }

    virtual ~InnerProductSpaceInterface() = default;

    virtual VectorSimilarityEnum getSimilarity() const override {
        return VectorSimilarityEnum::DOT_PRODUCT;
    }

    virtual inline float toScore(float dist) override {
        return (2.0 - dist) / 2.0;
    }

    virtual inline float fixup(float dist) override {
        return 1.0 - dist;
    }

    virtual inline bool needDequantize() const override {
        return true;
    }
};

class InnerProductSpace : public InnerProductSpaceInterface {
public:
    InnerProductSpace(size_t dim, VectorHardwareSupport support = VectorHardwareSupport::kMax)
    : InnerProductSpaceInterface(ScalarType::kFloat, dim, _getSimFunc(dim, support)) {
    }

    virtual ~InnerProductSpace() = default;

protected:
    virtual DIST_FUNC _getSimFunc(size_t dim, VectorHardwareSupport support) const override {
        DIST_FUNC simFunc = InnerProduct;
        #if defined(__aarch64__)
            if (support >= VectorHardwareSupport::kAVX512) {
                if (dim % 16 == 0) {
                    simFunc = InnerProduct16AVX512;
                } else {
                    simFunc = InnerProductAVX512;
                }
            } else if (support >= VectorHardwareSupport::kSSE) {
                if (dim % 16 == 0) {
                    simFunc = InnerProduct16SSE;
                } else if (dim % 4 == 0) {
                    simFunc = InnerProduct4SSE;
                } else {
                    simFunc = InnerProductSSE;
                }
            }
        #elif defined(USE_AVX512)
            if (support >= VectorHardwareSupport::kAVX512) {
                if (dim % 16 == 0) {
                    simFunc = InnerProduct16AVX512;
                } else {
                    simFunc = InnerProductAVX512;
                }
            } else if (support >= VectorHardwareSupport::kAVX) {
                if (dim % 16 == 0) {
                    simFunc = InnerProduct16AVX;
                } else if (dim % 8 == 0) {
                    simFunc = InnerProduct8AVX;
                } else {
                    simFunc = InnerProductAVX;
                }
            } else if (support >= VectorHardwareSupport::kSSE) {
                if (dim % 16 == 0) {
                    simFunc = InnerProduct16SSE;
                } else if (dim % 4 == 0) {
                    simFunc = InnerProduct4SSE;
                } else {
                    simFunc = InnerProductSSE;
                }
            }
        #elif defined(USE_AVX)
            if (support >= VectorHardwareSupport::kAVX) {
                if (dim % 16 == 0) {
                    simFunc = InnerProduct16AVX;
                } else if (dim % 8 == 0) {
                    simFunc = InnerProduct8AVX;
                } else {
                    simFunc = InnerProductAVX;
                }
            } else if (support >= VectorHardwareSupport::kSSE) {
                if (dim % 16 == 0) {
                    simFunc = InnerProduct16SSE;
                } else if (dim % 4 == 0) {
                    simFunc = InnerProduct4SSE;
                } else {
                    simFunc = InnerProductSSE;
                }
            }
        #elif defined(USE_SSE)
            if (support >= VectorHardwareSupport::kSSE) {
                if (dim % 16 == 0) {
                    simFunc = InnerProduct16SSE;
                } else if (dim % 4 == 0) {
                    simFunc = InnerProduct4SSE;
                } else {
                    simFunc = InnerProductSSE;
                }
            }
        #endif
        return simFunc;
    }
};

class InnerProductSpaceI8 : public InnerProductSpaceInterface {
public:
    InnerProductSpaceI8(size_t dim, VectorHardwareSupport support = VectorHardwareSupport::kMax)
    : InnerProductSpaceInterface(ScalarType::kInt8, dim, _getSimFunc(dim, support)) {
    }

    virtual ~InnerProductSpaceI8() = default;

protected:
    virtual DIST_FUNC _getSimFunc(size_t dim, VectorHardwareSupport support) const override {
        DIST_FUNC simFunc = InnerProductI8;
        #if defined(USE_SSE)
            if (support >= VectorHardwareSupport::kSSE) {
                if (dim % 16 == 0) {
                    simFunc = InnerProduct16I8SSE;
                } else {
                    simFunc = InnerProductI8SSE;
                }
            }
        #endif
        return simFunc;
    }
};

class InnerProductSpaceSparse : public InnerProductSpaceInterface {
public:
    InnerProductSpaceSparse()
    : InnerProductSpaceInterface(ScalarType::kFloat, 0, _getSimFunc(0, VectorHardwareSupport::kMax)) {
    }

    virtual ~InnerProductSpaceSparse() = default;

protected:
    virtual DIST_FUNC _getSimFunc(size_t dim, VectorHardwareSupport support) const override {
        return InnerProductSparse;
    }
};

} // namespace vector_index
} // namespace mongo
