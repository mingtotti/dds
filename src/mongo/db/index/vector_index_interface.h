/**
 *    Copyright (C) 2018-present MongoDB, Inc.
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

#include <boost/optional/optional.hpp>
#include <memory>

#include "mongo/base/status.h"
#include "mongo/bson/bsonobj.h"
#include "mongo/db/catalog/index_catalog_entry.h"
#include "mongo/db/create_indexes_gen.h"
#include "mongo/db/index/index_access_method.h"
#include "mongo/db/index/index_descriptor.h"
#include "mongo/db/index/multikey_paths.h"
#include "mongo/db/index/vector_index/quantizer/quantizer.h"
#include "mongo/db/index/vector_index/space/space.h"
#include "mongo/db/index/vector_index/util/normalizer.h"
#include "mongo/db/operation_context.h"
#include "mongo/db/query/vector_search/document_source_vector_search_gen.h"
#include "mongo/db/record_id.h"
#include "mongo/db/storage/key_string.h"

namespace mongo {

extern vector_index::VectorHardwareSupport gExpectedVectorHardwareSupport;

class VectorIndexInterface {
public:
    typedef std::priority_queue<std::pair<double, RecordId>> SearchResult;

    class VectorSearchContextBase {
    public:
        VectorSearchContextBase(std::unique_ptr<float[]> &&query,
                                const VectorSearchSpec& request,
                                long long limit,
                                vector_index::QuantizerInterface<float>* quantizer)
            : _query(std::move(query)),
              _request(request),
              _limit(limit) {
            if (quantizer) {
                _quantiedQuery.reset(new char[quantizer->getQuantizedSize()]);
                uassert(ErrorCodes::InternalError, "failed to create quantized query", _quantiedQuery);
                quantizer->encode(_query.get(), _quantiedQuery.get());
            }
        }

        virtual ~VectorSearchContextBase() = default;

        const VectorSearchSpec& getRequest() const { return _request; }

        const void* getQueryVector() const {
            if (_quantiedQuery) {
                return _quantiedQuery.get();
            }
            return _query.get();
        }

        bool needFetch() const { return _fetched < _limit; }
        void markFetched(long long fetched) { _fetched += fetched; }
        void markFiltered(long long filtered) { _filtered += filtered; }

        long long getRemaining() const { return _limit - _fetched; }
        long long getLimit() const { return _limit; }
        long long getFetched() const { return _fetched; }
        long long getFiltered() const { return _filtered; }

    protected:
        std::unique_ptr<float[]> _query;
        std::unique_ptr<char[]> _quantiedQuery;
        const VectorSearchSpec& _request;
        long long _limit = 0;
        long long _fetched = 0;
        long long _filtered = 0;
    };

    typedef class VectorSearchContextBase VectorSearchContext;

public:
    VectorIndexInterface(const IndexCatalogEntry* entry,
                         const VectorSearchDefinition& definition);
    virtual ~VectorIndexInterface() = default;

    virtual Status insert(OperationContext* opCtx,
                          const CollectionPtr& collection,
                          const std::unique_ptr<float[]> &vec,
                          const RecordId& loc,
                          const InsertDeleteOptions& options) = 0;
    virtual Status insertForRebuild(OperationContext* opCtx,
                                    const std::unique_ptr<float[]> &vec,
                                    const RecordId& loc,
                                    bool replaceOnDuplicated) = 0;
    virtual Status optimizeForRebuild(OperationContext* opCtx) = 0;
    virtual void remove(OperationContext* opCtx,
                        const CollectionPtr& collection,
                        const RecordId& loc,
                        const InsertDeleteOptions& options) = 0;

    virtual Status update(OperationContext* opCtx,
                          const CollectionPtr& collection,
                          const std::unique_ptr<float[]> &vec,
                          const RecordId& loc,
                          const InsertDeleteOptions& options) = 0;

    virtual std::unique_ptr<VectorSearchContext> createSearchContext(
                                std::unique_ptr<float[]> &&query,
                                const VectorSearchSpec& request,
                                long long limit) = 0;
    virtual SearchResult search(OperationContext* opCtx,
                                VectorSearchContext& context) = 0;

    virtual void save(OperationContext* opCtx,
                      const std::unique_ptr<SortedDataInterface> &interface) = 0;
    virtual Status loadMetadata(OperationContext* opCtx,
                                const std::unique_ptr<SortedDataInterface> &interface) = 0;
    virtual Status load(OperationContext* opCtx,
                        const std::unique_ptr<SortedDataInterface> &interface) = 0;

    virtual void truncate(OperationContext* opCtx,
                          const std::unique_ptr<SortedDataInterface> &interface) = 0;

    virtual Timestamp getLoadedTimestamp() = 0;

    virtual bool isCacheEmpty() const = 0;
    virtual void getStats(OperationContext* opCtx, MutableDocument& res) = 0;

    void normalizeVector(const std::unique_ptr<float[]>& vector) {
        if (_normalizer) {
            _normalizer->normalize(vector.get());
        }
    }

protected:
    std::unique_ptr<vector_index::SpaceInterface<float>>
    _createSpace(VectorSimilarityEnum similarity, size_t dimemsion);

    std::unique_ptr<vector_index::SpaceInterface<int8_t>>
    _createSpaceI8(VectorSimilarityEnum similarity, size_t dimemsion);

protected:
    const IndexCatalogEntry* _entry;
    const VectorSearchDefinition& _definition;

    std::unique_ptr<vector_index::Normalizer> _normalizer;
    std::unique_ptr<vector_index::SpaceInterface<float>> _space;
    std::unique_ptr<vector_index::QuantizerInterface<float>> _quantizer;
};

}  // namespace mongo
