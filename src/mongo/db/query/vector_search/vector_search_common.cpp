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

#include "mongo/db/query/vector_search/vector_search_common.h"
#include "boost/filesystem/operations.hpp"
#include "mongo/base/error_extra_info.h"
#include "mongo/bson/bsonelement.h"
#include "mongo/bson/bsonobj.h"

#include "mongo/base/string_data.h"
#include "mongo/db/index/index_descriptor.h"
#include "mongo/db/index_names.h"
#include "mongo/db/namespace_string.h"
#include "mongo/db/query/vector_search/hnswlib/space_ip.h"
#include "mongo/db/query/vector_search/hnswlib/space_l2.h"
#include "mongo/db/record_id.h"
#include "mongo/rpc/get_status_from_command_result.h"
#include "mongo/db/catalog/collection_catalog.h"
#include "mongo/util/uuid.h"
#include <cstddef>
#include <memory>
#include "mongo/db/create_indexes_gen.h"
#include "mongo/idl/idl_parser.h"
#include <string>


namespace mongo {
// HNSW index map
static std::map<std::string, std::shared_ptr<HNSWIndex>> hnswIndexes;

// Build vector from array in BSONElement
static std::shared_ptr<float[]> getVector(const BSONElement &array, int dim) {
    uassert(ErrorCodes::InternalError,
        str::stream() << "Type of specified path for vector index is not an array",
        array.type() == BSONType::Array);
    auto elems = array.Array();
    if ((size_t)dim != elems.size()) {
        // Ignore data that dimension is different from
        return nullptr;
    }
    std::shared_ptr<float[]> vec(new float[elems.size()]);
    auto i = 0;
    for (auto elem : elems) {
        if (BSONType::NumberInt == elem.type()) {
            vec[i++] = elem.numberInt();
        } else if (BSONType::NumberDouble == elem.type()) {
            vec[i++] = elem.Double();
        } else if (BSONType::NumberLong == elem.type()) {
            vec[i++] = elem.numberLong();
        } else {
            return nullptr;
        }
    }
    return vec;
}

static std::shared_ptr<hnswlib::SpaceInterface<float>> getSpace(
    mongo::VectorSimilarityEnum similarity, size_t dim) {
    // Set similarity
    std::shared_ptr<hnswlib::SpaceInterface<float>> space;
    if (VectorSimilarityEnum::EUCLIDEAN == similarity) {
        space = std::make_shared<hnswlib::L2Space>(dim);
    } else if (VectorSimilarityEnum::DOT_PRODUCT == similarity) {
        space = std::make_shared<hnswlib::InnerProductSpace>(dim);
    } else {
        uassert(ErrorCodes::InternalError,
            str::stream() << "'cosine' similarity is not supported yet", 0);
    }
    return space;
}

static void loadVectorIndexFromDiskFile(OperationContext* opCtx, const BSONObj& indexSpec, const UUID& uuid) {
    auto indexName = indexSpec.getStringField(IndexDescriptor::kIndexNameFieldName);
    auto hnswIndexFileName = uuid.toString() + "-" + indexName;
    std::string hnswPath = storageGlobalParams.dbpath + "/" + hnswIndexFileName + ".bin";
    // Check if HNSW index has been created
    uassert(ErrorCodes::InternalError,
        str::stream() << "Vector index data does not exist in disk",
        boost::filesystem::exists(hnswPath));

    uassert(ErrorCodes::InternalError,
        str::stream() << "Invalid vector index definition, no '"
                      << IndexDescriptor::kVectorSearchDefinitionFieldName
                      << "' field",
        indexSpec.hasField(IndexDescriptor::kVectorSearchDefinitionFieldName));

    auto vsdElem = indexSpec.getField(IndexDescriptor::kVectorSearchDefinitionFieldName);
    IDLParserErrorContext ctx("VectorSearchDefinition Parser");
    // Fetch dimension from 'vectorSearchDefinition'
    auto vsd = VectorSearchDefinition::parse(ctx, vsdElem.Obj());
    size_t dim = vsd.getNumDimensions();

    auto space = getSpace(vsd.getSimilarity(), dim);
    if (hnswIndexes.empty() || !(hnswIndexes.at(hnswIndexFileName))) {
        std::shared_ptr<HNSWIndex> algHNSW(new HNSWIndex(&(*space), hnswPath));
        uassert(ErrorCodes::InternalError,
            str::stream() << "Out of memory while building hnsw index", algHNSW);
        hnswIndexes.insert_or_assign(hnswIndexFileName, algHNSW);
        uassert(ErrorCodes::InternalError,
            str::stream() << "No vector indexes on current mongodb cluster",
            !hnswIndexes.empty());
    }
    // Check if HNSW index has been loaded
    uassert(ErrorCodes::InternalError,
        str::stream() << "Failed to load " << indexName << " vector index from disk",
        (!hnswIndexes.empty() && hnswIndexes.count(hnswIndexFileName)));
}

std::priority_queue<std::pair<float, hnswlib::labeltype>> searchKnn(OperationContext* opCtx,
    const NamespaceString& nss, const VectorSearchSpec &request) {
    std::string indexName = request.getIndex()->toString();
    const auto coll = 
        CollectionCatalog::get(opCtx)->lookupCollectionByNamespace(opCtx, nss);
    std::string hnswIndexFileName = coll->uuid().toString() + "-" + indexName;
    std::string hnswPath = storageGlobalParams.dbpath + "/" + hnswIndexFileName + ".bin";
    uassert(ErrorCodes::InternalError,
        str::stream() << "Vector index data does not exist in disk",
        boost::filesystem::exists(hnswPath));

    auto idxDesc = coll->getIndexCatalog()->findIndexByName(opCtx, indexName);
    uassert(ErrorCodes::InternalError,
        str::stream() << "No such vector index",
        (IndexType::INDEX_VECTOR == idxDesc->getIndexType()));
    auto indexSpec = idxDesc->infoObj();
    uassert(ErrorCodes::InternalError,
        str::stream() << "Invalid vector index definition, no '"
                      << IndexDescriptor::kVectorSearchDefinitionFieldName
                      << "' field",
        indexSpec.hasField(IndexDescriptor::kVectorSearchDefinitionFieldName));
    auto vsdElem = indexSpec.getField(IndexDescriptor::kVectorSearchDefinitionFieldName);
    IDLParserErrorContext ctx("VectorSearchDefinition Parser");
    // Fetch dimension from 'vectorSearchDefinition'
    auto vsd = VectorSearchDefinition::parse(ctx, vsdElem.Obj());
    size_t dim = vsd.getNumDimensions();

    auto space = getSpace(vsd.getSimilarity(), dim);
    if (hnswIndexes.empty() || !(hnswIndexes.at(hnswIndexFileName))) {
        std::shared_ptr<HNSWIndex> alg_hnsw(new HNSWIndex(&(*space), hnswPath));
        uassert(ErrorCodes::InternalError,
            str::stream() << "Out of memory while building hnsw index", alg_hnsw);
        hnswIndexes.insert_or_assign(hnswIndexFileName, alg_hnsw);
        uassert(ErrorCodes::InternalError,
            str::stream() << "No vector indexes on current mongodb cluster",
            !hnswIndexes.empty());
    }

    std::shared_ptr<HNSWIndex> hnsw_index = hnswIndexes.at(hnswIndexFileName);
    uassert(ErrorCodes::InternalError,
        str::stream() << "No vector index on " << hnswIndexFileName, hnsw_index);

    const std::vector<double> origVec = request.getQueryVector();
    // Check if dimension in query is the same with dimension in index definition
    uassert(ErrorCodes::InternalError,
        str::stream() << "Vector field is indexed with " << dim
                      << " dimensions but queried with " << origVec.size(),
        dim == origVec.size());

    std::unique_ptr<float []> vec(new float[origVec.size()]);
    uassert(ErrorCodes::InternalError,
        str::stream() << "Out of memory while executing searchKnn", vec);

    for (size_t i = 0; i < origVec.size(); i++) {
        vec[i] = origVec[i];
    }
    size_t numCandicates = request.getNumCandidates()->coerceToLong();
    return hnsw_index->searchKnn(vec.get(), numCandicates);
}

void createHNSWIndex(OperationContext* opCtx, const IndexBuildBlock &indexDef) {
    const BSONObj indexSpec = indexDef.getSpec();
    const BSONElement vsdElem = indexSpec.getField(IndexDescriptor::kVectorSearchDefinitionFieldName);
    IDLParserErrorContext ctx("VectorSearchDefinition Parser");
    // Get and parse definition
    auto vsd = VectorSearchDefinition::parse(ctx, vsdElem.Obj());

    // Start to build hnsw index
    int max_elements = 10000;   // Maximum number of elements, should be known beforehand
    int M = 16;                 // Tightly connected with internal dimensionality of the data
                                // strongly affects the memory consumption
    int ef_construction = 200;  // Controls index search speed/build speed tradeoff

    // Initialize index
    auto space = getSpace(vsd.getSimilarity(), vsd.getNumDimensions());
    std::shared_ptr<HNSWIndex> alg_hnsw(new HNSWIndex(space.get(), max_elements, M, ef_construction));
    uassert(ErrorCodes::InternalError,
        str::stream() << "Out of memory while building hnsw index", alg_hnsw);
    const auto coll = 
        CollectionCatalog::get(opCtx)->lookupCollectionByNamespace(opCtx, indexDef.getNss());

    // Vector index file name format: Collection UUID + "-" + indexName
    auto hnswIndexFileName = coll->uuid().toString() + "-" + indexDef.getIndexName();
    hnswIndexes.insert_or_assign(hnswIndexFileName, alg_hnsw);
}

void saveHNSWIndexData(OperationContext* opCtx, const IndexBuildBlock &indexDef) {
    auto indexName = indexDef.getIndexName();
    auto coll =
        CollectionCatalog::get(opCtx)->lookupCollectionByNamespace(opCtx, indexDef.getNss());
    auto hnswIndexFileName = coll->uuid().toString() + "-" + indexName;
    // Check if HNSW index has been created
    uassert(ErrorCodes::InternalError,
        str::stream() << "HNSW index " << indexName << " does not exist in cache",
        (!hnswIndexes.empty() && hnswIndexes.count(hnswIndexFileName)));

    std::string hnswPath = storageGlobalParams.dbpath + "/" + hnswIndexFileName + ".bin";
    std::shared_ptr<HNSWIndex> hnswIndex = hnswIndexes.at(hnswIndexFileName);
    hnswIndex->saveIndex(hnswPath);
    uassert(ErrorCodes::InternalError,
        str::stream() << "Failed to save vector index data",
        boost::filesystem::exists(hnswPath));
}

void addHNSWIndexRecord(OperationContext* opCtx, const BSONObj& record,
    const IndexDescriptor *indexDesc, const UUID& uuid, const RecordId &loc) {
    auto indexSpec = indexDesc->infoObj();
    auto indexName = indexDesc->indexName();
    auto hnswIndexFileName = uuid.toString() + "-" + indexName;
    // Load vector index from disk
    if (hnswIndexes.empty() || 0 == hnswIndexes.count(hnswIndexFileName)) {
        loadVectorIndexFromDiskFile(opCtx, indexSpec, uuid);
    }
    std::shared_ptr<HNSWIndex> hnswIndex = hnswIndexes.at(hnswIndexFileName);
    const BSONElement vsdElem = indexSpec.getField(IndexDescriptor::kVectorSearchDefinitionFieldName);

    // Get path from keyPattern
    auto keyPattern = indexDesc->keyPattern();
    const std::string path = keyPattern.firstElementFieldName();
    uassert(ErrorCodes::EmptyFieldName,
        str::stream() << "No '" << path << "' field in record with RecordID: " << loc,
        !path.empty() && record.hasField(path));

    // Make sure that path field is array
    auto pathVector = record.getField(path);
    if (pathVector.type() != BSONType::Array) {
        // Ignore data which is not vector
        return ;
    }

    IDLParserErrorContext ctx("VectorSearchDefinition Parser");
    // Get and parse definition
    VectorSearchDefinition vsd = VectorSearchDefinition::parse(ctx, vsdElem.Obj());

    // Get vector from record
    size_t dim = vsd.getNumDimensions();
    auto data = getVector(pathVector, dim);
    // Add vector from Record into hnsw index
    if (data) {
        hnswIndex->addPoint(data.get(), loc.getLong());
    }
}

void updateHNSWIndexRecord(OperationContext* opCtx, const BSONObj& oldDoc,
                           const BSONObj& newDoc, const IndexDescriptor *indexDesc,
                           const UUID& uuid, const RecordId &loc) {
    // Check if vector index need to be updated
    // Get path from keyPattern
    auto keyPattern = indexDesc->keyPattern();
    const std::string path = keyPattern.firstElementFieldName();
    uassert(ErrorCodes::EmptyFieldName,
        str::stream() << "No definition in 'key' field", !path.empty());

    auto indexName = indexDesc->indexName();
    auto hnswIndexFileName = uuid.toString() + "-" + indexName;

    // Load vector index from disk
    if (hnswIndexes.empty() || 0 == hnswIndexes.count(hnswIndexFileName)) {
        loadVectorIndexFromDiskFile(opCtx, indexDesc->infoObj(), uuid);
    }

    if (!oldDoc.hasField(path) && !newDoc.hasField(path)) {
        // Update does not involve vector index fields
        return ;
    } else if (oldDoc.hasField(path) && newDoc.hasField(path)) {
    }
}

void deleteHNSWIndexRecord(OperationContext* opCtx, const UUID& uuid,
                           const IndexDescriptor *indexDesc, const RecordId &loc) {
    auto indexName = indexDesc->indexName();
    auto hnswIndexFileName = uuid.toString() + "-" + indexName;
    // Load vector index from disk
    if (hnswIndexes.empty() || 0 == hnswIndexes.count(hnswIndexFileName)) {
        loadVectorIndexFromDiskFile(opCtx, indexDesc->infoObj(), uuid);
    }

    std::shared_ptr<HNSWIndex> hnswIndex = hnswIndexes.at(hnswIndexFileName);
    hnswlib::labeltype label = loc.getLong();
    hnswIndex->markDelete(label);
}

void dropHNSWIndexData(OperationContext* opCtx, const UUID& uuid, const StringData &indexName) {
    auto hnswIndexFileName = uuid.toString() + '-' + indexName;
    auto hnswPath= storageGlobalParams.dbpath + "/" + hnswIndexFileName + ".bin";

    boost::system::error_code errCode;
    boost::filesystem::remove(hnswPath, errCode);
    uassert(ErrorCodes::InternalError,
        str::stream() << "Failed to drop vector index data, error message: "
                      << errCode.message(),
        !errCode);

    hnswIndexes.erase(hnswIndexFileName);
    uassert(ErrorCodes::InternalError,
        str::stream() << "Failed to remove vector index data in memory",
        hnswIndexes.count(hnswIndexFileName) == 0);
}
}  // namespace mongo
