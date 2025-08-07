/**
 *    Copyright (C) 2024-present SequoiaDB Ltd.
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

#include <any>
#include <boost/optional/optional.hpp>
#include <memory>

#include "mongo/db/create_indexes_gen.h"
#include "mongo/db/index/index_access_method.h"
#include "mongo/db/index/index_descriptor.h"
#include "mongo/db/index/multikey_paths.h"
#include "mongo/db/index/vector_index/quantizer/quantizer_interface.h"
#include "mongo/db/index/vector_index/space/space_interface.h"
#include "mongo/db/index/vector_index/util/normalizer.h"
#include "mongo/db/index/vector_index/vector_index_trainer.h"
#include "mongo/db/pipeline/vector_search/document_source_vector_search_gen.h"
#include "mongo/db/storage/key_string.h"
#include "mongo/platform/int128.h"

namespace mongo {

extern vector_index::VectorHardwareSupport gExpectedVectorHardwareSupport;

class VectorIndexInterface {
public:
    typedef std::priority_queue<std::pair<double, RecordId>> SearchResult;
    typedef stdx::unordered_set<RecordId, RecordId::Hasher> RecordIdSet;

    static const int32_t kMetadataSize = 64 * 1024 * 1024;
    static const int32_t kIndexMetadataBegin = std::numeric_limits<int32_t>::min();
    static const int32_t kIndexMetadataEnd = kIndexMetadataBegin + kMetadataSize;
    static const int32_t kQuantizerMetadataBegin = kIndexMetadataEnd;
    static const int32_t kQuantizerMetadataEnd = kQuantizerMetadataBegin + kMetadataSize;

    static const std::string kVectorIndexField;
    static const std::string kQuantizerField;

    class VectorSearchContextBase {
    public:
        VectorSearchContextBase(
            vector_index::Vector &&query,
            const VectorSearchSpec& request,
            long long limit
        )
        : _query(std::move(query)),
          _request(request),
          _limit(limit) {
        }

        virtual ~VectorSearchContextBase() = default;

        const VectorSearchSpec& getRequest() const { return _request; }

        const vector_index::Vector& getQueryVector() const {
            return _query;
        }

        vector_index::VectorView getQueryVectorView() const {
            return vector_index::VectorView(_query);
        }

        bool needFetch() const { return _fetched < _limit; }
        void markFetched(long long fetched) { _fetched += fetched; }
        void markFiltered(long long filtered) { _filtered += filtered; }

        long long getRemaining() const { return _limit - _fetched; }
        long long getLimit() const { return _limit; }
        long long getFetched() const { return _fetched; }
        long long getFiltered() const { return _filtered; }
        long long getRuntimeLimit() const {
            long long remaining = getRemaining();
            if (remaining < _limit) {
                return remaining;
            }
            return _limit;
        }

        bool isExtract() const {
            return _request.getBruteForce() || _request.getExact();
        }

    protected:
        vector_index::Vector _query;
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

    virtual Status insert(
        OperationContext* opCtx,
        const CollectionPtr& collection,
        const vector_index::Vector& vec,
        const RecordId& loc,
        const InsertDeleteOptions& options,
        const std::unique_ptr<SortedDataInterface> &interface
    ) = 0;
    virtual Status insertForRebuild(
        OperationContext* opCtx,
        const vector_index::Vector &vec,
        const RecordId& loc,
        bool replaceOnDuplicated,
        const std::unique_ptr<SortedDataInterface> &interface
    ) = 0;
    virtual Status optimizeForRebuild(OperationContext* opCtx) = 0;
    virtual Status commitRebuild(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface
    ) = 0;
    virtual void remove(
        OperationContext* opCtx,
        const CollectionPtr& collection,
        const RecordId& loc,
        const InsertDeleteOptions& options,
        const std::unique_ptr<SortedDataInterface> &interface
    ) = 0;
    virtual Status update(
        OperationContext* opCtx,
        const CollectionPtr& collection,
        const vector_index::Vector &vec,
        const RecordId& loc,
        const InsertDeleteOptions& options,
        const std::unique_ptr<SortedDataInterface> &interface
    ) = 0;

    virtual std::unique_ptr<VectorSearchContext>
    createSearchContext(
        vector_index::Vector &&query,
        const VectorSearchSpec& request,
        long long limit
    ) = 0;
    virtual SearchResult search(
        OperationContext* opCtx,
        VectorSearchContext& context,
        const std::unique_ptr<SortedDataInterface> &interface
    ) = 0;

    virtual void doGetKeys(
        OperationContext* opCtx,
        const CollectionPtr& collection,
        SharedBufferFragmentBuilder& pooledBufferBuilder,
        const BSONObj& obj,
        SortedDataIndexAccessMethod::GetKeysContext context,
        KeyStringSet* keys,
        KeyStringSet* multikeyMetadataKeys,
        MultikeyPaths* multikeyPaths,
        boost::optional<RecordId> id
    ) = 0;

    virtual bool flushCache(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface,
        bool isMonitorClient,
        size_t batchSize,
        IndexCacheFlushStats& flushStats
    ) = 0;
    virtual bool needRecoveryCache() = 0;

    virtual void close(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface
    ) = 0;

    struct VectorIndexMetadataDigest {
        Timestamp _savedPoint;
        bool _hasDurability = false;
    };

    StatusWith<VectorIndexMetadataDigest> loadMetadata(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface
    );

    virtual Status loadCache(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface
    ) = 0;

    void truncate(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface
    );

    Status prepareAsEmpty(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface>& interface,
        const CollectionPtr& collection
    );

    Status prepareRebuild(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface>& interface,
        const CollectionPtr& collection
    );

    Status prepareFromRemote(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface>& interface,
        const CollectionPtr& collection,
        DBClientConnection* remoteClient
    );

    Status prepareFromLocal(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface>& interface,
        const CollectionPtr& collection,
        VectorIndexInterface* source
    );

    virtual Timestamp getLoadedTimestamp() = 0;

    virtual bool needCacheConsist() const = 0;
    virtual bool isCacheEmpty() const = 0;
    void getStats(
        OperationContext* opCtx,
        MutableDocument& res,
        bool diagnostic
    );

    VectorIndexMetadata getIndexMetadata(
        OperationContext* opCtx
    );

    boost::optional<VectorIndexCentroid> getCentroidMetadata(
        OperationContext* opCtx,
        VectorIndexClusterUsageEnum usage,
        size_t index
    );

    bool validateExtraKey(
        const KeyString::Value& keyString,
        IndexExtraValidateResult* result,
        bool firstPass
    );
    virtual void repairExtraKey(
        OperationContext* opCtx,
        IndexExtraValidateResult* result
    ) {}
    virtual bool keyHasExtraInfo() const {
        return false;
    }

    virtual std::unique_ptr<IndexExtraValidateResult>
    createExtraValidateResult() const {
        return nullptr;
    }

    virtual void fullValidate(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface,
        int64_t* numKeys,
        IndexValidateResults* fullResults
    );

    StatusWith<vector_index::Vector>
    generateVector(
        const BSONObj& doc,
        const StringData& keyPath,
        bool normalize = true,
        bool quantize = true
    ) const;
    StatusWith<vector_index::Vector>
    generateVector(
        const StringData& arrayName,
        const BSONArray& array,
        bool normalize = true,
        bool quantize = true
    ) const;
    StatusWith<vector_index::Vector>
    generateVectorFromRecord(
        const BSONObj& doc,
        bool normalize = true,
        bool quantize = true
    ) const {
        return generateVector(doc, _keyPath, normalize, quantize);
    }

    StatusWith<vector_index::DenseVector>
    generateDenseVector(
        const BSONObj& doc,
        const StringData& keyPath,
        bool normalize = true,
        bool quantize = true
    ) const;
    StatusWith<vector_index::DenseVector>
    generateDenseVector(
        const StringData& arrayName,
        const BSONArray& array,
        bool normalize = true,
        bool quantize = true
    ) const;
    StatusWith<vector_index::DenseVector>
    generateDenseVectorFromRecord(
        const BSONObj& doc,
        bool normalize = true,
        bool quantize = true
    ) const {
        return generateDenseVector(doc, _keyPath, normalize, quantize);
    }

    StatusWith<vector_index::SparseVector>
    generateSparseVector(
        const BSONObj& doc,
        const StringData& keyPath,
        bool normalize = true,
        bool quantize = true
    ) const;
    StatusWith<vector_index::SparseVector>
    generateSparseVector(
        const StringData& arrayName,
        const BSONArray& array,
        bool normalize = true,
        bool quantize = true
    ) const;
    StatusWith<vector_index::SparseVector>
    generateSparseVectorFromRecord(
        const BSONObj& doc,
        bool normalize = true,
        bool quantize = true
    ) const {
        return generateSparseVector(doc, _keyPath, normalize, quantize);
    }

    Status checkVector(const BSONObj& doc, const std::string& keyPath) const;
    Status checkVector(const BSONObj& doc) const {
        return checkVector(doc, _keyPath);
    }

    Status checkDenseVector(const BSONObj& doc, const std::string& keyPath) const;
    Status checkDenseVector(const BSONObj& doc) const {
        return checkDenseVector(doc, _keyPath);
    }

    Status checkSparseVector(const BSONObj& doc, const std::string& keyPath) const;
    Status checkSparseVector(const BSONObj& doc) const {
        return checkSparseVector(doc, _keyPath);
    }

    const IndexDescriptor* getDescriptor() const { return _entry->descriptor(); }

    bool isMetadataReady() const {
        return _metadataReady;
    }

    static StatusWith<std::string>
    getStringFromAnyMap(
        const std::map<std::string, std::any>& map,
        const std::string& key
    );

    class WriteContext {
    public:
        WriteContext(
            OperationContext* opCtx,
            const std::unique_ptr<SortedDataInterface>& interface
        ) : _opCtx(opCtx),
            _pooledBuilder(KeyString::HeapBuilder::kHeapAllocatorDefaultBytes),
            _interface(interface),
            _bulkBuilder(interface->makeBulkBuilder(opCtx, true, false)) {
        }

    public:
        OperationContext* _opCtx;
        SharedBufferFragmentBuilder _pooledBuilder;
        const std::unique_ptr<SortedDataInterface>& _interface;
        std::unique_ptr<SortedDataBuilderInterface> _bulkBuilder;
    };

    static VectorSimilarityEnum getDefaultSimilarity(IndexType indexType) {
        if (indexType == IndexType::INDEX_SPARSE_VECTOR) {
            return VectorSimilarityEnum::DOT_PRODUCT;
        }
        return VectorSimilarityEnum::EUCLIDEAN;
    }

    static vector_index::SimilarityType getSimilarityType(
        VectorSimilarityEnum similarity
    ) {
        switch (similarity) {
            case VectorSimilarityEnum::EUCLIDEAN:
                return vector_index::SimilarityType::EUCLIDEAN;
            case VectorSimilarityEnum::COSINE:
                return vector_index::SimilarityType::COSINE;
            case VectorSimilarityEnum::DOT_PRODUCT:
                return vector_index::SimilarityType::DOT_PRODUCT;
            default:
                uasserted(ErrorCodes::InternalError, "unknown similarity function");
        }
    }

protected:
    virtual void _truncateImpl(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface
    ) = 0;

    virtual StatusWith<VectorIndexMetadataDigest> _loadMetadataImpl(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface,
        std::map<std::string, std::any>& quantizerInfo
    ) = 0;

    virtual Status _prepareAsEmptyImpl(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface>& interface,
        const CollectionPtr& collection
    ) = 0;

    virtual Status _prepareRebuildImpl(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface>& interface,
        const CollectionPtr& collection
    ) = 0;

    class MetadataFetcher {
    public:
        MetadataFetcher(
            const NamespaceString& ns,
            const std::string& indexName
        ) : _ns(ns),
            _indexName(indexName) {
        }
        virtual ~MetadataFetcher() = default;

        virtual Status init() = 0;
        virtual StatusWith<bool> moreMetadata() = 0;
        virtual StatusWith<BSONObj> nextMetadata(OperationContext* opCtx) = 0;

    protected:
        NamespaceString _ns;
        std::string _indexName;
    };

    class RemoteMetadataFetcher : public MetadataFetcher {
    public:
        RemoteMetadataFetcher(
            const NamespaceString& ns,
            const std::string& indexName,
            DBClientConnection* remoteClient
        ) : MetadataFetcher(ns, indexName),
            _remoteClient(remoteClient) {
        }

        ~RemoteMetadataFetcher() = default;

        virtual Status init() override;
        virtual StatusWith<bool> moreMetadata() override;
        virtual StatusWith<BSONObj> nextMetadata(OperationContext* opCtx) override;

    protected:
        DBClientConnection* _remoteClient;
        std::unique_ptr<DBClientCursor> _cursor;
    };

    class LocalMetadataFetcher : public MetadataFetcher {
    public:
        LocalMetadataFetcher(
            const NamespaceString& ns,
            const std::string& indexName,
            VectorIndexInterface* source
        ) : MetadataFetcher(ns, indexName),
            _source(source) {
        }

        ~LocalMetadataFetcher() = default;

        virtual Status init() override;
        virtual StatusWith<bool> moreMetadata() override;
        virtual StatusWith<BSONObj> nextMetadata(OperationContext* opCtx) override;

    protected:
        VectorIndexInterface* _source;
        enum class Stage {
            kInit,
            kMetadata,
            kQuantizer,
            kIndex,
            kDone,
        };
        Stage _stage = Stage::kInit;
        size_t _index = 0;
        VectorIndexMetadata _metadata;
    };

    Status _prepareFromMetadata(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface>& interface,
        const CollectionPtr& collection,
        MetadataFetcher& fetcher
    );

    struct InitMetadataContext {
        bool _gotMetadata = false;
        VectorIndexMetadataRecord _metadataRecord;
        vector_index::ClusterInitContext _indexContext;
        vector_index::ClusterInitContext _quantizerContext;
    };

    Status _prepareFromMetadata(
        OperationContext* opCtx,
        const CollectionPtr& collection,
        InitMetadataContext& initContext,
        const BSONObj& boMetadata
    );

    virtual Status _prepareFromMetadataImpl(
        OperationContext* opCtx,
        const VectorIndexMetadata& metadata
    ) = 0;

    virtual Status _prepareFromMetadataImpl(
        OperationContext* opCtx,
        const VectorIndexCentroid& centroid,
        vector_index::ClusterInitContext& context
    ) = 0;

    virtual Status _prepareFromMetadataImplDone(
         OperationContext* opCtx,
        const VectorIndexMetadata& metadata,
        const vector_index::ClusterInitContext& context
    ) = 0;

    Status _saveMetadata(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface>& interface,
        const CollectionPtr& collection
    );

    virtual Status _saveMetadataImpl(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface>& interface,
        const CollectionPtr& collection,
        const std::map<std::string, std::any>& quantizerInfo
    ) = 0;

    virtual void _getStatsImpl(
        OperationContext* opCtx,
        MutableDocument& res,
        bool diagnostic
    ) = 0;

    virtual boost::optional<VectorIndexClusterMetadata> _getIndexMetadataImpl(
        OperationContext* opCtx
    ) = 0;

    virtual boost::optional<VectorIndexCentroid> _getIndexCentroidImpl(
        OperationContext* opCtx,
        size_t index
    ) = 0;

    virtual bool _validateExtraKeyImpl(
        const KeyString::Value& keyString,
        IndexExtraValidateResult* result,
        bool firstPass
    ) const = 0;

    class SparseVectorStats {
    public:
        SparseVectorStats() = default;
        ~SparseVectorStats() = default;

        void onInsert(uint32_t dimensions, uint32_t nonZeroCount) {
            std::unique_lock lock(_mutex);
            _maxDimensions = std::max(_maxDimensions, dimensions);
            ++_records;
            _nonZeroCount += nonZeroCount;
        }

        void onDelete(uint32_t dimensions, uint32_t nonZeroCount) {
            std::unique_lock lock(_mutex);
            --_records;
            _nonZeroCount -= nonZeroCount;
        }

        void onUpdate(
            uint32_t oldDimensions, uint32_t newDimensions,
            uint32_t oldNonZeroCount, uint32_t newNonZeroCount
        ) {
            std::unique_lock lock(_mutex);
            _maxDimensions = std::max(_maxDimensions, newDimensions);
            _nonZeroCount += newNonZeroCount;
            _nonZeroCount -= oldNonZeroCount;
        }

        void getStats(
            OperationContext* opCtx,
            MutableDocument& res,
            bool diagnostic
        ) {
            std::shared_lock lock(_mutex);
            BSONObjBuilder builder;
            builder.append("maxDimensions", static_cast<long long>(_maxDimensions));
            double avgDensity = 0.0;
            if (_records > 0 && _maxDimensions > 0) {
                avgDensity = static_cast<double>(_nonZeroCount) / _records / _maxDimensions;
            }
            builder.append("avgDensity", avgDensity);
            res["sparseVectorStats"] = Value(builder.obj());
        }

    protected:
        std::shared_mutex _mutex;
        uint32_t _maxDimensions{0};
        uint64_t _records{0};
        uint128_t _nonZeroCount{0};
    };

protected:
    const IndexCatalogEntry* const _entry;
    const VectorSearchDefinition& _definition;
    std::string _keyPath;
    IndexType _indexType = IndexType::INDEX_VECTOR;

    std::unique_ptr<vector_index::Normalizer> _normalizer;
    std::unique_ptr<vector_index::SpaceInterface> _space;
    std::unique_ptr<vector_index::QuantizerInterface> _quantizer;

    bool _metadataReady = false;
    SparseVectorStats _sparseVectorStats;
};

}  // namespace mongo
