/**
 *    Copyright (C) 2018-present SequoiaDB, Inc.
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

#include <string>
#include <fstream>

#include "mongo/db/pipeline/document_source.h"
#include "mongo/db/index/vector_index/util/vector.h"
#include "mongo/db/search_index_commands_gen.h"

namespace mongo {

class DocumentSourceVectorIndexMetadata : public DocumentSource {
public:
    static constexpr StringData kStageName = "$_vectorIndexMetadata"_sd;

    /**
     * Parses a $_vectorIndexMetadata stage from 'spec'.
     */
    static boost::intrusive_ptr<DocumentSource> createFromBson(
        BSONElement spec,
        const boost::intrusive_ptr<ExpressionContext>& pCtx
    );

    virtual ~DocumentSourceVectorIndexMetadata() override = default;

    virtual const char* getSourceName() const override {
        return kStageName.rawData();
    }

    virtual StageConstraints constraints(
        Pipeline::SplitState pipeState
    ) const override {
        StageConstraints constraints{
            StreamType::kStreaming,
            PositionRequirement::kFirst,
            HostTypeRequirement::kNone,
            DiskUseRequirement::kNoDiskUse,
            FacetRequirement::kNotAllowed,
            TransactionRequirement::kNotAllowed,
            LookupRequirement::kAllowed,
            UnionRequirement::kNotAllowed,
            ChangeStreamRequirement::kDenylist
        };
        constraints.requiresInputDocSource = false;
        return constraints;
    }

    virtual Value serialize(
        const SerializationOptions& opts = SerializationOptions{}
    ) const override;

    virtual boost::optional<DistributedPlanLogic> distributedPlanLogic() final {
        return boost::none;
    }

protected:
    virtual GetNextResult doGetNext() override;

    DocumentSourceVectorIndexMetadata(
        const std::string& indexName,
        const boost::intrusive_ptr<ExpressionContext>& expCtx
    );

private:
    enum class Stage {
        kInit,
        kMetadata,
        kQuantizer,
        kIndex,
        kDone,
    };
    std::string _indexName;
    Stage _stage = Stage::kInit;
    size_t _index = 0;
    VectorIndexMetadata _metadata;
};

}  // namespace mongo
