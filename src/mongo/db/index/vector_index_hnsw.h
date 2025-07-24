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

#include "mongo/db/index/vector_index_interface.h"
#include "mongo/db/index/vector_index/hnswlib/hnswlib.h"

namespace mongo {

class VectorIndexHNSW : public VectorIndexInterface {
protected:
    class VectorSearchContextHNSW;

public:
    using HNSWIndex = hnswlib::HierarchicalNSW;
    using HNSWNodeIDSet = std::set<hnswlib::tableint>;
    using HNSWNodeIDMap = std::map<hnswlib::labeltype, hnswlib::tableint>;
    class VectorIndexHNSWChange;

    VectorIndexHNSW(const IndexCatalogEntry* entry,
                    const VectorSearchDefinition& definition);
    virtual ~VectorIndexHNSW();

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
    ) override {}

    virtual bool flushCache(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface,
        bool isMonitorClient,
        size_t batchSize,
        IndexCacheFlushStats& flushStats
    ) override;
    virtual bool needRecoveryCache() override {
        // always recover from cache
        return true;
    }
    virtual Status loadCache(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface
    ) override;

    virtual Timestamp getLoadedTimestamp() override {
        return _oplogTimestamp;
    }

    virtual bool needCacheConsist() const override {
        return true;
    }

    virtual bool isCacheEmpty() const override;

    virtual bool keyHasExtraInfo() const override {
        return true;
    }

    virtual void fullValidate(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface,
        int64_t* numKeys,
        IndexValidateResults* fullResults
    ) override;

    virtual void close(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface
    ) override;

    void commitForCreatedIDSet(const HNSWNodeIDSet& createdIDSet,
                               const Timestamp& ts);
    void commitForDeletedIDSet(const HNSWNodeIDSet& deletedIDSet,
                               const Timestamp& ts);
    void rollbackForCreatedIDSet(const HNSWNodeIDSet& createdIDSet);
    void rollbackForDeletedIDSet(const HNSWNodeIDSet& deletedIDSet);
    void rollbackForUpdatedIDMap(const HNSWNodeIDMap& updatedIDMap);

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
        MutableDocument& res,
        bool diagnostic
    ) override;

    virtual boost::optional<VectorIndexClusterMetadata> _getIndexMetadataImpl(
        OperationContext* opCtx
    ) override {
        return boost::none;
    }

    virtual boost::optional<VectorIndexCentroid> _getIndexCentroidImpl(
        OperationContext* opCtx,
        size_t index
    ) override {
        return boost::none;
    }

    virtual bool _validateExtraKeyImpl(
        const KeyString::Value& keyString,
        IndexExtraValidateResult* result,
        bool firstPass
    ) const override;

    bool _validateExtraKeyV0(
        const KeyString::Value& keyString,
        IndexExtraValidateResult* result,
        bool firstPass
    ) const;

    bool _validateExtraKeyV1(
        const KeyString::Value& keyString,
        IndexExtraValidateResult* result,
        bool firstPass
    ) const;

    bool _validateExtraKeyVectorV1(
        const KeyString::Value& keyString,
        hnswlib::tableint nodeID,
        IndexExtraValidateResult* result,
        bool firstPass
    ) const;

    bool _validateExtraKeySparseVectorV1(
        const KeyString::Value& keyString,
        hnswlib::tableint nodeID,
        IndexExtraValidateResult* result,
        bool firstPass
    ) const;

    bool _validateExtraKeyLinksV1(
        const KeyString::Value& keyString,
        hnswlib::tableint nodeID,
        IndexExtraValidateResult* result,
        bool firstPass
    ) const;

    std::unique_ptr<HNSWIndex> _createIndex(const VectorSearchDefinition& definition);
    void _saveIndexMetadata(
        OperationContext* opCtx,
        uint64_t innerVersion,
        hnswlib::tableint durationVersion,
        hnswlib::tableint durationCount
    );
    void _buildStorageInfoV0(
        OperationContext* opCtx,
        std::map<std::string, std::any>& extraInfoMap,
        uint64_t innerVersion
    );
    void _buildStorageInfoV1(
        OperationContext* opCtx,
        std::map<std::string, std::any>& extraInfoMap,
        uint64_t innerVersion,
        hnswlib::tableint durationVersion,
        hnswlib::tableint durationCount
    );
    Timestamp _acquireOplogTimestamp(OperationContext* opCtx);
    StatusWith<VectorIndexMetadataDigest> _loadMetadata(OperationContext* opCtx);
    Status _loadIndexMetadata(
        const std::map<std::string, std::any>& hnswExtraInfo,
        std::unique_ptr<VectorIndexHNSW::HNSWIndex>& index
    );
    Status _loadStorageInfoV0(
        std::map<std::string, std::any>& extraInfoMap
    );
    Status _loadStorageInfoV1(
        std::map<std::string, std::any>& extraInfoMap
    );

    enum class DurationStage {
        kRBVector = 0,
        kIncrementalLinks = 1,
        kFinished = 2
    };

    class DurationContext {
    public:
        hnswlib::tableint _targetCount = 0;
        hnswlib::tableint _lastCount = 0;
        hnswlib::tableint _targetVersion = 0;
        hnswlib::tableint _lastVersion = 0;
        hnswlib::tableint _targetDirtyCount = 0;
        hnswlib::tableint _pausedDirtyCount = 0;
        uint64_t _savedVersion = 0;
        uint64_t _innerVersion = 0;
        hnswlib::tableint _pausedCount = 0;
        uint64_t _pausedTime = 0;

        DurationStage _stage = DurationStage::kRBVector;

        bool hasChanges() const {
            return _savedVersion != _innerVersion;
        }

        bool isFinished() const {
            return _stage == DurationStage::kFinished;
        }

        void setFinished() {
            _stage = DurationStage::kFinished;
        }
    };

    DurationContext _getOrCreateDurationContext(bool restart = false, bool forceChange = false);
    void _commitDurationContext(
        OperationContext* opCtx,
        const DurationContext& durationContext
    );
    void _pauseDurationContext(const DurationContext& durationContext);

    typedef std::function<
        Status(
            const KeyString::Value&,
            const RecordId&,
            const BSONObj&
        )
    > LoadDataFunc;

    static StatusWith<size_t> _loadDataRoutine(
        const IndexDescriptor* descriptor,
        std::unique_ptr<HNSWIndex>& index,
        const StringData& routineName,
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface,
        LoadDataFunc loadFunc,
        const BSONObj& startPosition,
        boost::optional<BSONObj> endPosition = boost::none
    );

    typedef std::function<void(KeyString::PooledBuilder&, hnswlib::tableint)> SaveDataFunc;
    typedef std::function<bool(hnswlib::tableint)> FilterDataFunc;
    typedef std::function<void(hnswlib::tableint)> OnSavedDataFunc;

    struct SaveResult {
        size_t scannedCount = 0;
        size_t savedCount = 0;
        size_t skippedCount = 0;
        hnswlib::tableint scannedNodeID = 0;
        bool isFinished = false;
    };

    static StatusWith<SaveResult> _saveDataRoutine(
        const IndexDescriptor* descriptor,
        std::unique_ptr<HNSWIndex>& index,
        const StringData& routineName,
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface,
        IndexCacheFlushStats& flushStats,
        SaveDataFunc saveFunc,
        size_t startNodeID = 0,
        boost::optional<size_t> optionalEndNodeID = boost::none,
        boost::optional<int32_t> keyPrefix = boost::none,
        boost::optional<FilterDataFunc> filterFunc = boost::none,
        boost::optional<OnSavedDataFunc> onSavedFunc = boost::none,
        bool useUpdate = false,
        size_t batchSize = 0
    );

    Status _loadDataV0(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface
    );

    Status _loadDataV1(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface
    );

    Status _loadVectorV1(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface,
        hnswlib::tableint durationCount,
        std::unordered_set<hnswlib::tableint>& markDeletedSet
    );

    Status _loadLinksV1(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface,
        hnswlib::tableint durationCount,
        std::unordered_set<hnswlib::tableint>& markDeletedSet
    );

    Status _loadIncrementalV1(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface,
        hnswlib::tableint durationCount,
        const std::unordered_set<hnswlib::tableint>& markDeletedSet
    );

    Status _loadIncrementalDelVectorV1(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface,
        const std::unordered_set<hnswlib::tableint>& markDeletedSet
    );

    Status _loadIncrementalVectorV1(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface,
        hnswlib::tableint durationCount
    );

    StatusWith<hnswlib::tableint> _parseNodeID(
        const BSONObj& key,
        boost::optional<int32_t> expectedPrefix = boost::none
    ) const;

    Status _saveDataV0(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface>& interface,
        std::unique_ptr<HNSWIndex>& index,
        IndexCacheFlushStats& flushStats
    );

    Status _saveIncrementalV1(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface>& interface,
        std::unique_ptr<HNSWIndex>& index,
        DurationContext& durationContext,
        size_t batchSize,
        IndexCacheFlushStats& flushStats
    );

    StatusWith<SaveResult> _saveIncrementalRBVectorV1(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface>& interface,
        std::unique_ptr<HNSWIndex>& index,
        const DurationContext& durationContext,
        IndexCacheFlushStats& flushStats
    );

    StatusWith<SaveResult> _saveIncrementalLinksV1(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface>& interface,
        std::unique_ptr<HNSWIndex>& index,
        const DurationContext& durationContext,
        size_t batchSize,
        IndexCacheFlushStats& flushStats
    );

    StatusWith<SaveResult> _saveVectorV1Routine(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface>& interface,
        std::unique_ptr<HNSWIndex>& index,
        const StringData& routineName,
        IndexCacheFlushStats& flushStats,
        size_t startNodeID = 0,
        boost::optional<size_t> optionalEndNodeID = boost::none,
        boost::optional<FilterDataFunc> filterFunc = boost::none,
        bool useUpdate = false
    );

    StatusWith<SaveResult> _saveLinksV1Routine(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface>& interface,
        std::unique_ptr<HNSWIndex>& index,
        const StringData& routineName,
        IndexCacheFlushStats& flushStats,
        size_t startNodeID = 0,
        boost::optional<size_t> optionalEndNodeID = boost::none,
        boost::optional<FilterDataFunc> filterFunc = boost::none,
        boost::optional<OnSavedDataFunc> onSavedFunc = boost::none,
        bool useUpdate = false,
        size_t batchSize = 0
    );

    std::string _dumpData(const void* data, size_t size);

    StatusWith<hnswlib::tableint> _insert(
        const vector_index::Vector &vec,
        const RecordId& loc,
        std::shared_lock<std::shared_mutex>& lock,
        bool replaceOnDuplicated,
        hnswlib::timestamp createdTS
    );

    Status _insertVectorToDisk(
        OperationContext* opCtx,
        const RecordId& loc,
        hnswlib::tableint nodeID,
        const std::unique_ptr<SortedDataInterface> &interface
    );

    Status _insertVectorToDiskV0(
        OperationContext* opCtx,
        const RecordId& loc,
        hnswlib::tableint nodeID,
        const std::unique_ptr<SortedDataInterface> &interface
    ) {
        return Status::OK();
    }

    Status _insertVectorToDiskV1(
        OperationContext* opCtx,
        const RecordId& loc,
        hnswlib::tableint nodeID,
        const std::unique_ptr<SortedDataInterface> &interface
    );

    Status _updateVectorToDisk(
        OperationContext* opCtx,
        const RecordId& loc,
        hnswlib::tableint nodeID,
        const std::unique_ptr<SortedDataInterface> &interface
    );

    Status _updateVectorToDiskV0(
        OperationContext* opCtx,
        const RecordId& loc,
        hnswlib::tableint nodeID,
        const std::unique_ptr<SortedDataInterface> &interface
    ) {
        return Status::OK();
    }

    Status _updateVectorToDiskV1(
        OperationContext* opCtx,
        const RecordId& loc,
        hnswlib::tableint nodeID,
        const std::unique_ptr<SortedDataInterface> &interface
    );

    Status _resize(size_t lastMaxElements);
    Status _resizeInLock();

    // created node ID, deleted node ID
    std::tuple<const HNSWNodeIDSet&, const HNSWNodeIDSet&> _getChangedNodeIDSet(OperationContext* opCtx);

    boost::optional<DurationContext> _getDurationContextSnapshot();

    void _buildIndexStats(
        BSONObjBuilder& builder,
        std::unique_ptr<HNSWIndex>& index,
        boost::optional<DurationContext>& durationContextSnapshot,
        bool diagnostic
    );

protected:
    uint64_t _savedVersion = 0;
    std::atomic<uint64_t> _innerVersion{0};
    std::shared_mutex _durationContextLock;
    boost::optional<DurationContext> _durationContext = boost::none;

    bool _serviceActived = false;
    Timestamp _oplogTimestamp;
    std::unique_ptr<HNSWIndex> _index;

    // to protect resize session
    std::timed_mutex _metadataLock;

    std::shared_mutex _writeLock;
    mutable std::shared_mutex _readLock;

    std::map<std::string, std::any> _quantizerInfo;
};

}  // namespace mongo
