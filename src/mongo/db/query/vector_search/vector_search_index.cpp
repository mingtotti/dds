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
#include "mongo/bson/bsonobjbuilder.h"
#include "mongo/db/operation_context.h"
#define MONGO_LOGV2_DEFAULT_COMPONENT ::mongo::logv2::LogComponent::kDefault

#include "mongo/base/status.h"
#include "mongo/bson/timestamp.h"
#include "mongo/db/query/vector_search/document_source_vector_search_gen.h"
#include "boost/filesystem/operations.hpp"
#include "boost/thread/lock_types.hpp"
#include "boost/thread/pthread/shared_mutex.hpp"
#include "mongo/base/error_extra_info.h"
#include "mongo/bson/bsonelement.h"
#include "mongo/bson/bsonobj.h"

#include "mongo/base/string_data.h"
#include "mongo/bson/bsontypes.h"
#include "mongo/db/index/index_descriptor.h"
#include "mongo/db/index_names.h"
#include "mongo/db/namespace_string.h"
#include "mongo/db/query/vector_search/hnswlib/space_ip.h"
#include "mongo/db/query/vector_search/hnswlib/space_l2.h"
#include "mongo/db/query/vector_search/vector_search_index.h"
#include "mongo/db/record_id.h"
#include "mongo/rpc/get_status_from_command_result.h"
#include "mongo/db/catalog/collection_catalog.h"
#include "mongo/s/client/shard.h"
#include "mongo/util/assert_util_core.h"
#include "mongo/util/time_support.h"
#include "mongo/util/uuid.h"
#include <cstddef>
#include <ctime>
#include <exception>
#include <memory>
#include "mongo/db/create_indexes_gen.h"
#include "mongo/idl/idl_parser.h"
#include "mongo/db/transaction_participant.h"
#include "mongo/logv2/log.h"
#include <string>

namespace mongo {

static inline void setNodesCreateTS(const IndexCatalogEntry *entry,
    const std::set<size_t> &nodeIDSet, const Timestamp& ts) {
    invariant(entry);
    HNSWVectorSearchIndexImpl* hnswIndex =
        ((HNSWVectorSearchIndexImpl*)entry->vectorSearchIndex().get());
    hnswIndex->updateCreatedTS(nullptr, nodeIDSet, ts.asInt64());
}

static inline void setNodesDeletedTS(const IndexCatalogEntry *entry,
    const std::set<size_t> &nodeIDSet, const Timestamp& ts) {
    invariant(entry);
    HNSWVectorSearchIndexImpl* hnswIndex =
        ((HNSWVectorSearchIndexImpl*)entry->vectorSearchIndex().get());
    hnswIndex->updateDeletedTS(nullptr, nodeIDSet, ts.asInt64());
}

void updateVectorSearchIndexTS(const CollectionPtr& collPtr,
    OperationContext* opCtx, const NamespaceString& nss, const Timestamp& ts) {
    if (nullptr == collPtr.get()) {
        return ;
    }

    auto indexCatalog = collPtr->getIndexCatalog();
    if (nullptr == indexCatalog) {
        return ;
    }

    auto createdNodeIDSets = opCtx->getCreatedNodeIDSets();
    auto deletedNodeIDSets = opCtx->getDeletedNodeIDSets();

    for (const auto &elem : createdNodeIDSets) {
        auto entry = elem.first;
        const auto &nodeIDSet =  elem.second;
        if (nodeIDSet.empty()) {
            continue;
        }
        setNodesCreateTS(entry, nodeIDSet, ts);
    }

    for (const auto &elem : deletedNodeIDSets) {
        auto entry = elem.first;
        const auto &nodeIDSet = elem.second;
        if (nodeIDSet.empty()) {
            continue;
        }
        setNodesDeletedTS(entry, nodeIDSet, ts);
    }
}

// Build vector from array in BSONElement
static std::shared_ptr<float[]> getVector(const std::vector<BSONElement>& array) {
    std::shared_ptr<float[]> vec(new float[array.size()]);
    uassert(ErrorCodes::InternalError,
            str::stream() << "Out of memory while getting vector from BSON array", vec);

    auto i = 0;
    for (auto elem : array) {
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
    } else if (VectorSimilarityEnum::COSINE == similarity) {
        space = std::make_shared<hnswlib::CosineSpace>(dim);
    } else if (VectorSimilarityEnum::DOT_PRODUCT == similarity) {
        space = std::make_shared<hnswlib::InnerProductSpace>(dim);
    } else {
        uassert(ErrorCodes::InternalError,
            str::stream() << "'cosine' similarity is not supported yet", 0);
    }
    return space;
}

// Build vector index by arguments
std::unique_ptr<VectorSearchIndex> VectorSearchIndex::make(OperationContext* opCtx,
        const NamespaceString& nss , const IndexDescriptor *desc) {
    return std::make_unique<HNSWVectorSearchIndexImpl>(opCtx, nss, desc);
}

HNSWVectorSearchIndexImpl::HNSWVectorSearchIndexImpl(OperationContext* opCtx,
        const NamespaceString& nss , const IndexDescriptor *desc) {
    // Initialize nss and index name
    _nss = nss;
    _indexName = desc->indexName();

    // Initialize dimension and similarity
    auto infoObj = desc->infoObj();
    BSONElement vsdElem = infoObj.getField(IndexDescriptor::kVectorSearchDefinitionFieldName);
    invariant(vsdElem);
    auto def = vsdElem.Obj().getOwned();
    IDLParserErrorContext ctx("VectorSearchDefinition Parser");
    // Get and parse vector search definition
    VectorSearchDefinition vsd = VectorSearchDefinition::parse(ctx, def);
    _dim = vsd.getNumDimensions();
    _similarity = vsd.getSimilarity();
    
    // Initialize 'path', there should be only one field in VectorSearch definition
    auto keyPattern = desc->keyPattern();
    invariant(1 == keyPattern.nFields());
    _path = keyPattern.firstElementFieldName();

    // Try to load HNSW index from local disk file
    auto catalog = CollectionCatalog::get(opCtx);
    auto coll = catalog->lookupCollectionByNamespace(opCtx, _nss);
    _uuid = coll->uuid().toString();
    auto hnswIndexFileName = _uuid + "-" + _indexName;
    std::string hnswPath = storageGlobalParams.dbpath + "/" + hnswIndexFileName + ".bin";
    auto space = getSpace(vsd.getSimilarity(), _dim);
    if (boost::filesystem::exists(hnswPath)) {
        _vectorIndex = std::make_shared<HNSWVectorSearchIndex>(&(*space), hnswPath);
    } else {
        // Maximum number of elements, should be known beforehand
        int max_elements = 1000000;
        _vectorIndex = std::make_shared<HNSWVectorSearchIndex>(space.get(), max_elements,
            vsd.getM(), vsd.getEf_construction());
    }
    _desc = desc;
}

Status HNSWVectorSearchIndexImpl::insert(OperationContext* opCtx, const BSONObj& record,
        const IndexDescriptor *indexDesc, const RecordId &loc) {
    invariant(!_path.empty());
    invariant(_dim > 0 && _vectorIndex);
    // Ignore record without 'path' field
    if (!record.hasField(_path)) {
        return Status::OK();
    }

    // Ignore record which 'path' field is not an array
    auto pathElem = record.getField(_path);
    if (pathElem.type() != BSONType::Array) {
        return Status::OK();
    }

    // Ignore record which dimension is not equal to dimension in definition
    auto pathVector = pathElem.Array();
    if (_dim != pathVector.size()) {
        return Status::OK();
    }

    // Build vector from 'path' element
    auto data = getVector(pathVector);

    // Add vector into hnsw index
    invariant(_desc);
    auto entry = _desc->getEntry();
    auto recoveryUnit = opCtx->recoveryUnit();
    if (data) {
        _vectorIndex->addPoint(data.get(), loc.getLong());
        auto nodeID = _vectorIndex->getInsertedInternalIdByLabel(loc.getLong());
        if (recoveryUnit->hasRegisteredChangeForVectorSearch()) {
            VectorSearchIndexChange *idxChange =
                (VectorSearchIndexChange*)(recoveryUnit->getChangeForVectorSearch());
            idxChange->addCreatedNodeID(entry, nodeID);
        } else {
            opCtx->addCreatedNodeID(entry, nodeID);
        }
    }
    return Status::OK();
}

Status HNSWVectorSearchIndexImpl::update(OperationContext* opCtx, const BSONObj& oldDoc,
        const BSONObj& newDoc, const IndexDescriptor *indexDesc, const RecordId &loc) {
    auto retStatus = remove(opCtx, oldDoc, indexDesc, loc);
    retStatus = insert(opCtx, newDoc, indexDesc, loc);
    return Status::OK();
}

Status HNSWVectorSearchIndexImpl::remove(OperationContext* opCtx, const BSONObj& record,
        const IndexDescriptor *indexDesc, const RecordId &loc) {
    invariant(!_path.empty() && !_uuid.empty());
    invariant(_dim > 0 && _vectorIndex);
    // Ignore record without 'path' field
    if (!record.hasField(_path)) {
        return Status::OK();
    }

    // Ignore record which 'path' field is not an array
    auto pathElem = record.getField(_path);
    if (pathElem.type() != BSONType::Array) {
        return Status::OK();
    }

    // Ignore record which dimension is not equal to dimension in definition
    auto pathVector = pathElem.Array();
    if (_dim != pathVector.size()) {
        return Status::OK();
    }

    try {
        invariant(_desc);
        auto entry = _desc->getEntry();
        auto recoveryUnit = opCtx->recoveryUnit();
        std::set<size_t> createdLabelSet;
        if (recoveryUnit->hasRegisteredChangeForVectorSearch()) {
            // For multi-doc transaction mode
            RecoveryUnit::Change *change = recoveryUnit->getChangeForVectorSearch();
            createdLabelSet = ((VectorSearchIndexChange*)change)->getCreatedNodeIDSet(entry);
        } else { // Non-transaction mode
            auto createdNodeIDSets = opCtx->getCreatedNodeIDSets();
            if (createdNodeIDSets.find(entry) != createdNodeIDSets.end()) {
                createdLabelSet = createdNodeIDSets.at(entry);
            }
        }

        hnswlib::tableint nodeID = _vectorIndex->getDeletedInternalIdByLabel(loc.getLong());
        if (createdLabelSet.find(nodeID) == createdLabelSet.end()) {
            // Not records by previous insert operations
            nodeID = _vectorIndex->getFisrtNormalInternalIdByLabel(loc.getLong());
        }
        if (recoveryUnit->hasRegisteredChangeForVectorSearch()) {
            VectorSearchIndexChange *idxChange =
                (VectorSearchIndexChange*)(recoveryUnit->getChangeForVectorSearch());
            idxChange->addDeletedNodeID(entry, nodeID);
        } else {
            opCtx->addDeletedNodeID(entry, nodeID);
        }
    } catch (std::exception& e) {
        // Ignore mark delete exception
    }
    return Status::OK();
}

BSONObj HNSWVectorSearchIndexImpl::getStats() {
    BSONObj stats;
    invariant(!_path.empty() && !_uuid.empty());
    invariant(_dim > 0 && _vectorIndex);

    try {
        BSONObjBuilder builder;
        builder.append("totalRecords",
                       (long long) _vectorIndex->getCurrentElementCount());
        builder.append("markedDeletedRecords",
                       (long long) _vectorIndex->getDeletedCount());
        builder.append("maxLevel", (long long)_vectorIndex->getMaxLevel());
        builder.append("recordSize", (long long)_vectorIndex->getElementMemorySize());
        builder.append("level0RecordsSize", (long long)_vectorIndex->getLevel0MemorySize());
        stats = builder.obj();
    } catch (std::exception &e) {
        LOGV2_ERROR(5000003,
            "Failed to get HNSW index stats, unexpected error: {exception}",
            "exception"_attr = e.what());
    }
    return stats;
}

void HNSWVectorSearchIndexImpl::updateCreatedTS(OperationContext* opCtx,
    hnswlib::tableint nodeID, time_t ts) {
    _vectorIndex->setCreatedTS(nodeID, ts);
}

void HNSWVectorSearchIndexImpl::updateCreatedTS(OperationContext* opCtx,
    const std::set<std::size_t>& nodeIDSet, time_t ts) {
    for (auto &nodeID : nodeIDSet) {
        _vectorIndex->setCreatedTS(nodeID, ts);
    }
}

void HNSWVectorSearchIndexImpl::updateDeletedTS(OperationContext* opCtx,
    hnswlib::tableint nodeID, time_t ts) {
    try {
        _vectorIndex->setDeletedTS(nodeID, ts);
    } catch (std::exception &e) {
        LOGV2_ERROR(5000002,
                    "Failed to setDeletedTS for nodeID {nodeID} with timestamp "
                    "{timestamp}, unexpected error: {exception}",
                    "nodeID"_attr = nodeID, "timestamp"_attr = ts,
                    "exception"_attr = storageGlobalParams.engine);
    }
}

void HNSWVectorSearchIndexImpl::updateDeletedTS(OperationContext* opCtx,
    const std::set<std::size_t>& nodeIDSet, time_t ts) {
    for (auto nodeID : nodeIDSet) {
        updateDeletedTS(opCtx, nodeID, ts);
    }
}

VectorSearchResults HNSWVectorSearchIndexImpl::searchKnn(OperationContext* opCtx,
    const NamespaceString& nss, const VectorSearchSpec& vss) {
    const std::vector<double> queryVector = vss.getQueryVector();
    // Check if dimension in query is the same with dimension in index definition
    uassert(ErrorCodes::InternalError,
        str::stream() << "Vector field is indexed with " << _dim
                      << " dimensions but queried with " << queryVector.size(),
        _dim == queryVector.size());

    std::unique_ptr<float []> vec(new float[queryVector.size()]);
    uassert(ErrorCodes::InternalError,
        str::stream() << "Out of memory while executing searchKnn", vec);

    for (size_t i = 0; i < queryVector.size(); i++) {
        vec[i] = queryVector[i];
    }
    size_t numCandicates = vss.getNumCandidates()->coerceToLong();
    std::set<size_t> createdLabelSet, deletedLabelSet;

    invariant(_desc);
    auto entry = _desc->getEntry();
    if (opCtx->recoveryUnit()->hasRegisteredChangeForVectorSearch()) {
        // For multi-doc transaction mode
        RecoveryUnit::Change *change = opCtx->recoveryUnit()->getChangeForVectorSearch();
        createdLabelSet = ((VectorSearchIndexChange*)change)->getCreatedNodeIDSet(entry);
        deletedLabelSet = ((VectorSearchIndexChange*)change)->getDeletedNodeIDSet(entry);
    } else { // Non-transaction mode
        auto createdNodeIDSets = opCtx->getCreatedNodeIDSets();
        auto deletedNodeIDSets = opCtx->getDeletedNodeIDSets();
        if (createdNodeIDSets.find(entry) != createdNodeIDSets.end()) {
            createdLabelSet = createdNodeIDSets.at(entry);
        }
        if (deletedNodeIDSets.find(entry) != deletedNodeIDSets.end()) {
            deletedLabelSet = deletedNodeIDSets.at(entry);
        }
    }

    Timestamp now(Date_t::now());
    auto ts = opCtx->recoveryUnit()->getPointInTimeReadTimestamp(opCtx).value_or(now);
    auto res = _vectorIndex->searchKnn(vec.get(), numCandicates,
        createdLabelSet, deletedLabelSet, ts.asInt64());

    // Perform limit
    size_t limit = vss.getLimit().coerceToLong();
    while (res.size() > limit) {
        res.pop();
    }
    return res;
}

void VectorSearchIndexChange::commit(boost::optional<Timestamp> ts) {
    Timestamp now(Date_t::now());
    for (const auto &entry : _createdNodeIDSets) {
        setNodesCreateTS(entry.first, entry.second, now);
    }

    for (const auto &entry : _deletedNodeIDSets) {
        setNodesDeletedTS(entry.first, entry.second, now);
    }

    _createdNodeIDSets.clear();
    _deletedNodeIDSets.clear();
}

void VectorSearchIndexChange::addCreatedNodeID(IndexCatalogEntry *entry,
    const hnswlib::tableint &nodeID) {
    if (_createdNodeIDSets.find(entry) == _createdNodeIDSets.end()) {
        _createdNodeIDSets.insert(std::make_pair(entry, std::set<size_t>{nodeID}));
    } else {
        _createdNodeIDSets.at(entry).insert(nodeID);
    }
}

void VectorSearchIndexChange::addDeletedNodeID(IndexCatalogEntry *entry,
    const hnswlib::tableint &nodeID) {
    if (_deletedNodeIDSets.find(entry) == _deletedNodeIDSets.end()) {
        _deletedNodeIDSets.insert(std::make_pair(entry, std::set<size_t>{nodeID}));
    } else {
        _deletedNodeIDSets.at(entry).insert(nodeID);
    }
}
}  // namespace mongo
