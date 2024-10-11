/**
 *    Copyright (C) 2024-present MongoDB, Inc.
 *
 *    This program is free software: you can redistribute it and/or modify
 *    it under the terms of the Server Side Public License, version 1,
 *    as published by MongoDB, Inc.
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

#include "mongo/db/index/vector_index_interface.h"

#include "mongo/db/index/vector_index_gen.h"
#include "mongo/db/index/vector_index/space/space_cos.h"
#include "mongo/db/index/vector_index/space/space_ip.h"
#include "mongo/db/index/vector_index/space/space_l2.h"
#include "mongo/db/index/vector_index/quantizer/quantizer_none.h"
#include "mongo/db/index/vector_index/quantizer/quantizer_sq.h"


namespace mongo {

vector_index::VectorHardwareSupport gExpectedVectorHardwareSupport{
    vector_index::VectorHardwareSupport::kMax
};

void
InternalVectorHaredwareSupportServerParameter::append(
    OperationContext*,
    BSONObjBuilder& builder,
    const std::string& name
) {
    switch (gExpectedVectorHardwareSupport) {
        case vector_index::VectorHardwareSupport::kMin:
            builder.append(name, "min");
            break;
        case vector_index::VectorHardwareSupport::kSSE:
            builder.append(name, "sse");
            break;
        case vector_index::VectorHardwareSupport::kAVX:
            builder.append(name, "avx");
            break;
        case vector_index::VectorHardwareSupport::kAVX512:
            builder.append(name, "avx512");
            break;
        default:
            builder.append(name, "max");
            break;
    }
}

Status
InternalVectorHaredwareSupportServerParameter::setFromString(
    const std::string& valueStr
) {
    vector_index::VectorHardwareSupport expect = vector_index::VectorHardwareSupport::kMax;
    if (valueStr == "min") {
        expect = vector_index::VectorHardwareSupport::kMin;
    } else if (valueStr == "sse") {
        expect = vector_index::VectorHardwareSupport::kSSE;
    } else if (valueStr == "avx") {
        expect = vector_index::VectorHardwareSupport::kAVX;
    } else if (valueStr == "avx512") {
        expect = vector_index::VectorHardwareSupport::kAVX512;
    }
    gExpectedVectorHardwareSupport = vector_index::getVectorHardwareSupport(expect);
    return Status::OK();
}

VectorIndexInterface::VectorIndexInterface(const IndexCatalogEntry* entry,
                                           const VectorSearchDefinition& definition)
: _entry(entry), _definition(definition) {
    VectorSimilarityEnum similarity = _definition.getSimilarity();
    size_t dimemsions = _definition.getNumDimensions();
    // create normalizer
    if (_definition.getNormalize().get_value_or(false)) {
        _normalizer = std::make_unique<vector_index::Normalizer>(dimemsions);
        uassert(ErrorCodes::InternalError, "failed to create normalizer", _normalizer);
    }
    // create space
    _space = _createSpace(similarity, dimemsions);
    uassert(ErrorCodes::InternalError, "failed to create similarity space", _space);
    // create quantizer
    if (_definition.getType() == VectorIndexTypeEnum::HNSW_SQ8) {
        auto space = _createSpaceI8(similarity, dimemsions);
        _quantizer = std::make_unique<vector_index::QuantizerSQ8<float>>(_space.get(), std::move(space));
    } else {
        _quantizer = std::make_unique<vector_index::QuantizerNone<float>>(_space.get());
    }
    uassert(ErrorCodes::InternalError, "failed to create vector quantizer", _quantizer);
}

std::unique_ptr<vector_index::SpaceInterface<float>>
VectorIndexInterface::_createSpace(VectorSimilarityEnum similarity,
                                   size_t dimemsion) {
    std::unique_ptr<vector_index::SpaceInterface<float>> space;
    switch (similarity) {
    case VectorSimilarityEnum::EUCLIDEAN:
        space = std::make_unique<vector_index::L2SquareSpace>(dimemsion, gExpectedVectorHardwareSupport);
        break;
    case VectorSimilarityEnum::COSINE:
        space = std::make_unique<vector_index::CosineSpace>(dimemsion, gExpectedVectorHardwareSupport);
        break;
    case VectorSimilarityEnum::DOT_PRODUCT:
        space = std::make_unique<vector_index::InnerProductSpace>(dimemsion, gExpectedVectorHardwareSupport);
        break;
    default:
        uassert(ErrorCodes::InternalError, "unknown similarity function", false);
        break;
    }
    uassert(ErrorCodes::InternalError, "failed to create similarity space", space);
    return space;
}

std::unique_ptr<vector_index::SpaceInterface<int8_t>>
VectorIndexInterface::_createSpaceI8(VectorSimilarityEnum similarity,
                                     size_t dimemsion) {
    std::unique_ptr<vector_index::SpaceInterface<int8_t>> space;
    switch (similarity) {
    case VectorSimilarityEnum::EUCLIDEAN:
        space = std::make_unique<vector_index::L2SquareSpaceI8>(dimemsion, gExpectedVectorHardwareSupport);
        break;
    case VectorSimilarityEnum::COSINE:
        space = std::make_unique<vector_index::CosineSpaceI8>(dimemsion, gExpectedVectorHardwareSupport);
        break;
    case VectorSimilarityEnum::DOT_PRODUCT:
        space = std::make_unique<vector_index::InnerProductSpaceI8>(dimemsion, gExpectedVectorHardwareSupport);
        break;
    default:
        uassert(ErrorCodes::InternalError, "unknown similarity function", false);
        break;
    }
    uassert(ErrorCodes::InternalError, "failed to create similarity space", space);
    return space;
}

}  // namespace mongo
