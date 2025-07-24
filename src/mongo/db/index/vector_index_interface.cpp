/**
 *    Copyright (C) 2024-present SequoiaDB Ltd.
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

#include "mongo/db/bson/dotted_path_support.h"
#include "mongo/db/catalog/collection.h"
#include "mongo/db/index/vector_index_gen.h"
#include "mongo/db/index/vector_index/space/space.h"
#include "mongo/db/index/vector_index/quantizer/quantizer_sq.h"
#include "mongo/db/index/vector_index/quantizer/quantizer_pq.h"
#include "mongo/db/index/vector_index/roaring/roaring.hh"
#include "mongo/db/pipeline/aggregate_command_gen.h"
#include "mongo/logv2/log.h"

namespace mongo {

namespace {

MONGO_FAIL_POINT_DEFINE(vectorIndexMetadataNetFail);
MONGO_FAIL_POINT_DEFINE(vectorIndexMetadataDstFail);
MONGO_FAIL_POINT_DEFINE(vectorIndexMetadataNotReady);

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
  _definition(definition) {
    // key path
    auto keyPattern = _entry->descriptor()->keyPattern();
    _keyPath = keyPattern.firstElementFieldName();
    _indexType = _entry->descriptor()->getIndexType();
    // parameters
    vector_index::SimilarityType similarity =
        getSimilarityType(
            _definition.getSimilarity().get_value_or(getDefaultSimilarity(_indexType)));
    size_t dimensions = _definition.getNumDimensions().get_value_or(0);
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
    } else if (_indexType == IndexType::INDEX_SPARSE_VECTOR) {
        _space = vector_index::SpaceFactory::createSpaceSparse(similarity);
    } else {
        _space = vector_index::SpaceFactory::createSpaceF32(
            similarity,
            dimensions,
            gExpectedVectorHardwareSupport
        );
    }
    uassert(ErrorCodes::InternalError, "Failed to create similarity space", _space);
}

StatusWith<VectorIndexInterface::VectorIndexMetadataDigest>
VectorIndexInterface::loadMetadata(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface>& interface
) {
    _metadataReady = false;
    std::map<std::string, std::any> quantizerInfo;
    auto indexRes = _loadMetadataImpl(opCtx, interface, quantizerInfo);
    if (!indexRes.isOK()) {
        return indexRes.getStatus();
    }
    if (_quantizer) {
        auto quantizerRes = _quantizer->loadMetadata(opCtx, interface, quantizerInfo);
        if (!quantizerRes.isOK()) {
            return quantizerRes;
        }
    }
    _metadataReady = true;
    return indexRes;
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
        _quantizer->reset();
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

Status VectorIndexInterface::RemoteMetadataFetcher::init() {
    auto metadataStage = BSON(
        "$_vectorIndexMetadata" << BSON("indexName" << _indexName)
    );
    AggregateCommandRequest aggRequest(_ns, {metadataStage});
    aggRequest.setReadConcern(repl::ReadConcernArgs::kLocal);
    aggRequest.setWriteConcern(
        WriteConcernOptions(1, WriteConcernOptions::SyncMode::UNSET, Milliseconds(0))
    );
    auto res = DBClientCursor::fromAggregationRequest(_remoteClient, std::move(aggRequest), true, true);
    if (!res.isOK()) {
        LOGV2_INFO(
            7000121,
            "Failed to get vector index metadata from remote",
            "namespace"_attr = _ns,
            "index"_attr = _indexName,
            "error"_attr = res.getStatus()
        );
        return res.getStatus();
    }
    _cursor = std::move(res.getValue());
    return Status::OK();
}

StatusWith<bool> VectorIndexInterface::RemoteMetadataFetcher::moreMetadata() {
    try {
        if (_cursor->more()) {
            if (MONGO_unlikely(vectorIndexMetadataNetFail.shouldFail())) {
                LOGV2_INFO(
                    7000141,
                    "vectorIndexMetadataNetFail fail point",
                    "namespace"_attr = _ns,
                    "index"_attr = _indexName
                );
                error_details::throwExceptionForStatus(Status(
                    ErrorCodes::InternalError,
                    "vectorIndexMetadataNetFail fail point"
                ));
            }
            return true;
        }
    } catch (const DBException& ex) {
        LOGV2_INFO(
            7000329,
            "Failed to get vector index metadata from remote",
            "namespace"_attr = _ns,
            "index"_attr = _indexName,
            "error"_attr = ex
        );
        _cursor.reset();
        _remoteClient->shutdown();
        return ex.toStatus();
    }
    return false;
}

StatusWith<BSONObj>
VectorIndexInterface::RemoteMetadataFetcher::nextMetadata(
    OperationContext* opCtx
) {
    if (MONGO_unlikely(vectorIndexMetadataDstFail.shouldFail())) {
        LOGV2_INFO(
            7000140,
            "vectorIndexMetadataDstFail fail point",
            "namespace"_attr = _ns,
            "index"_attr = _indexName
        );
        return Status{
            ErrorCodes::InternalError,
            "vectorIndexMetadataDstFail fail point"
        };
    }
    return {_cursor->nextSafe()};
}

Status VectorIndexInterface::LocalMetadataFetcher::init() {
    return Status::OK();
}

StatusWith<bool> VectorIndexInterface::LocalMetadataFetcher::moreMetadata() {
    return _stage != Stage::kDone;
}

StatusWith<BSONObj>
VectorIndexInterface::LocalMetadataFetcher::nextMetadata(
    OperationContext* opCtx
) {
    switch (_stage) {
        case Stage::kInit:
            _stage = Stage::kMetadata;
        case Stage::kMetadata: {
            if (MONGO_unlikely(vectorIndexMetadataNotReady.shouldFail())) {
                _metadata.setIsReady(false);
                _stage = Stage::kDone;
                VectorIndexMetadataRecord record(_metadata);
                return {record.toBSON()};
            }
            _metadata = _source->getIndexMetadata(opCtx);
            _stage = Stage::kQuantizer;
            _index = 0;
            VectorIndexMetadataRecord record(_metadata);
            return record.toBSON();
        }
        case Stage::kQuantizer: {
            if (_metadata.getQuantizerMetadata()) {
                VectorIndexClusterMetadata quantizerMetadata = _metadata.getQuantizerMetadata().value();
                if ((int32_t)_index < quantizerMetadata.getNlist()) {
                    auto centroid = _source->getCentroidMetadata(
                        opCtx,
                        VectorIndexClusterUsageEnum::QUANTIZER,
                        _index
                    );
                    if (centroid) {
                        VectorIndexCentroidRecord record(centroid.value());
                        ++_index;
                        return {record.toBSON()};
                    }
                    return Status{
                        ErrorCodes::InternalError,
                        str::stream()
                            << "Failed to get quantizer centroid " << _index
                            << " for index " << _indexName,
                    };
                }
            }
            _stage = Stage::kIndex;
            _index = 0;
        }
        case Stage::kIndex: {
            if (_metadata.getIndexMetadata()) {
                VectorIndexClusterMetadata indexMetadata = _metadata.getIndexMetadata().value();
                if ((int32_t)_index < indexMetadata.getNlist()) {
                    auto centroid = _source->getCentroidMetadata(
                        opCtx,
                        VectorIndexClusterUsageEnum::INDEX,
                        _index
                    );
                    if (centroid) {
                        VectorIndexCentroidRecord record(centroid.value());
                        ++_index;
                        return {record.toBSON()};
                    }
                    return Status{
                        ErrorCodes::InternalError,
                        str::stream()
                            << "Failed to get index centroid " << _index
                            << " for index " << _indexName,
                    };
                }
            }
            _stage = Stage::kDone;
            _index = 0;
        }
        default: {
            return {BSONObj()};
        }
    }
}

Status VectorIndexInterface::prepareFromRemote(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface>& interface,
    const CollectionPtr& collection,
    DBClientConnection* remoteClient
) {
    RemoteMetadataFetcher fetcher(
        collection->ns(), _entry->descriptor()->indexName(), remoteClient);
    return _prepareFromMetadata(opCtx, interface, collection, fetcher);
}

Status VectorIndexInterface::prepareFromLocal(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface>& interface,
    const CollectionPtr& collection,
    VectorIndexInterface* source
) {
    LocalMetadataFetcher fetcher(
        collection->ns(), _entry->descriptor()->indexName(), source);
    return _prepareFromMetadata(opCtx, interface, collection, fetcher);
}

Status VectorIndexInterface::_prepareFromMetadata(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface>& interface,
    const CollectionPtr& collection,
    MetadataFetcher& fetcher
) {
    _metadataReady = false;

    ScopeGuard guard([&] {
        if (_metadataReady) {
            return;
        }
        truncate(opCtx, interface);
    });

    InitMetadataContext initContext;
    auto status = fetcher.init();
    if (!status.isOK()) {
        LOGV2_INFO(
            7000136,
            "Failed to initialize vector index metadata fetcher",
            "namespace"_attr = collection->ns(),
            "index"_attr = _entry->descriptor()->indexName(),
            "error"_attr = status
        );
        return status;
    }
    while (true) {
        auto resMore = fetcher.moreMetadata();
        if (!resMore.isOK()) {
            LOGV2_INFO(
                7000137,
                "Failed to check more vector index metadata",
                "namespace"_attr = collection->ns(),
                "index"_attr = _entry->descriptor()->indexName(),
                "error"_attr = resMore.getStatus().reason()
            );
            return resMore.getStatus();
        }
        if (!resMore.getValue()) {
            break;
        }
        auto resMetadata = fetcher.nextMetadata(opCtx);
        if (!resMetadata.isOK()) {
            LOGV2_INFO(
                7000138,
                "Failed to get vector index metadata",
                "namespace"_attr = collection->ns(),
                "index"_attr = _entry->descriptor()->indexName(),
                "error"_attr = resMetadata.getStatus().reason()
            );
            return resMetadata.getStatus();
        }
        BSONObj boMetadata = resMetadata.getValue();
        if (boMetadata.isEmpty()) {
            break;
        }
        Status status = _prepareFromMetadata(opCtx, collection, initContext, boMetadata);
        if (!status.isOK()) {
            LOGV2_INFO(
                7000330,
                "Failed to initialize vector index from metadata",
                "namespace"_attr = collection->ns(),
                "index"_attr = _entry->descriptor()->indexName(),
                "metadata"_attr = boMetadata,
                "error"_attr = resMetadata.getStatus().reason()
            );
            return status;
        }
    }
    if (!initContext._gotMetadata) {
        LOGV2_INFO(
            7000139,
            "Missing metadata record",
            "namespace"_attr = collection->ns(),
            "index"_attr = _entry->descriptor()->indexName()
        );
        return {ErrorCodes::InternalError, "Metadata not found"};
    }
    status = _prepareFromMetadataImplDone(
        opCtx,
        initContext._metadataRecord.getMetadata(),
        initContext._indexContext
    );
    if (!status.isOK()) {
        LOGV2_INFO(
            7000331,
            "Failed to finalize index initialization from metadata",
            "namespace"_attr = collection->ns(),
            "index"_attr = _entry->descriptor()->indexName(),
            "error"_attr = status
        );
        return status;
    }

    status = _saveMetadata(opCtx, interface, collection);
    if (!status.isOK()) {
        LOGV2_INFO(
            7000332,
            "Failed to save index metadata",
            "namespace"_attr = collection->ns(),
            "index"_attr = _entry->descriptor()->indexName(),
            "error"_attr = status
        );
        return status;
    }

    LOGV2_INFO(
        7000123,
        "Prepare vector index from metadata done",
        "namespace"_attr = collection->ns(),
        "index"_attr = _entry->descriptor()->indexName()
    );
    _metadataReady = true;
    guard.dismiss();

    return Status::OK();
}

Status VectorIndexInterface::_prepareFromMetadata(
    OperationContext* opCtx,
    const CollectionPtr& collection,
    InitMetadataContext& initContext,
    const BSONObj& boMetadata
) {
    if (boMetadata.hasField(VectorIndexMetadataRecord::kMetadataFieldName)) {
        if (initContext._gotMetadata) {
            LOGV2_INFO(
                7000125,
                "Got duplicate metadata records",
                "namespace"_attr = collection->ns(),
                "index"_attr = _entry->descriptor()->indexName()
            );
            return {ErrorCodes::InternalError, "Multiple metadata records"};
        }
        LOGV2_INFO(
            7000122,
            "Get vector index metadata from metadata",
            "namespace"_attr = collection->ns(),
            "index"_attr = _entry->descriptor()->indexName(),
            "metadata"_attr = boMetadata
        );
        initContext._metadataRecord = VectorIndexMetadataRecord::parse(
            IDLParserErrorContext("VectorIndexMetadataRecord"),
            boMetadata
        );
        initContext._gotMetadata = true;
        VectorIndexMetadata& metadata = initContext._metadataRecord.getMetadata();
        if (!metadata.getIsReady()) {
            LOGV2_INFO(
                7000126,
                "Metadata is not ready",
                "namespace"_attr = collection->ns(),
                "index"_attr = _entry->descriptor()->indexName(),
                "metadata"_attr = metadata
            );
            return {ErrorCodes::InternalError, "Metadata not ready"};
        }
        if (_quantizer) {
            Status status = _quantizer->initFromMetadata(metadata, opCtx);
            if (!status.isOK()) {
                LOGV2_INFO(
                    7000127,
                    "Failed to initialize quantizer from metadata",
                    "namespace"_attr = collection->ns(),
                    "index"_attr = _entry->descriptor()->indexName(),
                    "metadata"_attr = metadata,
                    "error"_attr = status
                );
                return status;
            }
        }
        Status status = _prepareFromMetadataImpl(opCtx, metadata);
        if (!status.isOK()) {
            LOGV2_INFO(
                7000128,
                "Failed to initialize vector index from metadata",
                "namespace"_attr = collection->ns(),
                "index"_attr = _entry->descriptor()->indexName(),
                "metadata"_attr = metadata,
                "error"_attr = status
            );
            return status;
        }
    } else if (boMetadata.hasField(VectorIndexCentroidRecord::kCentroidFieldName)) {
        if (!initContext._gotMetadata) {
            LOGV2_INFO(
                7000129,
                "Missing metadata record",
                "namespace"_attr = collection->ns(),
                "index"_attr = _entry->descriptor()->indexName()
            );
            return {ErrorCodes::InternalError, "Metadata not found"};
        }
        VectorIndexCentroidRecord centroidRecord = VectorIndexCentroidRecord::parse(
            IDLParserErrorContext("VectorIndexCentroidRecord"),
            boMetadata
        );
        VectorIndexCentroid& centroid = centroidRecord.getCentroid();
        switch (centroid.getUsage()) {
            case VectorIndexClusterUsageEnum::QUANTIZER: {
                if (_definition.getType() != VectorIndexTypeEnum::HNSW_PQ8 &&
                    _definition.getType() != VectorIndexTypeEnum::IVF_PQ8) {
                    LOGV2_INFO(
                        7000130,
                        "Invalid quantizer centroid type for index",
                        "namespace"_attr = collection->ns(),
                        "index"_attr = _entry->descriptor()->indexName(),
                        "type"_attr = VectorIndexType_serializer(_definition.getType()),
                        "centroid"_attr = centroid
                    );
                    return {ErrorCodes::InternalError, "Invalid centroid type"};
                } else if (!_quantizer) {
                    LOGV2_INFO(
                        7000131,
                        "Invalid quantizer centroid type for index, quantizer not found",
                        "namespace"_attr = collection->ns(),
                        "index"_attr = _entry->descriptor()->indexName(),
                        "centroid"_attr = centroid
                    );
                    return {ErrorCodes::InternalError, "Quantizer not found"};
                }
                Status status = _quantizer->initFromMetadata(
                    centroid,
                    initContext._quantizerContext,
                    opCtx
                );
                if (!status.isOK()) {
                    LOGV2_INFO(
                        7000132,
                        "Failed to initialize quantizer centroid from metadata",
                        "namespace"_attr = collection->ns(),
                        "index"_attr = _entry->descriptor()->indexName(),
                        "centroid"_attr = centroid,
                        "error"_attr = status
                    );
                    return status;
                }
                break;
            }
            case VectorIndexClusterUsageEnum::INDEX: {
                if (_definition.getType() != VectorIndexTypeEnum::IVF &&
                    _definition.getType() != VectorIndexTypeEnum::IVF_SQ8 &&
                    _definition.getType() != VectorIndexTypeEnum::IVF_PQ8) {
                    LOGV2_INFO(
                        7000133,
                        "Invalid index centroid type for index",
                        "namespace"_attr = collection->ns(),
                        "index"_attr = _entry->descriptor()->indexName(),
                        "type"_attr = VectorIndexType_serializer(_definition.getType()),
                        "centroid"_attr = centroid
                    );
                    return {ErrorCodes::InternalError, "Invalid centroid type"};
                }
                Status status = _prepareFromMetadataImpl(
                    opCtx,
                    centroidRecord.getCentroid(),
                    initContext._indexContext
                );
                if (!status.isOK()) {
                    LOGV2_INFO(
                        7000134,
                        "Failed to initialize index centroid from metadata",
                        "namespace"_attr = collection->ns(),
                        "index"_attr = _entry->descriptor()->indexName(),
                        "centroid"_attr = centroid,
                        "error"_attr = status
                    );
                    return status;
                }
                break;
            }
            default:
                LOGV2_INFO(
                    7000135,
                    "Unknown centroid usage",
                    "namespace"_attr = collection->ns(),
                    "index"_attr = _entry->descriptor()->indexName(),
                    "centroid"_attr = centroid
                );
                return {ErrorCodes::InternalError, "Unknown centroid usage"};
        }
    } else {
        LOGV2_INFO(
            7000136,
            "Unknown metadata record",
            "namespace"_attr = collection->ns(),
            "index"_attr = _entry->descriptor()->indexName(),
            "record"_attr = boMetadata
        );
        return {ErrorCodes::InternalError, "Unknown metadata record"};
    }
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
    MutableDocument& res,
    bool diagnostic
) {
    _getStatsImpl(opCtx, res, diagnostic);
    if (_quantizer) {
        _quantizer->getStats(opCtx, res, diagnostic);
    }
    if (_indexType == IndexType::INDEX_SPARSE_VECTOR) {
        _sparseVectorStats.getStats(opCtx, res, diagnostic);
    }
}

VectorIndexMetadata VectorIndexInterface::getIndexMetadata(
    OperationContext* opCtx
) {
    std::deque<BSONObj> res;
    VectorIndexMetadata metadata;
    if (_metadataReady) {
        auto metaRes = _getIndexMetadataImpl(opCtx);
        if (metaRes) {
            metadata.setIndexMetadata(metaRes);
        }
        if (_quantizer) {
            auto metaRes = _quantizer->getClusterMetadata(opCtx);
            if (metaRes) {
                metadata.setQuantizerMetadata(metaRes);
            }
        }
        metadata.setIsReady(true);
    } else {
        metadata.setIsReady(false);
    }
    LOGV2_INFO(
        7000120,
        "Get vector index metadata",
        "index"_attr = _entry->descriptor()->indexName(),
        "metadata"_attr = metadata
    );
    return metadata;
}

boost::optional<VectorIndexCentroid> VectorIndexInterface::getCentroidMetadata(
    OperationContext* opCtx,
    VectorIndexClusterUsageEnum usage,
    size_t index
) {
    VectorIndexCentroid centroid;
    switch (usage) {
        case VectorIndexClusterUsageEnum::QUANTIZER: {
            if (_quantizer) {
                auto res = _quantizer->getCentroidMetadata(opCtx, index);
                if (res) {
                    centroid = res.get();
                } else {
                    return boost::none;
                }
            } else {
                return boost::none;
            }
            break;
        }
        case VectorIndexClusterUsageEnum::INDEX: {
            auto res = _getIndexCentroidImpl(opCtx, index);
            if (res) {
                centroid = res.get();
            } else {
                return boost::none;
            }
            break;
        }
        default:
            return boost::none;
    }
    LOGV2_DEBUG(
        7000124,
        2,
        "Get vector index centroid metadata",
        "index"_attr = _entry->descriptor()->indexName(),
        "metadata"_attr = centroid
    );
    return centroid;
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

void VectorIndexInterface::fullValidate(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface,
    int64_t* numKeys,
    IndexValidateResults* fullResults
) {
    if (numKeys) {
        long long keys = 0;
        interface->fullValidate(opCtx, &keys, fullResults);
        *numKeys = keys;
    } else {
        interface->fullValidate(opCtx, nullptr, fullResults);
    }
}

StatusWith<vector_index::Vector>
VectorIndexInterface::generateVector(
    const BSONObj& doc,
    const StringData& keyPath,
    bool normalize,
    bool quantize
) const {
    if (_indexType == IndexType::INDEX_SPARSE_VECTOR) {
        return generateSparseVector(doc, keyPath, normalize, quantize);
    }
    return generateDenseVector(doc, keyPath, normalize, quantize);
}

StatusWith<vector_index::Vector>
VectorIndexInterface::generateVector(
    const StringData& arrayName,
    const BSONArray& array,
    bool normalize,
    bool quantize
) const {
    if (_indexType == IndexType::INDEX_SPARSE_VECTOR) {
        return generateSparseVector(arrayName, array, normalize, quantize);
    }
    return generateDenseVector(arrayName, array, normalize, quantize);
}

StatusWith<vector_index::DenseVector>
VectorIndexInterface::generateDenseVector(
    const BSONObj& doc,
    const StringData& keyPath,
    bool normalize,
    bool quantize
) const {
    BSONElement ele = dotted_path_support::extractElementAtPath(doc, keyPath);
    if (ele.eoo()) {
        return {
            ErrorCodes::TypeMismatch,
            str::stream() << "Field " << keyPath << " not found in record"
        };
    } else if (ele.type() != BSONType::Array) {
        return {
            ErrorCodes::TypeMismatch,
            str::stream() << "Field " << keyPath << " is not an array"
        };
    }
    return generateDenseVector(
        keyPath, BSONArray(ele.embeddedObject()), normalize, quantize);
}

StatusWith<vector_index::DenseVector>
VectorIndexInterface::generateDenseVector(
    const StringData& arrayName,
    const BSONArray& array,
    bool normalize,
    bool quantize
) const {
    dassert(_definition.getNumDimensions());
    size_t dimensions = _definition.getNumDimensions().get_value_or(1);
    vector_index::DenseVector vec(vector_index::ScalarType::kFloat, dimensions);
    size_t count = 0;
    for (auto elem : array) {
        if (MONGO_unlikely(kDebugBuild)) {
            const auto arrayFieldName = elem.fieldNameStringData();
            std::uint32_t fieldNumber;
            Status status = NumberParser{}(arrayFieldName, &fieldNumber);
            if (!status.isOK()) {
                return {
                    ErrorCodes::TypeMismatch,
                    str::stream() << "Field " << arrayFieldName
                                  << " is not a number"
                };
            }
            if (fieldNumber != count) {
                return {
                    ErrorCodes::TypeMismatch,
                    str::stream() << "Field " << arrayFieldName
                                  << " is not in order"
                };
            }
        }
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
                    << "Data in Field " << arrayName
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

StatusWith<vector_index::SparseVector>
VectorIndexInterface::generateSparseVector(
    const BSONObj& doc,
    const StringData& keyPath,
    bool normalize,
    bool quantize
) const {
    BSONElement ele = dotted_path_support::extractElementAtPath(doc, keyPath);
    if (ele.eoo()) {
        return {
            ErrorCodes::TypeMismatch,
            str::stream() << "Field " << keyPath << " not found in record"
        };
    } else if (ele.type() != BSONType::Array) {
        return {
            ErrorCodes::TypeMismatch,
            str::stream() << "Field " << keyPath << " is not an array"
        };
    }
    return generateSparseVector(
        keyPath, BSONArray(ele.embeddedObject()), normalize, quantize);
}

StatusWith<vector_index::SparseVector>
VectorIndexInterface::generateSparseVector(
    const StringData& arrayName,
    const BSONArray& array,
    bool normalize,
    bool quantize
) const {
    vector_index::SparseVector vec(vector_index::ScalarType::kFloat);
    size_t count = 0;
    uint32_t lastIndex = 0;
    bool needSort = false;
    for (auto elem : array) {
        if (MONGO_unlikely(kDebugBuild)) {
            const auto arrayFieldName = elem.fieldNameStringData();
            std::uint32_t fieldNumber;
            Status status = NumberParser{}(arrayFieldName, &fieldNumber);
            if (!status.isOK()) {
                return {
                    ErrorCodes::TypeMismatch,
                    str::stream() << "Field " << arrayFieldName
                                  << " is not a number"
                };
            }
            if (fieldNumber != count) {
                return {
                    ErrorCodes::TypeMismatch,
                    str::stream() << "Field " << arrayFieldName
                                  << " is not in order"
                };
            }
        }
        if (elem.type() != BSONType::Array) {
            return {
                ErrorCodes::TypeMismatch,
                str::stream()
                    << "sub element of sparse vector " << count << " "
                    << elem << " is not an array"
            };
        }
        uint32_t valueIndex = 0;
        float value = 0.0;
        BSONObjIterator iter(elem.embeddedObject());
        if (iter.more()) {
            BSONElement indexElem = iter.next();
            if (indexElem.type() == BSONType::NumberInt) {
                auto intValue = indexElem._numberInt();
                if (intValue < 0) {
                    return {
                        ErrorCodes::TypeMismatch,
                        str::stream()
                            << "sparse vector " << count << " index "
                            << indexElem << " should be greater than 0"
                    };
                }
                valueIndex = static_cast<uint32_t>(intValue);
            } else if (
                indexElem.type() == BSONType::NumberLong ||
                indexElem.type() == BSONType::NumberDouble ||
                indexElem.type() == BSONType::NumberDecimal
            ) {
                auto longValue = indexElem.numberLong();
                if (longValue < 0) {
                    return {
                        ErrorCodes::TypeMismatch,
                        str::stream()
                            << "sparse vector " << count << " index "
                            << indexElem << " should be greater than 0"
                    };
                } else if (longValue > std::numeric_limits<uint32_t>::max()) {
                    return {
                        ErrorCodes::TypeMismatch,
                        str::stream()
                            << "sparse vector " << count << " index "
                            << indexElem << " is out of range"
                    };
                }
                valueIndex = static_cast<uint32_t>(longValue);
            } else {
                return {
                    ErrorCodes::TypeMismatch,
                    str::stream() << "sparse vector " << count << " index " <<
                        indexElem << " is not a number"
                };
            }
        } else {
            return {
                ErrorCodes::TypeMismatch,
                str::stream() << "sparse vector" << count << " index is not found"
            };
        }
        if (iter.more()) {
            BSONElement valueElem = iter.next();
            if (!valueElem.isNumber()) {
                return {
                    ErrorCodes::TypeMismatch,
                    str::stream() << "sparse vector " << count << " value " <<
                        valueElem << " is not a number"
                };
            }
            value = static_cast<float>(valueElem.numberDouble());
        } else {
            return {
                ErrorCodes::TypeMismatch,
                str::stream() << "sparse vector " << count << " value is not found"
            };
        }
        if (!needSort) {
            if (count > 0 && valueIndex <= lastIndex) {
                needSort = true;
            } else {
                lastIndex = valueIndex;
            }
        }
        vec.appendScalarAs<float>(valueIndex, value);
        ++count;
    }
    auto status = vec.doneAppendAs<float>(needSort);
    if (!status.isOK()) {
        return status;
    }
    if (normalize && _normalizer) {
        _normalizer->normalize(vec);
    }
    return {std::move(vec)};
}

Status VectorIndexInterface::checkVector(
    const BSONObj& doc,
    const std::string& keyPath
) const {
    if (_indexType == IndexType::INDEX_SPARSE_VECTOR) {
        return checkSparseVector(doc, keyPath);
    }
    return checkDenseVector(doc, keyPath);
}

Status VectorIndexInterface::checkDenseVector(
    const BSONObj& doc,
    const std::string& keyPath
) const {
    BSONElement ele = dotted_path_support::extractElementAtPath(doc, keyPath);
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

Status VectorIndexInterface::checkSparseVector(
    const BSONObj& doc,
    const std::string& keyPath
) const {
    BSONElement ele = dotted_path_support::extractElementAtPath(doc, keyPath);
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

    roaring::Roaring vistedSet;
    int32_t count = 0;
    for (auto elem : ele.embeddedObject()) {
        uint32_t index = 0;
        BSONObjIterator iter(elem.embeddedObject());
        if (iter.more()) {
            BSONElement indexElem = iter.next();
            if (indexElem.type() == BSONType::NumberInt) {
                auto intValue = indexElem._numberInt();
                if (intValue < 0) {
                    return {
                        ErrorCodes::TypeMismatch,
                        str::stream()
                            << "sparse vector " << count << " index "
                            << indexElem << " should be greater than 0"
                    };
                }
                index = static_cast<uint32_t>(intValue);
            } else if (
                indexElem.type() == BSONType::NumberLong ||
                indexElem.type() == BSONType::NumberDouble ||
                indexElem.type() == BSONType::NumberDecimal
            ) {
                auto longValue = indexElem.numberLong();
                if (longValue < 0) {
                    return {
                        ErrorCodes::TypeMismatch,
                        str::stream()
                            << "sparse vector " << count << " index "
                            << indexElem << " should be greater than 0"
                    };
                } else if (longValue > std::numeric_limits<uint32_t>::max()) {
                    return {
                        ErrorCodes::TypeMismatch,
                        str::stream()
                            << "sparse vector " << count << " index "
                            << indexElem << " is out of range"
                    };
                }
                index = static_cast<uint32_t>(longValue);
            } else {
                return {
                    ErrorCodes::TypeMismatch,
                    str::stream() << "sparse vector " << count << " index " <<
                        indexElem << " is not a number"
                };
            }
            if (vistedSet.contains(index)) {
                return {
                    ErrorCodes::TypeMismatch,
                    str::stream()
                        << "sparse vector " << count << " index "
                        << indexElem << " is duplicated"
                };
            }
            vistedSet.add(index);
        } else {
            return {
                ErrorCodes::TypeMismatch,
                str::stream() << "sub element " << count << " index is not found"
            };
        }
        if (iter.more()) {
            BSONElement valueElem = iter.next();
            if (!valueElem.isNumber()) {
                return {
                    ErrorCodes::TypeMismatch,
                    str::stream() << "sub element " << count << " value " <<
                        valueElem << " is not a number"
                };
            }
        } else {
            return {
                ErrorCodes::TypeMismatch,
                str::stream() << "sub element " << count << " value is not found"
            };
        }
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
