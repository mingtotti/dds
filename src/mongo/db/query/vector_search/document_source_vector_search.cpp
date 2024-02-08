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

#include "mongo/bson/bsonobj.h"
#include "mongo/bson/bsontypes.h"
#include "mongo/db/create_indexes_gen.h"
#include "mongo/db/query/vector_search/document_source_vector_search_gen.h"
#include <memory>
#define MONGO_LOGV2_DEFAULT_COMPONENT ::mongo::logv2::LogComponent::kQuery
#include "mongo/db/query/vector_search/document_source_internal_search_id_lookup.h"
#include "mongo/db/query/vector_search/document_source_vector_search.h"
#include "mongo/idl/idl_parser.h"
#include "mongo/base/string_data.h"
#include "mongo/db/pipeline/skip_and_limit.h"
#include "mongo/db/query/vector_search/filter_validator.h"
#include "mongo/db/s/operation_sharding_state.h"
#include "mongo/db/catalog/collection_catalog.h"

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
    const boost::intrusive_ptr<ExpressionContext>& expCtx,
    std::shared_ptr<executor::TaskExecutor> taskExecutor)
    : DocumentSource(kStageName, expCtx),
      _request(std::move(request)),
      _filterExpr(_request.getFilter() ? uassertStatusOK(MatchExpressionParser::parse(
                                             *_request.getFilter(), pExpCtx))
                                       : nullptr),
      _taskExecutor(taskExecutor),
      _limit(_request.getLimit().coerceToLong()) {
    if (_filterExpr) {
        validateVectorSearchFilter(_filterExpr.get());
    }
}

Value DocumentSourceVectorSearch::serialize(boost::optional<ExplainOptions::Verbosity> explain) const {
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
        if (_results && !_results->empty() && _collCursor) {
            auto res = _results.value().top();
            double score = res.first;
            hnswlib::labeltype label = res.second;
            RecordId rid(label);
            // Get one record by RecordID
            boost::optional<Record> rec = _collCursor->seekExact(rid);
            obj = rec.value().data.toBson();

            // Set '_id' BSONElement
            BSONElement idElem = obj->getField("_id");
            BSONObjBuilder builder;
            builder.append(idElem);

            // Calculate and set vectorSearchScore field
            BSONElement pathElem = obj->getField(_request.getPath());
            uassert(ErrorCodes::BadValue,
                str::stream() << "Vector index field in the record with '_id': "
                              << idElem.value() << " is not of array type",
                BSONType::Array == pathElem.type());

            auto v1 = pathElem.Array();
            auto v2 = _request.getQueryVector();
            uassert(ErrorCodes::InternalError,
                str::stream() << "'queryVector' dimension " << v2.size()
                              << " is equal to dimension of "
                              << pathElem.fieldName() << " with '_id': "
                              << idElem.value(),
                v1.size() == v2.size());

            builder.append("$vectorSearchScore", score);
            obj = builder.obj();
            _results.value().pop();
        }
        return obj;
    } catch (DBException& ex) {
        ex.addContext("Failed to get records from query results of vector index");
        throw;
    }
}

DocumentSource::GetNextResult DocumentSourceVectorSearch::getNextAfterSetup() {
    auto response = getNext();

    if (!response) {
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

DocumentSource::GetNextResult DocumentSourceVectorSearch::doGetNext() {
    // Return EOF if pExpCtx->uuid is unset here; the collection we are searching over has not been
    // created yet.
    if (!pExpCtx->uuid) {
        return DocumentSource::GetNextResult::makeEOF();
    }

    // Initialize vector search definition
    if (!_vsd) {
        auto catalog = CollectionCatalog::get(pExpCtx->opCtx);
        auto coll = catalog->lookupCollectionByNamespace(pExpCtx->opCtx, pExpCtx->ns);
        auto index = _request.getIndex();
        uassert(ErrorCodes::InternalError,
            str::stream() << "'index' is not specified for '$vectorSearch' operator", index);

        auto desc = coll->getIndexCatalog()->findIndexByName(pExpCtx->opCtx, *index);
        uassert(ErrorCodes::InternalError,
            str::stream() << "Index " << *index << " on " 
                << pExpCtx->ns.toString() << " does not exist", desc);

        auto vsdObj = desc->getVectorSearchDefinition();
        IDLParserErrorContext ctx("VectorSearchDefinition Parser");
        auto vsd = VectorSearchDefinition::parse(ctx, vsdObj);

        _vsd = std::make_shared<VectorSearchDefinition>();
        _vsd->setNumDimensions(vsd.getNumDimensions());
        _vsd->setSimilarity(vsd.getSimilarity());
    }

    // Initialize collection cursor
    if(!_collCursor) {
        auto catalog = CollectionCatalog::get(pExpCtx->opCtx);
        auto coll = catalog->lookupCollectionByNamespace(pExpCtx->opCtx, pExpCtx->ns);
        _collCursor = coll->getCursor(pExpCtx->opCtx);
    }

    // Get RecordIds from vector index
    if (!_results) {
        // Get IndexDescriptor
        auto catalog = CollectionCatalog::get(pExpCtx->opCtx);
        auto coll = catalog->lookupCollectionByNamespace(pExpCtx->opCtx, pExpCtx->ns);
        auto index = _request.getIndex();
        auto desc = coll->getIndexCatalog()->findIndexByName(pExpCtx->opCtx, *index);

        // execute searchKnn
        auto vsi = desc->getEntry()->vectorSearchIndex();
        uassert(ErrorCodes::InternalError,
            str::stream() << "Index " << *index << " on " 
                << pExpCtx->ns.toString() << " does not exist in IndexDescriptor", vsi);
        _results = vsi->searchKnn(pExpCtx->opCtx, pExpCtx->ns, _request);
    }

    return getNextAfterSetup();
}

std::list<intrusive_ptr<DocumentSource>> DocumentSourceVectorSearch::createFromBson(
    BSONElement elem, const intrusive_ptr<ExpressionContext>& expCtx) {

    uassert(ErrorCodes::FailedToParse,
            str::stream() << kStageName
                          << " value must be an object. Found: " << typeName(elem.type()),
            elem.type() == BSONType::Object);

    VectorSearchSpec spec = VectorSearchSpec::parse(IDLParserErrorContext(kStageName),
                                                    elem.embeddedObject());
    uassert(7912700, "$vectorSearch limit must be positive", spec.getLimit().coerceToLong() > 0);

    // auto serviceContext = expCtx->opCtx->getServiceContext();
    std::list<intrusive_ptr<DocumentSource>> desugaredPipeline = {
        make_intrusive<DocumentSourceVectorSearch>(std::move(spec), expCtx, nullptr)};

    // Only add an idLookup stage once, when we reach the mongod that will execute the pipeline.
    // Ignore the case where we have a stub 'mongoProcessInterface' because this only occurs during
    // validation/analysis, e.g. for QE and pipeline-style updates.
    if ((// expCtx->mongoProcessInterface->isExpectedToExecuteQueries() &&
         !expCtx->mongoProcessInterface->inShardedEnvironment(expCtx->opCtx)) ||
        OperationShardingState::isComingFromRouter(expCtx->opCtx)) {
        desugaredPipeline.insert(std::next(desugaredPipeline.begin()),
                                 make_intrusive<DocumentSourceInternalSearchIdLookUp>(expCtx));
    }
    return desugaredPipeline;
}

Pipeline::SourceContainer::iterator DocumentSourceVectorSearch::doOptimizeAt(
    Pipeline::SourceContainer::iterator itr, Pipeline::SourceContainer* container) {
    auto stageItr = std::next(itr);
    // Only attempt to get the limit from the query if there are further stages in the pipeline.
    if (stageItr != container->end()) {
        // Move past the $internalSearchIdLookup stage, if it is next.
        auto nextIdLookup = dynamic_cast<DocumentSourceInternalSearchIdLookUp*>(stageItr->get());
        if (nextIdLookup) {
            ++stageItr;
        }
        // Calculate the extracted limit without modifying the rest of the pipeline.
        if (auto userLimit = getUserLimit(stageItr, container)) {
            _limit = std::min(_limit, *userLimit);
        }
    }
    return std::next(itr);
}

}  // namespace mongo
