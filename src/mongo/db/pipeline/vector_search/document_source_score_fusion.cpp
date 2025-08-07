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

#include "mongo/db/pipeline/vector_search/document_source_score_fusion.h"

#include "mongo/db/pipeline/lite_parsed_document_source.h"
#include "mongo/db/pipeline/lite_parsed_pipeline.h"
#include <boost/smart_ptr/intrusive_ptr.hpp>

#include "mongo/base/error_codes.h"
#include "mongo/bson/bsontypes.h"
#include "mongo/db/pipeline/document_source.h"
#include "mongo/db/pipeline/document_source_add_fields.h"
#include "mongo/db/pipeline/document_source_group.h"
#include "mongo/db/pipeline/document_source_replace_root.h"
#include "mongo/db/pipeline/document_source_single_document_transformation.h"
#include "mongo/db/pipeline/document_source_sort.h"
#include "mongo/db/pipeline/document_source_union_with.h"
#include "mongo/db/pipeline/expression_context.h"
#include "mongo/db/pipeline/pipeline.h"
#include "mongo/db/pipeline/vector_search/document_source_rank_fusion.h"
#include "mongo/db/pipeline/vector_search/document_source_score_fusion_gen.h"
#include "mongo/db/pipeline/vector_search/document_source_set_metadata.h"
#include "mongo/db/pipeline/vector_search/document_source_vector_search.h"
#include "mongo/db/query/allowed_contexts.h"

namespace mongo {

REGISTER_DOCUMENT_SOURCE(scoreFusion,
                         DocumentSourceScoreFusion::LiteParsed::parse,
                         DocumentSourceScoreFusion::createFromBson,
                         AllowedWithApiStrict::kNeverInVersion1);

namespace {

/**
 * Checks is this stage is a $score stage, where it has been desugared to $setMetadata with the meta
 * type MetaType::kScore.
 */
bool isScoreStage(boost::intrusive_ptr<DocumentSource> stage) {
    if (stage->getSourceName() != DocumentSourceSetMetadata::kStageName) {
        return false;
    }
    auto singleDocTransform = static_cast<DocumentSourceSingleDocumentTransformation*>(stage.get());
    auto setMetadataTransform =
        static_cast<const SetMetadataTransformation*>(&singleDocTransform->getTransformer());
    return setMetadataTransform->getMetaType() == DocumentMetadataFields::MetaType::kScore;
}

/**
 * Checks that the input pipeline is a valid scored pipeline. This means it is either one of
 * $search, $vectorSearch, $scoreFusion, $rankFusion (which have scored output) or has an explicit
 * $score stage. A scored pipeline must also be a 'selection pipeline', which means no stage can
 * modify the documents in any way. Only stages that retrieve, limit, or order documents are
 * allowed.
 */
static void scoreFusionPipelineValidator(const Pipeline& pipeline) {
    // Note that we don't check for $rankFusion and $scoreFusion explicitly because it will be
    // desugared by this point.
    static const std::set<StringData> implicitlyScoredStages{DocumentSourceVectorSearch::kStageName};
    auto sources = pipeline.getSources();
    auto firstStageName = sources.front()->getSourceName();
    auto isScoredPipeline = implicitlyScoredStages.count(firstStageName) ||
        std::any_of(sources.begin(), sources.end(), isScoreStage);
    uassert(
        9402500,
        str::stream()
            << "All subpipelines to the $scoreFusion stage must begin with one of "
               "$vectorSearch or have a custom $score in the pipeline.",
        isScoredPipeline);

    std::find_if(sources.rbegin(), sources.rend(), [](auto& stage) {
        if (stage->getSourceName() == DocumentSourceVectorSearch::kStageName ||
            stage->getSourceName() == DocumentSourceRankFusion::kStageName ||
            stage->getSourceName() == DocumentSourceScoreFusion::kStageName) {
            return true;
        } else if (stage->getSourceName() == DocumentSourceSetMetadata::kStageName) {
            return isScoreStage(stage);
        } else {
            uassert(9402502,
                    str::stream() << stage->getSourceName()
                                  << " is not allowed in a $scoreFusion subpipeline because it "
                                     "modifies the documents or transforms their fields. Only "
                                     "stages that retrieve, limit, or order documents are allowed.",
                    stage->constraints().noFieldModifications);
        }
        return false;
    });
}
}  // namespace

std::unique_ptr<DocumentSourceScoreFusion::LiteParsed> DocumentSourceScoreFusion::LiteParsed::parse(
    const NamespaceString& nss, const BSONElement& spec) {
    uassert(ErrorCodes::FailedToParse,
            str::stream() << kStageName << " must take a nested object but found: " << spec,
            spec.type() == BSONType::Object);

    auto parsedSpec = ScoreFusionSpec::parse(IDLParserErrorContext(kStageName), spec.embeddedObject());

    // Ensure that all pipelines are valid scored selection pipelines.
    std::vector<LiteParsedPipeline> liteParsedPipelines;
    for (const auto& input : parsedSpec.getInputs()) {
        liteParsedPipelines.emplace_back(nss, input.getPipeline());
    }

    return std::make_unique<DocumentSourceScoreFusion::LiteParsed>(
        spec.fieldName(), nss, std::move(liteParsedPipelines));
}

namespace {

/**
 * Builds and returns a $replaceRoot stage: {$replaceWith: {docs: "$$ROOT"}}.
 * This has the effect of storing the unmodified user's document in the path '$docs'.
 */
auto nestUserDocs(const boost::intrusive_ptr<ExpressionContext>& expCtx) {
    return DocumentSourceReplaceRoot::createFromBson(
        BSON("$replaceWith" << BSON("docs" << "$$ROOT")).firstElement(),
        expCtx);
}

/**
 * Builds and returns an $addFields stage, like the following:
 * {$addFields:
 *     {score:{$meta:"score"}}}
 * }
 */
auto addScoreField(const boost::intrusive_ptr<ExpressionContext>& expCtx) {
    BSONObjBuilder bob;
    {
        BSONObjBuilder addFieldsBob(bob.subobjStart("$addFields"_sd));
        {
            BSONObjBuilder scoreField(addFieldsBob.subobjStart("score"));
            scoreField.append("$meta", "score");
        }
    }
    const auto spec = bob.obj();
    return DocumentSourceAddFields::createFromBson(spec.firstElement(), expCtx);
}

auto buildFirstPipelineStages(
    const boost::intrusive_ptr<ExpressionContext>& expCtx) {
    std::list<boost::intrusive_ptr<DocumentSource>> outputStages = {
        nestUserDocs(expCtx),
        addScoreField(expCtx),
    };
    return outputStages;
}

boost::intrusive_ptr<DocumentSource> buildUnionWithPipeline(
    std::unique_ptr<Pipeline, PipelineDeleter> oneInputPipeline,
    const boost::intrusive_ptr<ExpressionContext>& expCtx) {
    oneInputPipeline->pushBack(nestUserDocs(expCtx));
    oneInputPipeline->pushBack(addScoreField(expCtx));
    std::vector<BSONObj> bsonPipeline = oneInputPipeline->serializeToBson();
    auto collName = expCtx->ns.coll();
    BSONObj inputToUnionWith =
        BSON("$unionWith" << BSON("coll" << collName << "pipeline" << bsonPipeline));
    return DocumentSourceUnionWith::createFromBson(inputToUnionWith.firstElement(), expCtx);
}


BSONObj groupEachScore() {
    BSONObjBuilder bob;
    {
        BSONObjBuilder groupBob(bob.subobjStart("$group"_sd));
        groupBob.append("_id", "$docs._id");
        groupBob.append("docs", BSON("$first" << "$docs"));
        groupBob.append("score", BSON("$max" << BSON("$ifNull" << BSON_ARRAY("$score" << 0))));
        groupBob.done();
    }
    bob.done();
    return bob.obj();
}

std::list<boost::intrusive_ptr<DocumentSource>> buildScoreAndMergeStages(
    const boost::intrusive_ptr<ExpressionContext>& expCtx) {
    auto group = DocumentSourceGroup::createFromBson(
        groupEachScore().firstElement(), expCtx);
    auto setDetails = DocumentSourceSetMetadata::create(
        expCtx,
        Expression::parseOperand(
            expCtx.get(),
            BSON("score" << "$score").firstElement(),
            expCtx->variablesParseState
        ),
        DocumentMetadataFields::kScore);

    // Note that the scoreDetails fields go here in the pipeline. We create them below to be able
    // to return them immediately once all stages are generated.
    const SortPattern sortingPattern{BSON("score" << -1 << "_id" << 1), expCtx};
    auto sort = DocumentSourceSort::create(expCtx, sortingPattern);

    auto restoreUserDocs =
        DocumentSourceReplaceRoot::create(expCtx,
                                          ExpressionFieldPath::createPathFromString(
                                              expCtx.get(), "docs", expCtx->variablesParseState),
                                          "documents");

    return {group, setDetails, sort, restoreUserDocs};
}

} // namespace

std::list<boost::intrusive_ptr<DocumentSource>> DocumentSourceScoreFusion::createFromBson(
    BSONElement elem, const boost::intrusive_ptr<ExpressionContext>& pExpCtx) {
    uassert(ErrorCodes::FailedToParse,
            str::stream() << "The " << kStageName
                          << " stage specification must be an object, found "
                          << typeName(elem.type()),
            elem.type() == BSONType::Object);
    auto spec = ScoreFusionSpec::parse(IDLParserErrorContext(kStageName), elem.embeddedObject());

    std::list<std::unique_ptr<Pipeline, PipelineDeleter>> inputPipelines;
    // Ensure that all pipelines are valid scored selection pipelines.
    for (const auto& input : spec.getInputs()) {
        auto pipeline = Pipeline::parse(input.getPipeline(), pExpCtx);
        scoreFusionPipelineValidator(*pipeline);
        inputPipelines.push_back(std::move(pipeline));
    }

    std::list<boost::intrusive_ptr<DocumentSource>> outputStages;
    for (auto it = inputPipelines.begin(); it != inputPipelines.end(); it++) {
        auto& pipeline = *it;
        if (outputStages.empty()) {
            while (!pipeline->getSources().empty()) {
                outputStages.push_back(pipeline->popFront());
            }
            auto firstPipelineStages = buildFirstPipelineStages(pExpCtx);
            for (const auto& stage : firstPipelineStages) {
                outputStages.push_back(std::move(stage));
            }
        } else {
            auto unionWithStage = buildUnionWithPipeline(std::move(pipeline), pExpCtx);
            outputStages.push_back(std::move(unionWithStage));
        }
    }

    // Build all remaining stages to perform the fusion.
    auto finalStages = buildScoreAndMergeStages(pExpCtx);
    for (const auto& stage : finalStages) {
        outputStages.push_back(stage);
    }

    return outputStages;
}
}  // namespace mongo
