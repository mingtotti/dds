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

#define MONGO_LOGV2_DEFAULT_COMPONENT ::mongo::logv2::LogComponent::kVectorIndex

#include "mongo/db/index/vector_index_interface.h"

#include "mongo/db/catalog/collection.h"
#include "mongo/db/index/vector_index_gen.h"
#include "mongo/db/index/vector_index/space/space.h"
#include "mongo/db/index/vector_index/quantizer/quantizer_sq.h"
#include "mongo/db/index/vector_index/quantizer/quantizer_pq.h"
#include "mongo/logv2/log.h"

namespace mongo {

namespace {
    static const size_t kDefaultDimensionsInSegment = 16;
}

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
        case vector_index::VectorHardwareSupport::kNone:
            builder.append(name, "none");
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
    if (valueStr == "none") {
        expect = vector_index::VectorHardwareSupport::kNone;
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

const std::string VectorIndexInterface::kVectorIndexField = "vector_index";
const std::string VectorIndexInterface::kQuantizerField = "quantizer";

VectorIndexInterface::VectorIndexInterface(const IndexCatalogEntry* entry,
                                           const VectorSearchDefinition& definition)
: _entry(entry),
  _descriptor(entry->descriptor()),
  _definition(definition) {
    // key path
    auto keyPattern = _descriptor->keyPattern();
    _keyPath = keyPattern.firstElementFieldName();
    // parameters
    VectorSimilarityEnum similarity = _definition.getSimilarity();
    size_t dimensions = _definition.getNumDimensions();
    // create normalizer
    if (_definition.getNormalize().get_value_or(false)) {
        _normalizer =
            std::make_unique<vector_index::Normalizer>(
                dimensions,
                gExpectedVectorHardwareSupport
            );
        uassert(ErrorCodes::InternalError, "failed to create normalizer", _normalizer);
    }
    // create quantizer
    switch (_definition.getType()) {
        case VectorIndexTypeEnum::HNSW_SQ8:
        case VectorIndexTypeEnum::IVF_SQ8: {
            _quantizer = std::make_unique<vector_index::QuantizerSQ8>(dimensions);
            uassert(ErrorCodes::InternalError, "Failed to create vector quantizer", _quantizer);
            break;
        }
        case VectorIndexTypeEnum::HNSW_PQ8:
        case VectorIndexTypeEnum::IVF_PQ8: {
            PQOptions options;
            if (_definition.getPqOptions()) {
                options = _definition.getPqOptions().get();
            }
            size_t segments =
                (dimensions > kDefaultDimensionsInSegment) ?
                (dimensions / kDefaultDimensionsInSegment) :
                (1);
            if (options.getSegments()) {
                segments = options.getSegments().get();
                invariant(segments > 0);
                if (segments > dimensions) {
                    segments = dimensions;
                }
            }
            _quantizer = std::make_unique<vector_index::QuantizerPQ8>(
                similarity,
                dimensions,
                segments,
                _definition.getType() == VectorIndexTypeEnum::HNSW_PQ8,
                gExpectedVectorHardwareSupport
            );
            uassert(ErrorCodes::InternalError, "Failed to create vector quantizer", _quantizer);
            break;
        }
        default: {
            break;
        }
    }
    // create space
    if (_quantizer && !_space) {
        _space = _quantizer->createSpace(
            similarity,
            gExpectedVectorHardwareSupport
        );
    } else {
        _space = vector_index::SpaceFactory::createSpaceF32(
            similarity,
            dimensions,
            gExpectedVectorHardwareSupport
        );
    }
    uassert(ErrorCodes::InternalError, "Failed to create similarity space", _space);
}

Status VectorIndexInterface::loadMetadata(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface>& interface
) {
    _metadataReady = false;
    std::map<std::string, std::any> quantizerInfo;
    auto res = _loadMetadataImpl(opCtx, interface, quantizerInfo);
    if (!res.isOK()) {
        return res;
    }
    if (_quantizer) {
        res = _quantizer->loadMetadata(opCtx, interface, quantizerInfo);
        if (!res.isOK()) {
            return res;
        }
    }
    _metadataReady = true;
    return Status::OK();
}

void VectorIndexInterface::truncate(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    {
        WriteUnitOfWork wunit(opCtx);
        interface->truncateAll(opCtx).ignore();
        wunit.commit();
    }
    _truncateImpl(opCtx, interface);
    if (_quantizer) {
        _quantizer->reset();
    }
    _metadataReady = false;
}

Status VectorIndexInterface::prepareAsEmpty(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface>& interface,
    const CollectionPtr& collection
) {
    _metadataReady = false;
    if (_quantizer) {
        auto res = _quantizer->initAsEmpty(
            *this,
            collection,
            opCtx
        );
        if (!res.isOK()) {
            return res;
        }
    }
    auto res = _prepareAsEmptyImpl(opCtx, interface, collection);
    if (!res.isOK()) {
        return res;
    }
    res = _saveMetadata(opCtx, interface, collection);
    if (!res.isOK()) {
        return res;
    }
    _metadataReady = true;
    return Status::OK();
}

Status VectorIndexInterface::prepareRebuild(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface>& interface,
    const CollectionPtr& collection
) {
    _metadataReady = false;
    if (_quantizer) {
        size_t trainSize = 0;
        if (VectorIndexTypeEnum::HNSW_PQ8 == _definition.getType() ||
            VectorIndexTypeEnum::IVF_PQ8 == _definition.getType()) {
            if (_definition.getPqOptions()) {
                trainSize = _definition.getPqOptions()->getTrainSize();
            }
        }
        auto res = _quantizer->train(
            *this,
            collection,
            trainSize,
            opCtx
        );
        if (!res.isOK()) {
            return res;
        }
    }
    auto res = _prepareRebuildImpl(opCtx, interface, collection);
    if (!res.isOK()) {
        return res;
    }
    res = _saveMetadata(opCtx, interface, collection);
    if (!res.isOK()) {
        return res;
    }
    _metadataReady = true;
    return Status::OK();
}

Status VectorIndexInterface::_saveMetadata(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface>& interface,
    const CollectionPtr& collection
) {
    std::map<std::string, std::any> quantizerInfo;
    if (_quantizer) {
        auto res = _quantizer->saveMetadata(opCtx, interface);
        if (res.isOK()) {
            quantizerInfo = std::move(res.getValue());
        } else {
            return res.getStatus();
        }
    }
    auto res = _saveMetadataImpl(opCtx, interface, collection, quantizerInfo);
    if (!res.isOK()) {
        return res;
    }
    return Status::OK();
}

void VectorIndexInterface::getStats(
    OperationContext* opCtx,
    MutableDocument& res
) {
    _getStatsImpl(opCtx, res);
    if (_quantizer) {
        _quantizer->getStats(opCtx, res);
    }
}

bool VectorIndexInterface::validateExtraKey(
    const KeyString::Value& keyString,
    IndexExtraValidateResult* result,
    bool firstPass
) {
    if (_quantizer) {
        bool knownKey = false;
        if (_quantizer->validateExtraKey(keyString, firstPass, knownKey)) {
            return true;
        }
        if (knownKey) {
            return false;
        }
    }
    return _validateExtraKeyImpl(keyString, result, firstPass);
}

StatusWith<vector_index::Vector>
VectorIndexInterface::generateVector(
    const std::vector<double>& vector,
    bool normalize,
    bool quantize
) const {
    size_t dimensions = _definition.getNumDimensions();
    if (vector.size() != dimensions) {
        return {
            ErrorCodes::InternalError,
            str::stream()
                    << "Data in query dimension " << vector.size()
                    << " is not equal to dimension " << dimensions << " in "
                    << IndexDescriptor::kVectorSearchDefinitionFieldName
        };
    }
    vector_index::Vector vec(dimensions);
    for (size_t i = 0; i < dimensions; ++i) {
        vec.setScalarAs<float>(i, static_cast<float>(vector[i]));
    }
    if (normalize && _normalizer) {
        _normalizer->normalize(vec);
    }
    if (quantize && _quantizer) {
        _quantizer->encode(vec);
    }
    return {std::move(vec)};
}

StatusWith<vector_index::Vector>
VectorIndexInterface::generateVector(
    const BSONObj& doc,
    const std::string& keyPath,
    bool normalize,
    bool quantize
) const {
    BSONElement ele = doc.getField(keyPath);
    if (ele.eoo()) {
        return {
            ErrorCodes::TypeMismatch,
            str::stream() << "Field " << keyPath << " not found in record"
        };
    }

    if (ele.type() != BSONType::Array) {
        return {
            ErrorCodes::TypeMismatch,
            str::stream() << "Field " << keyPath << " is not an array"
        };
    }

    size_t dimensions = _definition.getNumDimensions();
    vector_index::Vector vec(dimensions);
    size_t count = 0;
    for (auto elem : ele.embeddedObject()) {
        if (!elem.isNumber()) {
            return {
                ErrorCodes::TypeMismatch,
                str::stream() << elem << " is not a number"
            };
        }
        if (count < dimensions) {
            vec.setScalarAs<float>(count++, static_cast<float>(elem.numberDouble()));
        } else {
            ++count;
        }
    }
    if (count != dimensions) {
        return {
            ErrorCodes::TypeMismatch,
            str::stream()
                    << "Data in Field " << keyPath
                    << " dimension " << count << " is not equal to dimension "
                    << dimensions << " in "
                    << IndexDescriptor::kVectorSearchDefinitionFieldName
        };
    }
    if (normalize && _normalizer) {
        _normalizer->normalize(vec);
    }
    if (quantize && _quantizer) {
        _quantizer->encode(vec);
    }
    return {std::move(vec)};
}

Status VectorIndexInterface::checkVector(
    const BSONObj& doc,
    const std::string& keyPath
) const {
    BSONElement ele = doc.getField(keyPath);
    if (ele.eoo()) {
        return {
            ErrorCodes::TypeMismatch,
            str::stream() << "Field " << keyPath << " not found in record"
        };
    }

    if (ele.type() != BSONType::Array) {
        return {
            ErrorCodes::TypeMismatch,
            str::stream() << "Field " << keyPath << " is not an array"
        };
    }

    int32_t count = 0;
    for (auto elem : ele.embeddedObject()) {
        if (!elem.isNumber()) {
            return {
                ErrorCodes::TypeMismatch,
                str::stream() << elem << " is not a number"
            };
        }
        ++count;
    }
    if (count != _definition.getNumDimensions()) {
        return {
            ErrorCodes::TypeMismatch,
            str::stream()
                    << "Data in Field " << keyPath
                    << " dimension " << count << " is not equal to dimension "
                    << _definition.getNumDimensions() << " in "
                    << IndexDescriptor::kVectorSearchDefinitionFieldName
        };
    }
    return Status::OK();
}

StatusWith<std::string>
VectorIndexInterface::getStringFromAnyMap(
    const std::map<std::string, std::any>& map,
    const std::string& key
) {
    if (!map.count(key)) {
        return {
            ErrorCodes::InternalError,
            str::stream() << key << " is missing"
        };
    }
    auto& anyValue = map.at(key);
    if (anyValue.type() != typeid(std::string)) {
        return {
            ErrorCodes::InternalError,
            str::stream() << "Invalid type of " << key
        };
    }
    return std::any_cast<std::string>(anyValue);
}

}  // namespace mongo
