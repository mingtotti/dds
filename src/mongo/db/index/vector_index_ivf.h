/**
 *    Copyright (C) 2023-present SequoiaDB, Inc.
 *
 *    This program is free software: you can redistribute it and/or modify
 *    it under the terms of the Server Side Public License, version 1,
 *    as published by SequoiaDB, Inc.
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

#include "mongo/db/index/vector_index_interface.h"
#include "mongo/db/index/vector_index/cluster/cluster.h"

namespace mongo {

class VectorIndexIVF : public VectorIndexInterface {
protected:
    class VectorSearchContextIVF;
    class IndexExtraValidateResultIVF;

public:
    VectorIndexIVF(const IndexCatalogEntry* entry,
                   const VectorSearchDefinition& definition);
    virtual ~VectorIndexIVF();

    virtual Status insert(
        OperationContext* opCtx,
        const CollectionPtr& collection,
        const vector_index::Vector &vec,
        const RecordId& loc,
        const InsertDeleteOptions& options,
        const std::unique_ptr<SortedDataInterface> &interface
    ) override;
    virtual Status insertForRebuild(
        OperationContext* opCtx,
        const vector_index::Vector &vec,
        const RecordId& loc,
        bool replaceOnDuplicated,
        const std::unique_ptr<SortedDataInterface> &interface
    ) override;
    virtual Status optimizeForRebuild(OperationContext* opCtx) override;
    virtual Status commitRebuild(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface
    ) override;
    virtual void remove(
        OperationContext* opCtx,
        const CollectionPtr& collection,
        const RecordId& loc,
        const InsertDeleteOptions& options,
        const std::unique_ptr<SortedDataInterface> &interface
    ) override;
    virtual Status update(
        OperationContext* opCtx,
        const CollectionPtr& collection,
        const vector_index::Vector &vec,
        const RecordId& loc,
        const InsertDeleteOptions& options,
        const std::unique_ptr<SortedDataInterface> &interface
    ) override;

    virtual std::unique_ptr<VectorSearchContext>
    createSearchContext(
        vector_index::Vector &&query,
        const VectorSearchSpec& request,
        long long limit
    ) override;

    virtual VectorIndexInterface::SearchResult search(
        OperationContext* opCtx,
        VectorSearchContext& context,
        const std::unique_ptr<SortedDataInterface> &interface
    ) override;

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
    ) override;

    virtual bool flushCache(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface,
        bool isMonitorClient,
        size_t batchSize,
        IndexCacheFlushStats& flushStats
    ) override;
    virtual void flushStats(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface
    ) override;
    virtual bool needRecoveryCache() override {
        return !(_metadataReady);
    }
    virtual Status loadCache(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface
    ) override;

    virtual Timestamp getLoadedTimestamp() override {
        return Timestamp();
    }

    virtual bool needCacheConsist() const override {
        return false;
    }

    virtual bool isCacheEmpty() const override;

    virtual void repairExtraKey(
        OperationContext* opCtx,
        IndexExtraValidateResult* result
    ) override;

    virtual bool keyHasExtraInfo() const override {
        return true;
    }

    virtual std::unique_ptr<IndexExtraValidateResult>
    createExtraValidateResult() const override;

    virtual void close(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface
    ) override {
    }

protected:
    virtual void _truncateImpl(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface
    ) override;

    virtual StatusWith<VectorIndexMetadataDigest> _loadMetadataImpl(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface,
        std::map<std::string, std::any>& quantizerInfo
    ) override;

    virtual Status _prepareAsEmptyImpl(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface>& interface,
        const CollectionPtr& collection
    ) override;

    virtual Status _prepareRebuildImpl(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface>& interface,
        const CollectionPtr& collection
    ) override;

    virtual Status _prepareFromMetadataImpl(
        OperationContext* opCtx,
        const VectorIndexMetadata& metadata
    ) override;

    virtual Status _prepareFromMetadataImpl(
        OperationContext* opCtx,
        const VectorIndexCentroid& centroid,
        vector_index::ClusterInitContext& context
    ) override;

    virtual Status _prepareFromMetadataImplDone(
         OperationContext* opCtx,
        const VectorIndexMetadata& metadata,
        const vector_index::ClusterInitContext& context
    ) override;

    virtual Status _saveMetadataImpl(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface>& interface,
        const CollectionPtr& collection,
        const std::map<std::string, std::any>& quantizerInfo
    ) override;

    virtual void _getStatsImpl(
        OperationContext* opCtx,
        MutableDocument& res
    ) override;

    virtual boost::optional<VectorIndexClusterMetadata> _getIndexMetadataImpl(
        OperationContext* opCtx
    ) override;

    virtual boost::optional<VectorIndexCentroid> _getIndexCentroidImpl(
        OperationContext* opCtx,
        size_t index
    ) override;

    virtual bool _validateExtraKeyImpl(
        const KeyString::Value& keyString,
        IndexExtraValidateResult* result,
        bool firstPass
    ) const override;

    void _saveIndexMetadata(
        OperationContext* opCtx,
        const std::map<std::string, std::any>& quantizerInfo
    );
    Status _saveCentroids(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface>& interface
    );
    Status _loadCentroids(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface>& interface
    );
    Status _updateCentroids(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface>& interface,
        IndexCacheFlushStats& flushStats
    );

    typedef std::pair<int32_t, const void*> CentroidVector;
    StatusWith<CentroidVector>
    _checkCentroid(const KeyString::Value& keyString) const;

    size_t _searchCluster(
        OperationContext* opCtx,
        VectorSearchContextIVF& context,
        int32_t index,
        size_t limit,
        std::priority_queue<std::pair<float, RecordId>>& res,
        const std::unique_ptr<SortedDataInterface> &interface
    ) const;

protected:
    size_t _nList;
    bool _quantizeCentroids;
    std::unique_ptr<vector_index::Cluster> _cluster;
    uint64_t _savedVersion = 0;
    std::atomic<uint64_t> _innerVersion{0};
    std::mutex _clusterMutex;
};

}  // namespace mongo
