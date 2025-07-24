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

#define MONGO_LOGV2_DEFAULT_COMPONENT ::mongo::logv2::LogComponent::kVectorIndex

#include "mongo/platform/basic.h"

#include "mongo/db/index/vector_index_monitor.h"

#include "mongo/db/catalog_raii.h"
#include "mongo/db/commands/fsync_locked.h"
#include "mongo/db/commands/server_status_metric.h"
#include "mongo/db/index/index_descriptor.h"
#include "mongo/db/index/index_cache_manager.h"
#include "mongo/db/namespace_string.h"
#include "mongo/db/service_context.h"
#include "mongo/db/storage/durable_catalog.h"
#include "mongo/logv2/log.h"
#include "mongo/stdx/thread.h"
#include "mongo/util/background.h"
#include "mongo/util/concurrency/idle_thread_block.h"
#include "mongo/db/index/vector_index_gen.h"
#include "mongo/db/index/vector_index/vector_index_memory_manager.h"

namespace mongo {

class VectorIndexMonitor;

namespace {

const auto getVectorIndexMonitor = ServiceContext::declareDecoration<std::unique_ptr<VectorIndexMonitor>>();

}  // namespace

MONGO_FAIL_POINT_DEFINE(hangVectorIndexMonitorBetweenPasses);

Counter64 vectorIndexPasses;
Counter64 vectorIndexSubPasses;
IndexCacheFlushStats vectorIndexFlushStats;

ServerStatusMetricField<Counter64> vectorIndexPassesDisplay(
    "vectorIndex.duration.passes", &vectorIndexPasses);
ServerStatusMetricField<Counter64> vectorIndexSubPassesDisplay(
    "vectorIndex.duration.subPasses", &vectorIndexSubPasses);
ServerStatusMetricField<Counter64> vectorIndexDurationCountDisplay(
    "vectorIndex.duration.flushedCount", &(vectorIndexFlushStats._flushedCounter));
ServerStatusMetricFuncField vectorIndexMaxCacheSizeGBDisplay(
    "vectorIndex.cache.maxSizeGB",
    [](BSONObjBuilder& b, const std::string& n) {
        int limit = gVectorIndexMaxCacheSizeGB.load();
        if (0 == limit) {
            b.append(n, "unlimited");
        } else {
            b.appendNumber(n, limit);
        }
    }
);
ServerStatusMetricFuncField vectorIndexUsedCacheSizeGBDisplay(
    "vectorIndex.cache.usedSizeGB",
    [](BSONObjBuilder& b, const std::string& n) {
        b.appendNumber(n, vector_index::getVectorIndexMemoryUsedGB());
    }
);
ServerStatusMetricFuncField vectorIndexNumDisplay(
    "vectorIndex.numIndexes",
    [](BSONObjBuilder& b, const std::string& n) {
        b.appendNumber(
            n,
            (long long)(IndexCacheManager::get(
                getGlobalServiceContext())->getIndexCount())
        );
    }
);

class VectorIndexMonitor : public BackgroundJob {
public:
    explicit VectorIndexMonitor() : BackgroundJob(false /* selfDelete */) {}

    static VectorIndexMonitor* get(ServiceContext* serviceCtx) {
        return getVectorIndexMonitor(serviceCtx).get();
    }

    static void set(ServiceContext* serviceCtx, std::unique_ptr<VectorIndexMonitor> monitor) {
        auto& vectorIndexMonitor = getVectorIndexMonitor(serviceCtx);
        if (vectorIndexMonitor) {
            invariant(!vectorIndexMonitor->running(),
                      "Tried to reset the VectorIndexMonitor without shutting down the original instance.");
        }

        invariant(monitor);
        vectorIndexMonitor = std::move(monitor);
    }

    std::string name() const {
        return "VectorIndexMonitor";
    }

    void run() {
        ThreadClient tc(name(), getGlobalServiceContext());

        {
            stdx::lock_guard<Client> lk(*tc.get());
            tc.get()->setSystemOperationKillableByStepdown(lk);
        }

        while (true) {
            {
                // Wait until either vectorIndexMonitorSleepSecs passes or a shutdown is requested.
                auto deadline = Date_t::now() + Seconds(gVectorIndexMonitorSleepSecs.load());
                stdx::unique_lock<Latch> lk(_stateMutex);

                MONGO_IDLE_THREAD_BLOCK;
                _shuttingDownCV.wait_until(
                    lk, deadline.toSystemTimePoint(), [&] { return _shuttingDown; });

                if (_shuttingDown) {
                    return;
                }
            }

            LOGV2_DEBUG(7000310, 3, "thread awake");

            if (!gVectorIndexMonitorEnabled.load()) {
                LOGV2_DEBUG(7000311, 1, "disabled");
                continue;
            }

            if (lockedForWriting()) {
                // Note: this is not perfect as you can go into fsync+lock between this and actually
                // doing the delete later.
                LOGV2_DEBUG(7000312, 3, "locked for writing");
                continue;
            }

            try {
                doPass();
            } catch (std::exception& e) {
                LOGV2_DEBUG(7000313, 1, "got exception", "exception"_attr = e.what());
            }
        }
    }

    /**
     * Signals the thread to quit and then waits until it does.
     */
    void shutdown() {
        LOGV2(7000315, "Shutting down vector index monitor thread");
        {
            stdx::lock_guard<Latch> lk(_stateMutex);
            _shuttingDown = true;
            _shuttingDownCV.notify_one();
        }
        wait();
        LOGV2(7000316, "Finished shutting down vector index monitor thread");
    }

private:
    /**
     * Gets all TTL specifications for every collection and deletes expired documents.
     */
    void doPass() {
        const ServiceContext::UniqueOperationContext opCtxPtr = cc().makeOperationContext();
        OperationContext* opCtx = opCtxPtr.get();

        hangVectorIndexMonitorBetweenPasses.pauseWhileSet(opCtx);

        // Increment the metric after the TTL work has been finished.
        ON_BLOCK_EXIT([&] { vectorIndexPasses.increment(); });

        IndexCacheManager::get(opCtx)->backgroundFlush(opCtx, vectorIndexSubPasses, vectorIndexFlushStats);
    }

    // Protects the state below.
    mutable Mutex _stateMutex = MONGO_MAKE_LATCH("VectorIndexMonitorStateMutex");

    // Signaled to wake up the thread, if the thread is waiting. The thread will check whether
    // _shuttingDown is set and stop accordingly.
    mutable stdx::condition_variable _shuttingDownCV;

    bool _shuttingDown = false;
};

void startVectorIndexMonitor(ServiceContext* serviceContext) {
    {
        ServiceContext::UniqueOperationContext opCtxPtr;
        OperationContext* opCtx = cc().getOperationContext();
        if (!opCtx) {
            opCtxPtr = cc().makeOperationContext();
            opCtx = opCtxPtr.get();
        }
        auto rebuildIndexes = IndexCacheManager::get(opCtx)->getRebuildIndexes();
        for (auto& [catalogId, indexName] : rebuildIndexes) {
            auto entryRes = DurableCatalog::get(opCtx)->checkAndGetEntry(catalogId);
            if (!entryRes) {
                continue;
            }
            auto nss = entryRes->nss;
            AutoGetCollection autoColl(opCtx, nss, MODE_X);
            CollectionWriter collection(opCtx, autoColl);
            WriteUnitOfWork wunit(opCtx);
            Collection* coll = collection.getWritableCollection();
            IndexCatalog* indexCatalog = coll->getIndexCatalog();
            const IndexDescriptor* desc = indexCatalog->findIndexByName(opCtx, indexName);
            if (desc) {
                LOGV2_INFO(
                    7000328,
                    "Got rebuilding index",
                    "namespace"_attr = nss,
                    "indexName"_attr = indexName,
                    "index"_attr = desc->infoObj()
                );
                invariantStatusOK(indexCatalog->dropIndex(opCtx, coll, desc));
            }
            wunit.commit();
        }
    }
    std::unique_ptr<VectorIndexMonitor> vectorIndexMonitor = std::make_unique<VectorIndexMonitor>();
    vectorIndexMonitor->go();
    VectorIndexMonitor::set(serviceContext, std::move(vectorIndexMonitor));
}

void shutdownVectorIndexMonitor(ServiceContext* serviceContext) {
    VectorIndexMonitor* vectorIndexMonitor = VectorIndexMonitor::get(serviceContext);
    // We allow the VectorIndexMonitor not to be set in case shutdown occurs before the thread has been
    // initialized.
    if (vectorIndexMonitor) {
        vectorIndexMonitor->shutdown();
    }
}

}  // namespace mongo
