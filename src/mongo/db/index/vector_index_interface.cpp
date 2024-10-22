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
#include "mongo/logv2/log.h"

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
        _normalizer = std::make_unique<vector_index::Normalizer>(dimensions);
        uassert(ErrorCodes::InternalError, "failed to create normalizer", _normalizer);
    }
    // create quantizer
    switch (_definition.getType()) {
        case VectorIndexTypeEnum::HNSW_SQ8:
        case VectorIndexTypeEnum::IVF_SQ8:
            _quantizer = std::make_unique<vector_index::QuantizerSQ8>(dimensions);
            uassert(ErrorCodes::InternalError, "Failed to create vector quantizer", _quantizer);
            _space = std::make_unique<vector_index::SpaceQuantized>(
                *_quantizer,
                similarity,
                gExpectedVectorHardwareSupport
            );
            uassert(ErrorCodes::InternalError, "Failed to create similarity space", _space);
            break;
        default:
            // create space
            _space = vector_index::SpaceFactory::createSpaceF32(
                similarity,
                dimensions,
                gExpectedVectorHardwareSupport
            );
            uassert(ErrorCodes::InternalError, "Failed to create similarity space", _space);
            break;
    }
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
VectorIndexInterface::_getStringFromAnyMap(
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

std::unique_ptr<VectorIndexInterface::FullTrainContext> VectorIndexInterface::_createFullTrainContext(
    const CollectionPtr& collection,
    OperationContext* opCtx
) {
    auto res = std::make_unique<FullTrainContext>(
        *this,
        collection,
        opCtx
    );
    uassert(ErrorCodes::InternalError, "Failed to create train context", res);
    return res;
}

std::unique_ptr<VectorIndexInterface::SampleTrainContext>
VectorIndexInterface::_createSampleTrainContext(
    const CollectionPtr& collection,
    size_t sampleSize,
    OperationContext* opCtx
) {
    auto res = std::make_unique<SampleTrainContext>(
        *this,
        collection,
        sampleSize,
        opCtx
    );
    uassert(ErrorCodes::InternalError, "Failed to create train context", res);
    return res;
}

bool VectorIndexInterface::TrainContext::sampleRecords(
    size_t expectedSampleSize,
    SampleProcessor processor
) {
    auto cursor = createRandomCursor(expectedSampleSize);
    uassert(ErrorCodes::InternalError, "Failed to create random cursor", cursor);
    while (auto res = cursor->getNext()) {
        if (!processor(res.get())) {
            break;
        }
    }
    return cursor->isAllSample();
}

bool VectorIndexInterface::TrainContext::sampleRecords(
    size_t expectedSampleSize,
    SampleCosumer cosumer
) {
    auto cursor = createRandomCursor(expectedSampleSize);
    uassert(ErrorCodes::InternalError, "Failed to create random cursor", cursor);
    while (cursor->moveNext()) {
        if (!cosumer(cursor->popCurrent())) {
            break;
        }
    }
    return cursor->isAllSample();
}

std::unique_ptr<VectorIndexInterface::TrainContext::Cursor>
VectorIndexInterface::FullTrainContext::createCursor() {
    return std::make_unique<FullCursor>(_interface, _collection, _opCtx);
}

std::unique_ptr<VectorIndexInterface::TrainContext::RandomCursor>
VectorIndexInterface::FullTrainContext::createRandomCursor(
    size_t sampleSize
) {
    return std::make_unique<FullRandomCursor>(_interface, _collection, sampleSize, _opCtx);
}

VectorIndexInterface::FullTrainContext::FullCursorBase::FullCursorBase(
    const VectorIndexInterface& interface,
    const CollectionPtr& collection,
    OperationContext* opCtx,
    bool openCursor
) : _interface(interface),
    _collection(collection),
    _opCtx(opCtx) {
    if (openCursor) {
        _cursor = collection->getCursor(opCtx);
        uassert(ErrorCodes::InternalError, "Failed to create cursor", _cursor);
    }
}

bool VectorIndexInterface::FullTrainContext::FullCursor::moveNext() {
    while (auto record = _cursor->next()) {
        auto vec = _interface.generateVector(record->data.toBson());
        if (!vec.isOK()) {
            if (vec.getStatus().code() != ErrorCodes::TypeMismatch) {
                uassert(vec.getStatus().code(), vec.getStatus().reason(), false);
            }
            continue;
        }
        _record.setRecordID(std::move(record->id));
        _record.setData(std::move(vec.getValue()));
        return true;
    }
    return false;
}

VectorIndexInterface::FullTrainContext::FullRandomCursor::FullRandomCursor(
    const VectorIndexInterface& interface,
    const CollectionPtr& collection,
    size_t sampleSize,
    OperationContext* opCtx
) : RandomCursor(sampleSize, (size_t)(collection->getRecordStore()->numRecords(opCtx))),
    FullCursorBase(interface, collection, opCtx, false) {
    static const double kMaxSampleRatioForRandCursor = 0.05;
    static const long long kMinSampleRecords = 100;
    if (_sampleSize <= _fullSize * kMaxSampleRatioForRandCursor &&
        _fullSize > kMinSampleRecords) {
        _cursor = collection->getRecordStore()->getRandomCursor(opCtx);
    } else {
        _fillSamples();
    }
}

bool VectorIndexInterface::FullTrainContext::FullRandomCursor::_moveNext() {
    // try get from cursor
    if (_cursor) {
        static const int kRetry = 100;
        int tryCount = 0;
        while (auto record = _cursor->next()) {
            // check seen
            if (_seenSet.insert(record->id).second == false) {
                ++tryCount;
                if (tryCount >= kRetry) {
                    _fillSamples();
                    _cursor.release();
                    break;
                }
                continue;
            }
            tryCount = 0;
            auto vec = _interface.generateVector(record->data.toBson());
            if (!vec.isOK()) {
                if (vec.getStatus().code() != ErrorCodes::TypeMismatch) {
                    uassert(vec.getStatus().code(), vec.getStatus().reason(), false);
                }
                continue;
            }
            _record.setRecordID(std::move(record->id));
            _record.setData(std::move(vec.getValue()));
            return true;
        }
    }
    // try get from samples
    if (!_samples.empty()) {
        const auto& sample = _samples.top();
        auto vec = _interface.generateVector(std::get<2>(sample));
        if (!vec.isOK()) {
            dassert(vec.getStatus().code() != ErrorCodes::TypeMismatch);
            uassert(vec.getStatus().code(), vec.getStatus().reason(), false);
        }
        _record.setRecordID(std::get<1>(sample));
        _record.setData(std::move(vec.getValue()));
        _samples.pop();
        return true;
    }
    return false;
}

void VectorIndexInterface::FullTrainContext::FullRandomCursor::_fillSamples() {
    PseudoRandom& prng = _opCtx->getClient()->getPrng();
    size_t sampleSize = _sampleSize - _sampled;
    auto cursor = _collection->getCursor(_opCtx);
    while (auto record = cursor->next()) {
        if (_seenSet.insert(record->id).second == false) {
            continue;
        }
        BSONObj data = record->data.toBson();
        auto res = _interface.checkVector(data);
        if (!res.isOK()) {
            if (res.code() != ErrorCodes::TypeMismatch) {
                uassert(res.code(), res.reason(), false);
            }
            continue;
        }
        double rand = prng.nextCanonicalDouble();
        if (_samples.size() < sampleSize) {
            _samples.push({rand, record->id, data.getOwned()});
        } else if (rand > std::get<0>(_samples.top())) {
            _samples.pop();
            _samples.push({rand, record->id, data.getOwned()});
        }
    }
}

VectorIndexInterface::SampleTrainContext::SampleTrainContext(
    const VectorIndexInterface& interface,
    const CollectionPtr& collection,
    size_t sampleSize,
    OperationContext* opCtx
) : TrainContext(interface, collection, opCtx) {
    FullTrainContext tx(_interface, _collection, _opCtx);
    tx.sampleRecords(
        sampleSize,
        [&](TrainRecord&& record) {
            if (_records.size() < sampleSize) {
                _records.push_back(std::move(record));
                return true;
            }
            return false;
        }
    );
    LOGV2_INFO(7000079,
               "Sampled records for train context",
               "index"_attr = interface._descriptor->indexName(),
               "sampleSize"_attr = _records.size());
}

std::unique_ptr<VectorIndexInterface::TrainContext::Cursor>
VectorIndexInterface::SampleTrainContext::createCursor() {
    return std::make_unique<SampleCursor>(_records, _opCtx);
}

std::unique_ptr<VectorIndexInterface::TrainContext::RandomCursor>
VectorIndexInterface::SampleTrainContext::createRandomCursor(
    size_t sampleSize
) {
    return std::make_unique<SampleRandomCursor>(_records, sampleSize, _opCtx);
}

bool VectorIndexInterface::SampleTrainContext::SampleCursor::moveNext() {
    if (_current < (int32_t)_records.size() - 1) {
        ++_current;
        return true;
    }
    return false;
}

VectorIndexInterface::SampleTrainContext::SampleRandomCursor::SampleRandomCursor(
    const std::vector<TrainRecord>& records,
    size_t sampleSize,
    OperationContext* opCtx
) : RandomCursor(sampleSize, records.size()),
    SampleCursorBase(records, opCtx, false) {
    if (_fullSize <= _sampleSize) {
        _current = -1;
    } else {
        PseudoRandom& prng = _opCtx->getClient()->getPrng();
        for (size_t i = 0; i < _fullSize; ++i) {
            double rand = prng.nextCanonicalDouble();
            if (_samples.size() < _sampleSize) {
                _samples.push({rand, i});
            } else if (rand > std::get<0>(_samples.top())) {
                _samples.pop();
                _samples.push({rand, i});
            }
        }
    }
}

bool VectorIndexInterface::SampleTrainContext::SampleRandomCursor::_moveNext() {
    if (_fullSize < _sampleSize) {
        if (_current < (int32_t)_records.size() - 1) {
            ++_current;
            return true;
        }
    } else {
        if (!_samples.empty()) {
            _current = _samples.top().second;
            _samples.pop();
            return true;
        }
    }
    return false;
}

}  // namespace mongo
