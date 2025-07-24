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

#include "mongo/db/index/vector_index_interface.h"
#include "mongo/db/storage/storage_cached_extension.h"

namespace mongo {

class IndexCacheManager : public StorageCachedExtension {
public:
    IndexCacheManager();
    virtual ~IndexCacheManager();

    static std::shared_ptr<IndexCacheManager> get(ServiceContext* serviceCtx);
    static std::shared_ptr<IndexCacheManager> get(OperationContext* opCtx);
    static void set(ServiceContext* serviceCtx, std::shared_ptr<IndexCacheManager> mgr);

    virtual Status onRecovery(OperationContext* opCtx, bool fromUnclean, bool readonly) override;
    virtual void onFlush(OperationContext* opCtx) override;
    virtual void onBackup(OperationContext* opCtx) override;

    virtual std::string getName() const override {
        return "IndexCacheManager";
    }

    void registerIndex(std::shared_ptr<const IndexCatalogEntry> index);
    void unregisterIndex(const std::string& ident);

    void backgroundFlush(
        OperationContext* opCtx,
        Counter64& subPassCounter,
        IndexCacheFlushStats& flushStats
    );

    size_t getIndexCount() {
        std::shared_lock<std::shared_mutex> lock(_mutex);
        return _indexMap.size();
    }

    std::vector<std::pair<RecordId, std::string>> getRebuildIndexes();
    std::vector<std::pair<RecordId, std::string>> getIndexes();

    std::shared_mutex& getMutex() {
        return _mutex;
    }

    bool registerRebuild(const std::string& ident, bool isSource);
    void unmarkRebuilding(const std::string& ident);

protected:
    std::shared_mutex _mutex;
    // ident -> catalog entry
    std::map<std::string, std::shared_ptr<const IndexCatalogEntry>> _indexMap;
};

}  // namespace mongo
