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

#pragma once

#include <type_traits>

#include "mongo/bson/bsonelement.h"
#include "mongo/db/pipeline/document_source_match.h"
#include "mongo/db/pipeline/lite_parsed_document_source.h"
#include "mongo/db/pipeline/vector_search/document_source_list_vector_indexes_gen.h"
#include "mongo/util/intrusive_counter.h"

namespace mongo {

/**
 * $listVectorIndexes: returns $indexStats of all vector indexes
 */
class DocumentSourceListVectorIndexes final : public DocumentSource {
public:
    class LiteParsed final : public LiteParsedDocumentSource {
    public:
        static std::unique_ptr<LiteParsed> parse(const NamespaceString& nss,
                                                 const BSONElement& spec) {
            return std::make_unique<LiteParsed>(spec.fieldName(), spec);
        }

        explicit LiteParsed(std::string parseTimeName, const BSONElement& spec)
        : LiteParsedDocumentSource(std::move(parseTimeName)) {
            if (spec.type() == BSONType::Object) {
                _spec = ListVectorIndexesSpec::parse(
                    IDLParserErrorContext(kStageName), spec.Obj());
            }
        }

        stdx::unordered_set<NamespaceString> getInvolvedNamespaces() const final {
            return stdx::unordered_set<NamespaceString>();
        }

        PrivilegeVector requiredPrivileges(
            bool isMongos,
            bool bypassDocumentValidation
        ) const final {
            if (_spec.getNs()) {
                const auto& nsSpec = _spec.getNs().get();
                if (nsSpec.getDb() && nsSpec.getColl()) {
                    NamespaceString nss(nsSpec.getDb().get(), nsSpec.getColl().get());
                    return {Privilege(
                        ResourcePattern::forExactNamespace(nss),
                        ActionType::indexStats
                    )};
                } else if (nsSpec.getDb()) {
                    return {Privilege(
                        ResourcePattern::forDatabaseName(nsSpec.getDb().get()),
                        ActionType::indexStats
                    )};
                } else if (nsSpec.getColl()) {
                    return {Privilege(
                        ResourcePattern::forCollectionName(nsSpec.getColl().get()),
                        ActionType::indexStats
                    )};
                }
            }
            return {Privilege(
                ResourcePattern::forAnyNormalResource(),
                ActionType::indexStats
            )};
        }

        bool isInitialSource() const final {
            return true;
        }

    protected:
        ListVectorIndexesSpec _spec;
    };

    DocumentSourceListVectorIndexes(
        ListVectorIndexesSpec&& spec,
        const boost::intrusive_ptr<ExpressionContext>& pExpCtx
    );

    virtual const char* getSourceName() const final {
        return kStageName.rawData();
    }

    virtual StageConstraints constraints(Pipeline::SplitState pipeState) const final {
        StageConstraints constraints(
            StreamType::kStreaming,
            PositionRequirement::kFirst,
            HostTypeRequirement::kAnyShard,
            DiskUseRequirement::kNoDiskUse,
            FacetRequirement::kNotAllowed,
            TransactionRequirement::kNotAllowed,
            LookupRequirement::kAllowed,
            UnionRequirement::kAllowed
        );
        constraints.requiresInputDocSource = false;
        constraints.isIndependentOfAnyCollection = true;
        return constraints;
    }

    virtual boost::optional<DistributedPlanLogic> distributedPlanLogic() final {
        return boost::none;
    }

    virtual Value serialize(const SerializationOptions& opts = SerializationOptions{}) const final override;

    virtual boost::intrusive_ptr<DocumentSource> clone(
        const boost::intrusive_ptr<ExpressionContext>& newExpCtx) const override;

    static boost::intrusive_ptr<DocumentSource> createFromBson(
        BSONElement elem, const boost::intrusive_ptr<ExpressionContext>& pExpCtx);

private:
    virtual GetNextResult doGetNext() final;

    static constexpr StringData kStageName = "$listVectorIndexes"_sd;

    std::string _processName;
    ListVectorIndexesSpec _spec;
    std::vector<std::pair<RecordId, std::string>> _indexes;
    size_t _index = 0;
    bool _eof = false;
};

}  // namespace mongo
