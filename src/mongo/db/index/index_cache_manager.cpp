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

#define MONGO_LOGV2_DEFAULT_COMPONENT ::mongo::logv2::LogComponent::kIndex

#include "mongo/db/index/index_cache_manager.h"

#include "mongo/db/catalog/collection_catalog.h"
#include "mongo/db/catalog_raii.h"
#include "mongo/db/index/vector_access_method.h"
#include "mongo/logv2/log.h"

namespace mongo {

namespace {
const auto getIndexCacheManager =
        ServiceContext::declareDecoration<std::shared_ptr<IndexCacheManager>>();
}

IndexCacheManager::IndexCacheManager() {
}

IndexCacheManager::~IndexCacheManager() {
}

std::shared_ptr<IndexCacheManager> IndexCacheManager::get(ServiceContext* serviceCtx) {
    return getIndexCacheManager(serviceCtx);
}

std::shared_ptr<IndexCacheManager> IndexCacheManager::get(OperationContext* opCtx) {
    return get(opCtx->getServiceContext());
}

void IndexCacheManager::set(ServiceContext* serviceCtx, std::shared_ptr<IndexCacheManager> mgr) {
    auto& globalMgr = getIndexCacheManager(serviceCtx);
    globalMgr = mgr;
}

Status IndexCacheManager::onRecovery(OperationContext* opCtx, bool fromUnclean, bool readonly) {
    std::shared_lock<std::shared_mutex> lock(_mutex);
    for (auto& [_, entry] : _indexMap) {
        auto catalog = CollectionCatalog::get(opCtx);
        auto coll = catalog->lookupCollectionByNamespaceForRead(opCtx, entry->getNSSFromCatalog(opCtx));
        if (coll && entry && entry->accessMethod()) {
            if (!readonly &&
                entry->descriptor()->getVectorSearchDefinition().hasField(
                    VectorSearchDefinition::k_rebuildIndexFieldName)) {
                continue;
            }
            Status res = entry->accessMethod()->onRecovery(opCtx, coll.get(), fromUnclean);
            if (!res.isOK()) {
                return res;
            }
        }
    }
    return Status::OK();
}

void IndexCacheManager::onFlush(OperationContext* opCtx) {
    std::shared_lock<std::shared_mutex> lock(_mutex);
    for (auto& [uuid, entry] : _indexMap) {
        if (entry && entry->accessMethod()) {
            IndexCacheFlushStats stats;
            entry->accessMethod()->onFlush(opCtx, false, stats);
        }
    }
}

void IndexCacheManager::onBackup(OperationContext* opCtx) {
    std::shared_lock<std::shared_mutex> lock(_mutex);
    for (auto& [uuid, entry] : _indexMap) {
        if (entry && entry->accessMethod()) {
            entry->accessMethod()->onBackup(opCtx);
        }
    }
}

void IndexCacheManager::registerIndex(std::shared_ptr<const IndexCatalogEntry> index) {
    std::unique_lock<std::shared_mutex> lock(_mutex);
    _indexMap[index->getIdent()] = index;
}

void IndexCacheManager::unregisterIndex(const std::string& ident) {
    std::unique_lock<std::shared_mutex> lock(_mutex);
    _indexMap.erase(ident);
}

void IndexCacheManager::backgroundFlush(
    OperationContext* opCtx,
    Counter64& subPassCounter,
    IndexCacheFlushStats& flushStats
) {
    std::set<std::string> ongoing;
    {
        std::shared_lock<std::shared_mutex> lock(_mutex);
        for (auto& [uuid, _] : _indexMap) {
            ongoing.insert(uuid);
        }
    }
    do {
        ON_BLOCK_EXIT([&] { subPassCounter.increment(); });
        auto iter = ongoing.begin();
        while (iter != ongoing.end()) {
            std::shared_lock<std::shared_mutex> lock(_mutex);
            auto entryIter = _indexMap.find(*iter);
            if (entryIter == _indexMap.end()) {
                iter = ongoing.erase(iter);
            } else {
                auto entry = entryIter->second;
                if (entry && entry->accessMethod()) {
                    bool finished = entry->accessMethod()->onFlush(opCtx, true, flushStats);
                    if (finished) {
                        iter = ongoing.erase(iter);
                    } else {
                        ++iter;
                    }
                } else {
                    iter = ongoing.erase(iter);
                }
            }
        }
    } while (!ongoing.empty());
}

std::vector<std::pair<RecordId, std::string>>
IndexCacheManager::getRebuildIndexes() {
    std::vector<std::pair<RecordId, std::string>> rebuildIndexes;
    std::shared_lock<std::shared_mutex> lock(_mutex);
    for (auto& [_, entry] : _indexMap) {
        if (entry && entry->descriptor() &&
            entry->descriptor()->getVectorSearchDefinition().hasField(
                VectorSearchDefinition::k_rebuildIndexFieldName)) {
            rebuildIndexes.push_back({entry->getCatalogId(), entry->descriptor()->indexName()});
        }
    }
    return rebuildIndexes;
}

std::vector<std::pair<RecordId, std::string>>
IndexCacheManager::getIndexes() {
    std::vector<std::pair<RecordId, std::string>> indexes;
    std::shared_lock<std::shared_mutex> lock(_mutex);
    for (auto& [_, entry] : _indexMap) {
        if (entry && entry->descriptor()) {
            indexes.push_back({entry->getCatalogId(), entry->descriptor()->indexName()});
        }
    }
    return indexes;
}

bool IndexCacheManager::registerRebuild(const std::string& ident, bool isSource) {
    std::unique_lock<std::shared_mutex> lock(_mutex);
    auto entryIter = _indexMap.find(ident);
    if (entryIter != _indexMap.end()) {
        auto entry = entryIter->second;
        if (entry && entry->accessMethod()) {
            if (!entry->accessMethod()->isRebuilding()) {
                entry->accessMethod()->markRebuilding(
                    isSource ?
                    IndexAccessMethod::RebuildTag::kRebuildSource : IndexAccessMethod::RebuildTag::kRebuildTarget
                );
                return true;
            }
        }
    }
    return false;
}

void IndexCacheManager::unmarkRebuilding(const std::string& ident) {
    std::shared_lock<std::shared_mutex> lock(_mutex);
    auto entryIter = _indexMap.find(ident);
    if (entryIter != _indexMap.end()) {
        auto entry = entryIter->second;
        if (entry && entry->accessMethod()) {
            entry->accessMethod()->unmarkRebuilding();
        }
    }
}

}  // namespace mongo
