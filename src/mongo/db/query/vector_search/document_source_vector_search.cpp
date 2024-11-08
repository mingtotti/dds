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


#define MONGO_LOGV2_DEFAULT_COMPONENT ::mongo::logv2::LogComponent::kQuery

#include "mongo/db/query/vector_search/document_source_vector_search.h"
#include "mongo/db/query/vector_search/document_source_vector_search_gen.h"

#include <memory>

#include "mongo/idl/idl_parser.h"
#include "mongo/base/string_data.h"
#include "mongo/bson/bsonobj.h"
#include "mongo/bson/bsontypes.h"
#include "mongo/db/catalog/collection_catalog.h"
#include "mongo/db/create_indexes_gen.h"
#include "mongo/db/db_raii.h"
#include "mongo/db/pipeline/skip_and_limit.h"
#include "mongo/db/query/collection_query_info.h"
#include "mongo/db/query/vector_search/filter_validator.h"
#include "mongo/db/s/operation_sharding_state.h"

namespace mongo {

using boost::intrusive_ptr;
using executor::RemoteCommandRequest;
using executor::TaskExecutorCursor;

REGISTER_DOCUMENT_SOURCE(vectorSearch,
                         LiteParsedDocumentSourceDefault::parse,
                         DocumentSourceVectorSearch::createFromBson,
                         AllowedWithApiStrict::kNeverInVersion1)

DocumentSourceVectorSearch::DocumentSourceVectorSearch(
    VectorSearchSpec&& request,
    const boost::intrusive_ptr<ExpressionContext>& expCtx)
    : DocumentSource(kStageName, expCtx),
      _request(std::move(request)),
      _filterExpr(_request.getFilter()
                        ? uassertStatusOK(MatchExpressionParser::parse(
                            *_request.getFilter(), pExpCtx))
                        : nullptr),
      _limit(_request.getLimit().coerceToLong()) {
    if (_filterExpr) {
        validateVectorSearchFilter(_filterExpr.get());
    }
}

Value DocumentSourceVectorSearch::serialize(const SerializationOptions& opts) const {
    // First, serialize the IDL struct.
    auto baseObj = [&] {
        BSONObjBuilder builder;
        _request.serialize(&builder);
        return builder.obj();
    }();

    // IDL serialization doesn't maintain the 'double' type of the array contents so we need to
    // override it.
    baseObj = baseObj.addFields(
        BSON(VectorSearchSpec::kQueryVectorFieldName << _request.getQueryVector()));

    // IDL doesn't know how to shapify 'limit', serialize it explicitly.
    baseObj = baseObj.addFields(
        BSON(VectorSearchSpec::kLimitFieldName << _request.getLimit().coerceToLong()));

    // IDL doesn't know how to shapify 'numCandidates'; if it exists, serialize it explicitly.
    if (_request.getNumCandidates()) {
        baseObj = baseObj.addFields(
            BSON(VectorSearchSpec::kNumCandidatesFieldName
                 << _request.getNumCandidates()->coerceToLong()));
    }

    if (_filterExpr) {
        // We need to serialize the parsed match expression rather than the generic BSON object to
        // correctly handle keywords.
        baseObj = baseObj.addFields(
            BSON(VectorSearchSpec::kFilterFieldName << _filterExpr->serialize()));
    }

    // We don't want mongos to make a remote call to mongot even though it can generate explain
    // output.
    if (pExpCtx->inMongos) {
        return Value(Document{{kStageName, baseObj}});
    }

    // TODO: set explain information
    BSONObj explainInfo = _explainResponse;

    baseObj = baseObj.addFields(BSON("explain" << explainInfo));
    return Value(Document{{kStageName, baseObj}});
}

boost::optional<BSONObj> DocumentSourceVectorSearch::getNext() {
    try {
        boost::optional<BSONObj> obj;
        while (_results && !_results->empty() && _collCursor && _searchContext->needFetch()) {
            auto res = _results.value().top();
            double score = res.first;
            RecordId rid = res.second;
            // Get one record by RecordID
            boost::optional<Record> rec = _collCursor->seekExact(rid);
            auto resObj = rec.value().data.toBson();

            if (_filterExpr) {
                if (!_filterExpr->matchesBSON(resObj)) {
                    _results.value().pop();
                    _searchContext->markFiltered(1);
                    continue;
                }
            }

            BSONObjBuilder builder;
            builder.appendElements(resObj);
            builder.append("$vectorSearchScore", score);
            obj = builder.obj();
            _results.value().pop();
            _searchContext->markFetched(1);
            break;
        }
        return obj;
    } catch (DBException& ex) {
        ex.addContext("Failed to get records from query results of vector index");
        throw;
    }
}

DocumentSource::GetNextResult DocumentSourceVectorSearch::doGetNext() {
    // Return EOF if pExpCtx->uuid is unset here; the collection we are searching over has not been
    // created yet.
    if (!pExpCtx->uuid) {
        return DocumentSource::GetNextResult::makeEOF();
    }

    while (true) {
        // Get RecordIds from vector index
        if (!_results) {
            pExpCtx->opCtx->recoveryUnit()->preallocateSnapshot();
            AutoGetCollectionForRead coll(pExpCtx->opCtx, pExpCtx->ns);
            auto index = _request.getIndex();
            uassert(ErrorCodes::InternalError,
                    str::stream() << "'index' is not specified for '$vectorSearch' operator", index);
            auto desc = coll->getIndexCatalog()->findIndexByName(pExpCtx->opCtx, *index);
            uassert(ErrorCodes::InternalError,
                    str::stream() << "Index " << *index << " on "
                                << pExpCtx->ns.toString() << " does not exist", desc);
            auto entry = coll->getIndexCatalog()->getEntry(desc);
            auto accessMethod = entry->accessMethod();
            auto vectorAccessMethod = dynamic_cast<VectorAccessMethod*>(accessMethod);
            uassert(ErrorCodes::InternalError,
                    str::stream() << "Index " << *index << " on "
                                << pExpCtx->ns.toString() << " is not a vector index",
                    vectorAccessMethod);
            if (!_searchContext) {
                auto definition = vectorAccessMethod->getDefinition();
                std::unique_ptr<float[]> queryVector;
                // generate query vector
                const std::vector<double>& origVec = _request.getQueryVector();
                size_t numDimensions = definition.getNumDimensions();
                // Check if dimension in query is the same with dimension in index definition
                uassert(ErrorCodes::InternalError,
                        str::stream() << "Vector field is indexed with " << definition.getNumDimensions()
                                      << " dimensions but queried with " << origVec.size(),
                        numDimensions == static_cast<std::size_t>(origVec.size()));
                std::unique_ptr<float []> vec(new float[origVec.size()]);
                uassert(ErrorCodes::InternalError,
                        str::stream() << "Out of memory while executing searchKnn", vec);
                for (size_t i = 0; i < numDimensions; i++) {
                    vec[i] = origVec[i];
                }
                if (vectorAccessMethod->getDefinition().getNormalize().get_value_or(false)) {
                    vectorAccessMethod->normalizeVector(vec);
                }
                queryVector = std::move(vec);
                uassert(ErrorCodes::InternalError,
                        str::stream() << "Out of memory while executing searchKnn", queryVector);

                _searchContext = vectorAccessMethod->createSearchContext(std::move(queryVector), _request, _limit);
                uassert(ErrorCodes::InternalError,
                        str::stream() << "Failed to create search context for vector index "
                                      << *index << " on " << pExpCtx->ns.toString(),
                        _searchContext);
            }
            _results = vectorAccessMethod->searchKnn(pExpCtx->opCtx, *_searchContext);
            // add stats
            if (!_statsDone) {
                _stats.planSummaryStats.indexesUsed.insert(desc->indexName());
                CollectionQueryInfo::get(coll.getCollection()).notifyOfQuery(pExpCtx->opCtx, coll.getCollection(), _stats.planSummaryStats);
                _statsDone = true;
            }

            if (_results->empty()) {
                return DocumentSource::GetNextResult::makeEOF();
            }
            _collCursor = coll->getCursor(pExpCtx->opCtx);
        } else if (!_collCursor) {
            AutoGetCollectionForRead coll(pExpCtx->opCtx, pExpCtx->ns);
            _collCursor = coll->getCursor(pExpCtx->opCtx);
        }

        auto response = getNext();
        if (!response) {
            if (_request.getFilter() &&
                _results &&
                _results->empty() &&
                _searchContext->needFetch()) {
                _results.reset();
                continue;
            }
            return DocumentSource::GetNextResult::makeEOF();
        }
        // Populate $sortKey metadata field so that mongos can properly merge sort the document stream.
        if (pExpCtx->needsMerge) {
            // Metadata can't be changed on a Document. Create a MutableDocument to set the sortKey.
            MutableDocument output(Document::fromBsonWithMetaData(response.value()));

            tassert(7828500,
                    "Expected vector search distance to be present",
                    output.metadata().hasVectorSearchScore());
            output.metadata().setSortKey(Value{output.metadata().getVectorSearchScore()},
                                         true /* isSingleElementKey */);
            return output.freeze();
        }
        return Document::fromBsonWithMetaData(response.value());
    }
}

std::list<intrusive_ptr<DocumentSource>> DocumentSourceVectorSearch::createFromBson(
    BSONElement elem, const intrusive_ptr<ExpressionContext>& expCtx) {
    uassert(ErrorCodes::FailedToParse,
            str::stream() << kStageName
                          << " value must be an object. Found: " << typeName(elem.type()),
            elem.type() == BSONType::Object);

    VectorSearchSpec spec = VectorSearchSpec::parse(IDLParserErrorContext(kStageName),
                                                    elem.embeddedObject());

    // check limit
    uassert(7912700, "$vectorSearch limit must be positive",
            spec.getLimit().coerceToLong() > 0);
    uassert(7912703, "$vectorSearch limit must be less than or equal to 1000000",
            spec.getLimit().coerceToLong() <= 1000000);
    if (spec.getNumCandidates()) {
        uassert(7912701, "$vectorSearch numCandidates must be positive",
                spec.getNumCandidates()->coerceToLong() > 0);
        uassert(7912704, "$vectorSearch numCandidates must be less than or equal to 1000000",
                spec.getNumCandidates()->coerceToLong() <= 1000000);
        uassert(7912702, "$vectorSearch limit should be less than or equal to numCandidates",
                spec.getNumCandidates()->coerceToLong() >= spec.getLimit().coerceToLong());
    }

    // auto serviceContext = expCtx->opCtx->getServiceContext();
    std::list<intrusive_ptr<DocumentSource>> desugaredPipeline = {
        make_intrusive<DocumentSourceVectorSearch>(std::move(spec), expCtx)};

    return desugaredPipeline;
}

Pipeline::SourceContainer::iterator DocumentSourceVectorSearch::doOptimizeAt(
    Pipeline::SourceContainer::iterator itr, Pipeline::SourceContainer* container) {
    auto stageItr = std::next(itr);
    // Only attempt to get the limit from the query if there are further stages in the pipeline.
    if (stageItr != container->end()) {
        // Calculate the extracted limit without modifying the rest of the pipeline.
        if (auto userLimit = getUserLimit(stageItr, container)) {
            _limit = std::min(_limit, *userLimit);
        }
    }
    return std::next(itr);
}

}  // namespace mongo
