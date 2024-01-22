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

#include "mongo/base/string_data.h"
#include "mongo/bson/bsonobj.h"
#include "mongo/db/index/index_descriptor.h"
#include "mongo/db/namespace_string.h"
#include "mongo/db/operation_context.h"
#include "mongo/util/uuid.h"
#include "mongo/db/query/vector_search/document_source_vector_search_gen.h"
#include "mongo/db/query/vector_search/hnswlib/hnswlib.h"
#include "mongo/db/catalog/index_build_block.h"
#include "mongo/db/create_indexes_gen.h"
#include <memory>

using HNSWIndex = hnswlib::HierarchicalNSW<float>;
namespace mongo {
std::priority_queue<std::pair<float, hnswlib::labeltype>> searchKnn(OperationContext* opCtx,
    const NamespaceString& nss, const VectorSearchSpec &request);

float getVectorSearchScore(const std::vector<BSONElement> &array,
                           const std::vector<double> &v2,
                           mongo::VectorSimilarityEnum similarity);

void loadVectorIndexFromDiskFile(const UUID& uuid, const BSONObj& indexSpec);

void createHNSWIndex(OperationContext* opCtx, const IndexBuildBlock &indexDef);

void saveHNSWIndexData(OperationContext* opCtx, const StringData& indexName, const UUID& uuid);

void addHNSWIndexRecord(OperationContext* opCtx, const BSONObj& record,
                        const IndexDescriptor *indexDesc,
                        const UUID& uuid, const RecordId &loc);

void updateHNSWIndexRecord(OperationContext* opCtx, const BSONObj& oldDoc,
                           const BSONObj& newDoc, const IndexDescriptor *indexDesc,
                           const UUID& uuid, const RecordId &loc);

void deleteHNSWIndexRecord(OperationContext* opCtx, const UUID& uuid, const BSONObj& record,
                           const IndexDescriptor *indexDesc, const RecordId &loc);

void dropHNSWIndexData(OperationContext* opCtx, const UUID& uuid, const StringData &indexName);
}  // namespace mongo
