/**
 *    Copyright (C) 2018-present SequoiaDB, Inc.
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

#define MONGO_LOGV2_DEFAULT_COMPONENT ::mongo::logv2::LogComponent::kQuery

#include "mongo/db/pipeline/document_source_vector_index_metadata.h"

#include "mongo/base/error_codes.h"
#include "mongo/bson/bsonmisc.h"
#include "mongo/bson/bsontypes.h"
#include "mongo/db/db_raii.h"
#include "mongo/db/index/vector_access_method.h"
#include "mongo/logv2/log.h"
#include "mongo/platform/basic.h"

#include <streambuf>

namespace mongo {

namespace {

MONGO_FAIL_POINT_DEFINE(vectorIndexMetadataNotSupport);
MONGO_FAIL_POINT_DEFINE(vectorIndexMetadataNotReady);
MONGO_FAIL_POINT_DEFINE(vectorIndexMetadataSrcFail);

// We only link this file into mongod so this stage doesn't exist in mongos
REGISTER_INTERNAL_DOCUMENT_SOURCE(
    _vectorIndexMetadata,
    LiteParsedDocumentSourceDefault::parse,
    DocumentSourceVectorIndexMetadata::createFromBson,
    (!(vectorIndexMetadataNotSupport.shouldFail()))
);

static const std::string kIndexName = "indexName";

VectorAccessMethod* getAccessMethod(
    AutoGetCollectionForRead& coll,
    const std::string& indexName,
    OperationContext* opCtx
) {
    auto desc = coll->getIndexCatalog()->findIndexByName(opCtx, indexName);
    uassert(
        ErrorCodes::InternalError,
        str::stream()
            << "Index " << indexName << " on "
            << coll.getNss().toString() << " does not exist",
        desc
    );
    auto entry = coll->getIndexCatalog()->getEntry(desc);
    auto accessMethod = entry->accessMethod();
    auto vam = dynamic_cast<VectorAccessMethod*>(accessMethod);
    uassert(
        ErrorCodes::InternalError,
        str::stream()
            << "Index " << indexName << " on "
            << coll.getNss().toString() << " is not a vector index",
        vam
    );
    return vam;
}

}  // namespace

using boost::intrusive_ptr;

Value DocumentSourceVectorIndexMetadata::serialize(
    const SerializationOptions& opts
) const {
    return Value(
        Document{{
            getSourceName(),
            Document{{kIndexName, _indexName}}
        }}
    );
}

DocumentSource::GetNextResult DocumentSourceVectorIndexMetadata::doGetNext() {
    if (MONGO_unlikely(vectorIndexMetadataSrcFail.shouldFail())) {
        uassert(
            ErrorCodes::InternalError,
            "vectorIndexMetadataSrcFail fail point",
            false
        );
    }
    switch (_stage) {
        case Stage::kInit:
            _stage = Stage::kMetadata;
        case Stage::kMetadata: {
            if (MONGO_unlikely(vectorIndexMetadataNotReady.shouldFail())) {
                _metadata.setIsReady(false);
                _stage = Stage::kDone;
                VectorIndexMetadataRecord record(_metadata);
                return Document(record.toBSON());
            }
            AutoGetCollectionForRead coll(pExpCtx->opCtx, pExpCtx->ns);
            VectorAccessMethod* vam = getAccessMethod(coll, _indexName, pExpCtx->opCtx);
            dassert(vam);
            _metadata = vam->getIndexMetadata(pExpCtx->opCtx);
            _stage = Stage::kQuantizer;
            _index = 0;
            VectorIndexMetadataRecord record(_metadata);
            return Document(record.toBSON());
        }
        case Stage::kQuantizer: {
            if (_metadata.getQuantizerMetadata()) {
                VectorIndexClusterMetadata quantizerMetadata = _metadata.getQuantizerMetadata().value();
                if ((int32_t)_index < quantizerMetadata.getNlist()) {
                    AutoGetCollectionForRead coll(pExpCtx->opCtx, pExpCtx->ns);
                    VectorAccessMethod* vam = getAccessMethod(coll, _indexName, pExpCtx->opCtx);
                    dassert(vam);
                    auto centroid = vam->getCentroidMetadata(
                        pExpCtx->opCtx,
                        VectorIndexClusterUsageEnum::QUANTIZER,
                        _index
                    );
                    if (centroid) {
                        VectorIndexCentroidRecord record(centroid.value());
                        ++_index;
                        return Document(record.toBSON());
                    }
                    uassert(
                        ErrorCodes::InternalError,
                        str::stream()
                            << "Failed to get quantizer centroid " << _index
                            << " for index " << _indexName,
                        false
                    );
                }
            }
            _stage = Stage::kIndex;
            _index = 0;
        }
        case Stage::kIndex: {
            if (_metadata.getIndexMetadata()) {
                VectorIndexClusterMetadata indexMetadata = _metadata.getIndexMetadata().value();
                if ((int32_t)_index < indexMetadata.getNlist()) {
                    AutoGetCollectionForRead coll(pExpCtx->opCtx, pExpCtx->ns);
                    VectorAccessMethod* vam = getAccessMethod(coll, _indexName, pExpCtx->opCtx);
                    dassert(vam);
                    auto centroid = vam->getCentroidMetadata(
                        pExpCtx->opCtx,
                        VectorIndexClusterUsageEnum::INDEX,
                        _index
                    );
                    if (centroid) {
                        VectorIndexCentroidRecord record(centroid.value());
                        ++_index;
                        return Document(record.toBSON());
                    }
                    uassert(
                        ErrorCodes::InternalError,
                        str::stream()
                            << "Failed to get index centroid " << _index
                            << " for index " << _indexName,
                        false
                    );
                }
            }
            _stage = Stage::kDone;
            _index = 0;
        }
        case Stage::kDone: {
            return GetNextResult::makeEOF();
        }
    }
    MONGO_UNREACHABLE
}

intrusive_ptr<DocumentSource>
DocumentSourceVectorIndexMetadata::createFromBson(
    BSONElement spec,
    const intrusive_ptr<ExpressionContext>& pExpCtx
) {
    std::string indexName;
    for (auto&& elem : spec.embeddedObject()) {
        const auto fieldName = elem.fieldNameStringData();
        if (fieldName == kIndexName) {
            uassert(
                ErrorCodes::TypeMismatch,
                str::stream() << "The '" << fieldName << "' parameter of the " << kStageName
                              << " stage must be a string value, but found: "
                              << typeName(elem.type()),
                elem.type() == BSONType::String
            );
            indexName = elem.String();
        }
    }

    uassert(
        ErrorCodes::BadValue,
        str::stream() << "Required parameter missing: " << kIndexName,
        (!indexName.empty())
    );

    return new DocumentSourceVectorIndexMetadata(indexName, pExpCtx);
}

DocumentSourceVectorIndexMetadata::DocumentSourceVectorIndexMetadata(
    const std::string& indexName,
    const intrusive_ptr<ExpressionContext>& expCtx
) : DocumentSource(kStageName, expCtx),
    _indexName(indexName) {
}

}  // namespace mongo
