/**
 *    Copyright (C) 2025-present SequoiaDB Ltd.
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

#include "mongo/db/pipeline/vector_search/document_source_list_vector_indexes.h"

#include "mongo/bson/bsonobj.h"
#include "mongo/db/index/index_cache_manager.h"
#include "mongo/db/storage/durable_catalog.h"
#include "mongo/platform/basic.h"
#include "mongo/util/net/socket_utils.h"

namespace mongo {

REGISTER_DOCUMENT_SOURCE(
    listVectorIndexes,
    DocumentSourceListVectorIndexes::LiteParsed::parse,
    DocumentSourceListVectorIndexes::createFromBson,
    AllowedWithApiStrict::kNeverInVersion1
);

DocumentSourceListVectorIndexes::DocumentSourceListVectorIndexes(
    ListVectorIndexesSpec&& spec,
    const boost::intrusive_ptr<ExpressionContext>& pExpCtx
) : DocumentSource(kStageName, pExpCtx),
    _processName(getHostNameCachedAndPort()),
    _spec(std::move(spec)) {
}

Value DocumentSourceListVectorIndexes::serialize(const SerializationOptions& opts) const {
    return Value(DOC(getSourceName() << Document()));
}

boost::intrusive_ptr<DocumentSource> DocumentSourceListVectorIndexes::clone(
    const boost::intrusive_ptr<ExpressionContext>& newExpCtx) const {
    auto expCtx = newExpCtx ? newExpCtx : pExpCtx;
    return new DocumentSourceListVectorIndexes(ListVectorIndexesSpec(_spec), expCtx);
}

boost::intrusive_ptr<DocumentSource> DocumentSourceListVectorIndexes::createFromBson(
    BSONElement elem, const boost::intrusive_ptr<ExpressionContext>& pExpCtx) {
    ListVectorIndexesSpec spec;
    if (elem.type() == BSONType::Object) {
        spec = ListVectorIndexesSpec::parse(IDLParserErrorContext(kStageName), elem.Obj());
    }
    return new DocumentSourceListVectorIndexes(std::move(spec), pExpCtx);
}

DocumentSource::GetNextResult DocumentSourceListVectorIndexes::doGetNext() {
    if (_eof) {
        return GetNextResult::makeEOF();
    }
    if (_indexes.empty()) {
        _indexes = IndexCacheManager::get(pExpCtx->opCtx)->getIndexes();
        if (_indexes.empty()) {
            _eof = true;
            return GetNextResult::makeEOF();
        }
        _index = 0;
    }
    while (_index < _indexes.size()) {
        RecordId catalogId = _indexes[_index].first;
        std::string indexName = _indexes[_index].second;
        ++_index;
        auto entryRes = DurableCatalog::get(pExpCtx->opCtx)->checkAndGetEntry(catalogId);
        if (!entryRes) {
            continue;
        }
        auto ns = entryRes->nss;
        if (_spec.getNs()) {
            const auto& nsSpec = _spec.getNs();
            if (nsSpec->getDb()) {
                if (ns.db() != nsSpec->getDb()->toString()) {
                    continue;
                }
            }
            if (nsSpec->getColl()) {
                if (ns.coll() != nsSpec->getColl()->toString()) {
                    continue;
                }
            }
        }
        if (_spec.getIndex()) {
            if (indexName != _spec.getIndex()->toString()) {
                continue;
            }
        }
        auto docRes = pExpCtx->mongoProcessInterface->getIndexStats(
            pExpCtx->opCtx,
            ns,
            indexName,
            _processName,
            serverGlobalParams.clusterRole != ClusterRole::None,
            _spec.getDiagnostic()
        );
        if (docRes) {
            return std::move(docRes.value());
        }
    }
    _eof = true;
    return GetNextResult::makeEOF();
}

}  // namespace mongo
