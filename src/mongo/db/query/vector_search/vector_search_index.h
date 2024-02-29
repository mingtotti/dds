/**
 *    Copyright (C) 2023-present MongoDB, Inc.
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
#pragma once

#include "mongo/base/status.h"
#include "mongo/base/string_data.h"
#include "mongo/bson/bsonobj.h"
#include "mongo/db/namespace_string.h"
#include "mongo/db/operation_context.h"
#include "mongo/db/query/vector_search/hnswlib/hnswalg.h"
#include "mongo/db/query/vector_search/hnswlib/hnswlib.h"
#include "mongo/db/record_id.h"
#include "mongo/db/storage/recovery_unit.h"
#include "mongo/util/assert_util_core.h"
#include "mongo/util/uuid.h"
#include "mongo/db/query/vector_search/document_source_vector_search_gen.h"
#include "mongo/db/query/vector_search/hnswlib/hnswlib.h"
#include "mongo/db/create_indexes_gen.h"
#include <boost/filesystem/operations.hpp>
#include <cstddef>
#include <memory>
#include <set>

namespace mongo {
using VectorSearchResults = std::priority_queue<std::pair<float, hnswlib::labeltype>>;
class IndexDescriptor;
class IndexCatalogEntry;

class VectorSearchIndex {
public:
    VectorSearchIndex() = default;
    virtual ~VectorSearchIndex() = default;

    // Make a vector search index
    static std::unique_ptr<VectorSearchIndex> make(OperationContext* opCtx,
        const NamespaceString& nss , const IndexDescriptor *desc);

    virtual Status insert(OperationContext* opCtx, const BSONObj& record,
        const IndexDescriptor *indexDesc, const RecordId &loc) = 0;

    virtual Status update(OperationContext* opCtx, const BSONObj& oldDoc,
        const BSONObj& newDoc, const IndexDescriptor *indexDesc,
        const RecordId &loc) = 0;

    virtual Status remove(OperationContext* opCtx, const BSONObj& record,
        const IndexDescriptor *indexDesc, const RecordId &loc) = 0;

    virtual VectorSearchResults searchKnn(OperationContext* opCtx,
        const NamespaceString& nss, const VectorSearchSpec& vss) = 0;
};

using HNSWVectorSearchIndex = hnswlib::HierarchicalNSW<float>;
class HNSWVectorSearchIndexImpl : public VectorSearchIndex {
public:
    HNSWVectorSearchIndexImpl(OperationContext* opCtx,
        const NamespaceString& nss , const IndexDescriptor *desc);
    HNSWVectorSearchIndexImpl() = default;
    ~HNSWVectorSearchIndexImpl() = default;

    Status insert(OperationContext* opCtx, const BSONObj& record,
        const IndexDescriptor *indexDesc, const RecordId &loc) override;

    Status update(OperationContext* opCtx, const BSONObj& oldDoc,
        const BSONObj& newDoc, const IndexDescriptor *indexDesc,
        const RecordId &loc) override;

    Status remove(OperationContext* opCtx, const BSONObj& record,
        const IndexDescriptor *indexDesc, const RecordId &loc) override;

    void updateCreatedTS(OperationContext* opCtx, hnswlib::tableint nodeID, time_t ts);

    void updateCreatedTS(OperationContext* opCtx,
        const std::set<std::size_t>& nodeIDSet, time_t ts);

    void updateDeletedTS(OperationContext* opCtx, hnswlib::tableint nodeID, time_t ts);

    void updateDeletedTS(OperationContext* opCtx,
        const std::set<std::size_t>& nodeIDSet, time_t ts);

    VectorSearchResults searchKnn(OperationContext* opCtx,
        const NamespaceString& nss, const VectorSearchSpec& vss) override;

    size_t getCurrentElementCount() {
        return _vectorIndex->getCurrentElementCount();
    }

    size_t getDeletedCount() {
        return _vectorIndex->getDeletedCount();
    }

    // Get hnsw index stats
    BSONObj getStats();

private:
    // Memory structure of HNSW algorithm
    std::shared_ptr<HNSWVectorSearchIndex> _vectorIndex;
    // NamespaceString of current table
    NamespaceString _nss;
    // Index name
    std::string _indexName;
    // Path of HNSW vector index
    std::string _path;
    // UUID of current index, used to name index file
    std::string _uuid;
    // Dimension of current vector search index
    size_t _dim;
    // Similarity of vector index
    mongo::VectorSimilarityEnum _similarity;
    const IndexDescriptor *_desc = nullptr;
};

// Pending changes for vector search index
class VectorSearchIndexChange : public RecoveryUnit::Change {
public:
    void commit(boost::optional<Timestamp> commitTime) override;
    void rollback() override {
        _createdNodeIDSets.clear();
        _deletedNodeIDSets.clear();
    }

    void addCreatedNodeID(IndexCatalogEntry *entry, const hnswlib::tableint &nodeID);
    void addDeletedNodeID(IndexCatalogEntry *entry, const hnswlib::tableint &nodeID);

    std::set<hnswlib::labeltype> getCreatedNodeIDSet(IndexCatalogEntry *entry) {
        std::set<hnswlib::labeltype> res;
        if (_createdNodeIDSets.find(entry) != _createdNodeIDSets.end()) {
            res = _createdNodeIDSets.at(entry);
        }
        return res;
    }

    std::set<hnswlib::labeltype> getDeletedNodeIDSet(IndexCatalogEntry *entry) {
        std::set<hnswlib::labeltype> res;
        if (_deletedNodeIDSets.find(entry) != _deletedNodeIDSets.end()) {
            res = _deletedNodeIDSets.at(entry);
        }
        return res;
    }

private:
    std::map<IndexCatalogEntry*, std::set<size_t>> _createdNodeIDSets;
    std::map<IndexCatalogEntry*, std::set<size_t>> _deletedNodeIDSets;
};

// Update vector search index 'create_ts' and 'deleted_ts' in non-transaction mode
void updateVectorSearchIndexTS(const CollectionPtr& collPtr, OperationContext* opCtx,
                               const NamespaceString& nss, const Timestamp& ts);
}  // namespace mongo
