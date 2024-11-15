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

#include "mongo/db/index/vector_index_interface.h"
#include "mongo/db/index/vector_index/hnswlib/hnswlib.h"

namespace mongo {

class VectorIndexHNSW : public VectorIndexInterface {
protected:
    class VectorSearchContextHNSW;

public:
    using HNSWIndex = hnswlib::HierarchicalNSW;
    using HNSWLabelManager = hnswlib::HNSWLabelManager;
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
        const InsertDeleteOptions& options
    ) override;
    virtual Status insertForRebuild(
        OperationContext* opCtx,
        const vector_index::Vector &vec,
        const RecordId& loc,
        bool replaceOnDuplicated
    ) override;
    virtual Status optimizeForRebuild(OperationContext* opCtx) override;
    virtual void remove(
        OperationContext* opCtx,
        const CollectionPtr& collection,
        const RecordId& loc,
        const InsertDeleteOptions& options
    ) override;
    virtual Status update(
        OperationContext* opCtx,
        const CollectionPtr& collection,
        const vector_index::Vector &vec,
        const RecordId& loc,
        const InsertDeleteOptions& options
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

    virtual void save(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface
    ) override;
    virtual void saveStats(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface
    ) override {}
    virtual bool needRecoveryCache() override {
        // always recover from cache
        return true;
    }
    virtual Status loadCache(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface
    ) override;

    virtual void truncate(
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
    virtual void getStats(OperationContext* opCtx, MutableDocument& res) override;
    virtual bool validateExtraKey(
        const KeyString::Value& keyString,
        IndexExtraValidateResult* result,
        bool firstPass
    ) const override;

    virtual bool keyHasExtraInfo() const override {
        return true;
    }

    void commitForCreatedIDSet(const HNSWNodeIDSet& createdIDSet,
                               const Timestamp& ts);
    void commitForDeletedIDSet(const HNSWNodeIDSet& deletedIDSet,
                               const Timestamp& ts);
    void rollbackForUpdatedIDMap(const HNSWNodeIDMap& updatedIDMap);

protected:
    virtual Status _loadMetadataImpl(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface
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

    std::unique_ptr<HNSWIndex> _createIndex(const VectorSearchDefinition& definition);
    void _saveMetadata(OperationContext* opCtx);
    Status _loadMetadata(OperationContext* opCtx);
    Status _loadIndexMetadata(
        const std::map<std::string, std::any>& hnswExtraInfo,
        std::unique_ptr<VectorIndexHNSW::HNSWIndex>& index
    );
    Status _loadData(const KeyString::Value& keyString, BufBuilder &keyBuffer);

    std::string _dumpData(const void* data, size_t size);

    hnswlib::tableint _insert(
        const vector_index::Vector &vec,
        const RecordId& loc,
        std::shared_lock<std::shared_mutex>& lock,
        bool replaceOnDuplicated
    );
    void _resize(size_t lastMaxElements);

    // created node ID, deleted node ID
    std::tuple<const HNSWNodeIDSet&, const HNSWNodeIDSet&> _getChangedNodeIDSet(OperationContext* opCtx);

protected:
    uint64_t _savedVersion = 0;
    std::atomic<uint64_t> _innerVersion{0};
    Timestamp _oplogTimestamp;
    HNSWLabelManager _labelManager;
    std::unique_ptr<HNSWIndex> _index;

    // to protect resize session
    std::mutex _resizeLock;

    std::shared_mutex _writeLock;
    mutable std::shared_mutex _readLock;
};

}  // namespace mongo
