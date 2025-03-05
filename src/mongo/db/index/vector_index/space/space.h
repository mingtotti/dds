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

#include "mongo/db/index/vector_index/space/space_cos.h"
#include "mongo/db/index/vector_index/space/space_ip.h"
#include "mongo/db/index/vector_index/space/space_l2.h"

namespace mongo {
namespace vector_index {

class SpaceFactory {
public:
    static std::unique_ptr<vector_index::SpaceInterface>
    createSpaceF32(
        VectorSimilarityEnum similarity,
        size_t dimemsion,
        VectorHardwareSupport support
    ) {
        std::unique_ptr<vector_index::SpaceInterface> space;
        switch (similarity) {
        case VectorSimilarityEnum::EUCLIDEAN:
            space = std::make_unique<vector_index::L2SquareSpace>(dimemsion, support);
            break;
        case VectorSimilarityEnum::COSINE:
            space = std::make_unique<vector_index::CosineSpace>(dimemsion, support);
            break;
        case VectorSimilarityEnum::DOT_PRODUCT:
            space = std::make_unique<vector_index::InnerProductSpace>(dimemsion, support);
            break;
        default:
            uassert(ErrorCodes::InternalError, "unknown similarity function", false);
            break;
        }
        uassert(ErrorCodes::InternalError, "failed to create similarity space", space);
        return space;
    }

    static std::unique_ptr<vector_index::SpaceInterface>
    createSpaceI8(
        VectorSimilarityEnum similarity,
        size_t dimemsion,
        VectorHardwareSupport support
    ) {
        std::unique_ptr<vector_index::SpaceInterface> space;
        switch (similarity) {
        case VectorSimilarityEnum::EUCLIDEAN:
            space = std::make_unique<vector_index::L2SquareSpaceI8>(dimemsion, support);
            break;
        case VectorSimilarityEnum::COSINE:
            space = std::make_unique<vector_index::CosineSpaceI8>(dimemsion, support);
            break;
        case VectorSimilarityEnum::DOT_PRODUCT:
            space = std::make_unique<vector_index::InnerProductSpaceI8>(dimemsion, support);
            break;
        default:
            uassert(ErrorCodes::InternalError, "unknown similarity function", false);
            break;
        }
        uassert(ErrorCodes::InternalError, "failed to create similarity space", space);
        return space;
    }

    static std::unique_ptr<vector_index::SpaceInterface>
    createSpace(
        ScalarType type,
        VectorSimilarityEnum similarity,
        size_t dimemsion,
        VectorHardwareSupport support
    ) {
        switch (type) {
            case ScalarType::kInt8:
                return createSpaceI8(similarity, dimemsion, support);
                break;
            case ScalarType::kFloat:
                return createSpaceF32(similarity, dimemsion, support);
                break;
            default:
                uassert(ErrorCodes::InternalError, "unsupported quantized type", false);
                break;
        }
        return nullptr;
    }

    static std::unique_ptr<vector_index::SpaceInterface>
    createSpaceSparse(
        VectorSimilarityEnum similarity
    ) {
        std::unique_ptr<vector_index::SpaceInterface> space;
        switch (similarity) {
        case VectorSimilarityEnum::EUCLIDEAN:
            space = std::make_unique<vector_index::L2SquareSpaceSparse>();
            break;
        case VectorSimilarityEnum::COSINE:
            space = std::make_unique<vector_index::CosineSpaceSparse>();
            break;
        case VectorSimilarityEnum::DOT_PRODUCT:
            space = std::make_unique<vector_index::InnerProductSpaceSparse>();
            break;
        default:
            uassert(ErrorCodes::InternalError, "unknown similarity function", false);
            break;
        }
        return space;
    }

};

} // namespace vector_index
} // namespace mongo