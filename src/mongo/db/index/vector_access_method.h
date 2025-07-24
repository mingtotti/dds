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

#include "mongo/base/status_with.h"
#include "mongo/db/index/vector_index_interface.h"
#include "mongo/db/storage/sorted_data_interface.h"
#include "mongo/util/shared_buffer_fragment.h"

namespace mongo {

class VectorAccessMethod : public SortedDataIndexAccessMethod {
public:
    VectorAccessMethod(IndexCatalogEntry* btreeState, std::unique_ptr<SortedDataInterface> btree);
    virtual ~VectorAccessMethod();

public:
    virtual void onClose(OperationContext* opCtx) override;
    virtual Status onRecovery(OperationContext* opCtx,
                              const Collection* coll,
                              bool fromUnclean) override;
    virtual bool onFlush(
        OperationContext* opCtx,
        bool isMonitorClient,
        IndexCacheFlushStats& flushStats
    ) override;
    virtual void onBackup(OperationContext* opCtx) override;
    virtual bool needCache() const override {
        return true;
    }
    virtual void getStats(
        OperationContext* opCtx, MutableDocument& res, bool diagnostic
    ) override;
    virtual bool validateExtraKey(
        const KeyString::Value& keyString,
        IndexExtraValidateResult* result,
        bool firstPass
    ) const override;
    virtual void repairExtraKey(
        OperationContext* opCtx,
        IndexExtraValidateResult* result
    ) override {
        return _index->repairExtraKey(opCtx, result);
    }
    virtual bool keyHasExtraInfo() const override {
        return _index->keyHasExtraInfo();
    }

    virtual std::unique_ptr<IndexExtraValidateResult>
    createExtraValidateResult() const override {
        return _index->createExtraValidateResult();
    }

    std::unique_ptr<VectorIndexInterface::VectorSearchContext>
    createSearchContext(
        vector_index::Vector &&query,
        const VectorSearchSpec &request,
        long long limit
    );

    StatusWith<vector_index::Vector>
    generateVector(
        const StringData& arrayName,
        const BSONArray& array,
        bool normalize = true,
        bool quantize = true
    ) {
        return _index->generateVector(
            arrayName, array, normalize, quantize);
    }

    VectorIndexInterface::SearchResult searchKnn(OperationContext* opCtx,
                                                 VectorIndexInterface::VectorSearchContext &context);

    void validate(OperationContext* opCtx,
                  int64_t* numKeys,
                  IndexValidateResults* fullResults) const override;

    std::unique_ptr<BulkBuilder> initiateBulk(
        size_t maxMemoryUsageBytes,
        const boost::optional<IndexStateInfo>& stateInfo,
        StringData dbName
    ) override;

    Status insertForRebuild(OperationContext* opCtx,
                            const BSONObj& obj,
                            const RecordId& loc,
                            bool replaceOnDuplicated);
    Status optimizeForRebuild(OperationContext* opCtx);
    Status commitRebuild(OperationContext* opCtx);

    const VectorSearchDefinition& getDefinition() const {
        return _definition;
    }

    std::shared_ptr<VectorIndexInterface>& getInterface() {
        return _index;
    }

    bool isMetadataReady() const override {
        return _index->isMetadataReady();
    }

    virtual void markRebuilding(RebuildTag tag) override {
        _rebuildingTag = tag;
    }

    virtual void unmarkRebuilding() override {
        _rebuildingTag = RebuildTag::kNone;
    }

    virtual RebuildTag getRebuildingTag() const override {
        return _rebuildingTag;
    }

    virtual Status prepareAsEmpty(
        OperationContext* opCtx,
        const CollectionPtr& collection
    ) override {
        return _index->prepareAsEmpty(opCtx, _newInterface, collection);
    }

    virtual Status prepareRebuild(
        OperationContext* opCtx,
        const CollectionPtr& collection
    ) override;

    virtual bool canPrepareFromMetadata() const override;

    virtual Status prepareFromRemote(
        OperationContext* opCtx,
        const CollectionPtr& collection,
        DBClientConnection* remoteClient
    ) override;

    virtual Status prepareFromLocal(
        OperationContext* opCtx,
        const CollectionPtr& collection,
        IndexAccessMethod* source
    ) override;

    VectorIndexMetadata getIndexMetadata(
        OperationContext* opCtx
    ) {
        return _index->getIndexMetadata(opCtx);
    }

    boost::optional<VectorIndexCentroid> getCentroidMetadata(
        OperationContext* opCtx,
        VectorIndexClusterUsageEnum usage,
        size_t index
    ) {
        return _index->getCentroidMetadata(opCtx, usage, index);
    }

private:
    /**
     * Fills 'keys' with the keys that should be generated for 'obj' on this index.
     *
     * This function ignores the 'multikeyPaths' and 'multikeyMetadataKeys' pointers because text
     * indexes don't support tracking path-level multikey information.
     */
    void doGetKeys(OperationContext* opCtx,
                   const CollectionPtr& collection,
                   SharedBufferFragmentBuilder& pooledBufferBuilder,
                   const BSONObj& obj,
                   GetKeysContext context,
                   KeyStringSet* keys,
                   KeyStringSet* multikeyMetadataKeys,
                   MultikeyPaths* multikeyPaths,
                   boost::optional<RecordId> id) const final;

    virtual Status _onInsert(OperationContext* opCtx,
                             const CollectionPtr& collection,
                             const BSONObj& doc,
                             const RecordId& loc,
                             const InsertDeleteOptions& options) override;

    virtual void _onRemove(OperationContext* opCtx,
                           const CollectionPtr& collection,
                           const BSONObj& doc,
                           const RecordId& loc,
                           const InsertDeleteOptions& options) override;

    virtual Status _onUpdate(OperationContext* opCtx,
                             const CollectionPtr& collection,
                             const BSONObj& oldDoc,
                             const BSONObj& newDoc,
                             const RecordId& loc,
                             const InsertDeleteOptions& options) override;

    Status _rebuild(OperationContext* opCtx,
                    const Collection* collection);


    class BulkBuilderImpl;

protected:
    VectorSearchDefinition _definition;
    std::shared_ptr<VectorIndexInterface> _index;
    RebuildTag _rebuildingTag = RebuildTag::kNone;
};

}  // namespace mongo
