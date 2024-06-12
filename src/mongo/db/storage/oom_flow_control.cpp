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

#define MONGO_LOGV2_DEFAULT_COMPONENT ::mongo::logv2::LogComponent::kStorage

#include "mongo/platform/basic.h"

#include "mongo/db/storage/oom_flow_control.h"

#include <algorithm>
#include <fmt/format.h>
#include <limits>

#include "mongo/db/concurrency/flow_control_ticketholder.h"
#include "mongo/db/concurrency/lock_manager_defs.h"
#include "mongo/db/server_options.h"
#include "mongo/db/storage/flow_control.h"
#include "mongo/db/storage/flow_control_parameters_gen.h"
#include "mongo/db/storage/oom_flow_control_parameters_gen.h"
#include "mongo/db/storage/oom_flow_control_parameters.h"
#include "mongo/logv2/log.h"

#if defined(MONGO_HAVE_GPERFTOOLS_TCMALLOC)
#include "mongo/util/tcmalloc_set_parameter.h"
#include <gperftools/malloc_extension.h>
#endif

#define DEBUG_LOG_LEVEL 4

namespace mongo {

namespace {
const auto getOOMFlowControl = ServiceContext::declareDecoration<std::unique_ptr<OOMFlowControl>>();
}

OOMFlowControl::OOMFlowControl()
    : ServerStatusSection("oomFlowControl") {
    _lastTargetWriteTicketsPermitted.store(FlowControl::kMaxTickets);
    _lastTargetReadTicketsPermitted.store(FlowControl::kMaxTickets);
#if defined(MONGO_HAVE_GPERFTOOLS_TCMALLOC)
    syncTCMallocParameters();
#endif
}

OOMFlowControl::~OOMFlowControl() {
}

OOMFlowControl* OOMFlowControl::get(ServiceContext* service) {
    return getOOMFlowControl(service).get();
}

OOMFlowControl* OOMFlowControl::get(ServiceContext& service) {
    return getOOMFlowControl(service).get();
}

OOMFlowControl* OOMFlowControl::get(OperationContext* ctx) {
    return get(ctx->getClient()->getServiceContext());
}

void OOMFlowControl::set(ServiceContext* service,
                         std::unique_ptr<OOMFlowControl> oomFlowControl) {
    auto& global = getOOMFlowControl(service);
    global = std::move(oomFlowControl);
}

void OOMFlowControl::updateLockAcquisitions(std::int64_t curIXLockAcquisitions,
                                            std::int64_t curISLockAcquisitions) {
    static const std::deque<OOMFlowControl::Sample>::size_type gOOMFlowControlMaxSamples{120};
    stdx::lock_guard<Latch> lock(_sampledMutex);
    if (_samples.size() < static_cast<std::deque<Sample>::size_type>(gOOMFlowControlMaxSamples)) {
        _samples.emplace_back(curIXLockAcquisitions, curISLockAcquisitions);
    } else {
        while (_samples.size() >= static_cast<std::deque<Sample>::size_type>(gOOMFlowControlMaxSamples)) {
            _samples.pop_front();
        }
        _samples.emplace_back(curIXLockAcquisitions, curISLockAcquisitions);
    }
    std::int64_t ixRet = 0, isRet = 0;
    if (_samples.size() < 2) {
        ixRet = curIXLockAcquisitions - _lastIXLockAcquisitions;
        isRet = curISLockAcquisitions - _lastISLockAcquisitions;
    } else {
        ixRet = (curIXLockAcquisitions - std::get<0>(_samples.front())) / _samples.size();
        isRet = (curISLockAcquisitions - std::get<1>(_samples.front())) / _samples.size();
    }
    _lastPeriodIXLocksAcquired.store(ixRet);
    _lastPeriodISLocksAcquired.store(isRet);
    _lastIXLockAcquisitions = curIXLockAcquisitions;
    _lastISLockAcquisitions = curISLockAcquisitions;
}

#if defined(MONGO_HAVE_GPERFTOOLS_TCMALLOC)
void OOMFlowControl::updateNumTickets() {
    uint64_t softLimit = gSoftMemoryLimitMB.load();
    size_t usedSizeFromTCMalloc = 0;
    uint64_t lastUsedSize = 0, usedSize = 0;
    OOMFlowControlOperationType curType = gOOMFlowControlOperationType.load();
    int writeRet = FlowControl::kMaxTickets;
    int readRet = FlowControl::kMaxTickets;
    auto ixLockUsed = _lastPeriodIXLocksAcquired.loadRelaxed();
    auto isLockUsed = _lastPeriodISLocksAcquired.loadRelaxed();
    auto ixLockTickets = _lastTargetWriteTicketsPermitted.loadRelaxed();
    auto isLockTickets = _lastTargetReadTicketsPermitted.loadRelaxed();
    if (softLimit == 0) {
        _dismissRisk(kUnlimited);
        return;
    }
    if (!MallocExtension::instance()->GetNumericProperty("generic.heap_size", &usedSizeFromTCMalloc)) {
        _dismissRisk(kFailedToGetHeapSize);
        return;
    }
    usedSize = usedSizeFromTCMalloc >> 20;
    // check whether is under oom risk
    if (usedSize <= softLimit) {
        _dismissRisk(kMemoryUsageBelowSoftLimit, usedSize, softLimit);
        return;
    }
    // check if triggers oom risk
    if (!gIsUnderOOMRisk.load()) {
        lastUsedSize = softLimit;
        gIsUnderOOMRisk.store(true);
        gIsUnderOOMRiskCount.fetchAndAddRelaxed(1);
        setTCMallocParametersUnderOOMRisk();
        LOGV2_WARNING(7000048,
                      "Start to enter OOM risk by memory usage above soft limit.",
                      "usedSizeMB"_attr = usedSize,
                      "softLimitMB"_attr = softLimit);
    } else {
        lastUsedSize = _lastMemUsed;
        gIsUnderOOMRiskTimeMicros.fetchAndAddRelaxed(1000000);
    }
    _lastMemUsed = usedSize;
    if (curType == OOMFlowControlOperationType::kNone) {
        // no flow control
        _lastTargetWriteTicketsPermitted.store(FlowControl::kMaxTickets);
        _lastTargetReadTicketsPermitted.store(FlowControl::kMaxTickets);
        return;
    }
    // calculate ratio of used memory
    double origRatio = 1.0;
    if (usedSize > 0 && lastUsedSize > 0) {
        origRatio = static_cast<double>(usedSize) / static_cast<double>(lastUsedSize);
    }
    double ratio = origRatio;
    // adjust ratio avoid increasing tickets when begin to reduce memory in a slow rate
    if (ratio < 1.0 && (ratio > gFlowControlFudgeFactor.load() || gFlowControlFudgeFactor.load() > 1.0)) {
        ratio = 1.0;
    }
    // check if memory usage is not changed, keep the last tickets
    if (ratio == 1.0) {
        if (ixLockTickets > 0 && ixLockTickets < FlowControl::kMaxTickets) {
            writeRet = ixLockTickets;
        } else if (ixLockUsed > 0) {
            writeRet = ixLockUsed;
        } else {
            writeRet = FlowControl::kMaxTickets;
        }
        if (isLockTickets > 0 && isLockTickets < FlowControl::kMaxTickets) {
            readRet = isLockTickets;
        } else if (isLockUsed > 0) {
            readRet = isLockUsed;
        } else {
            readRet = FlowControl::kMaxTickets;
        }
    } else {
        // calculate write tickets
        if ((ixLockTickets > 0 && ixLockTickets < FlowControl::kMaxTickets) &&
            (ixLockUsed > 0)) {
            if (ratio > 1.0) {
                // If the ratio is greater than 1.0, we want to reduce the number of tickets
                writeRet = std::min(static_cast<int>(static_cast<double>(ixLockUsed) / ratio),
                                    static_cast<int>(static_cast<double>(ixLockTickets) / ratio));
            } else {
                // If the ratio is less than 1.0, we want to increase the number of tickets
                writeRet = std::max(writeRet, static_cast<int>(static_cast<double>(ixLockTickets) / ratio));
            }
        } else if (ixLockTickets > 0 && ixLockTickets < FlowControl::kMaxTickets) {
            writeRet = static_cast<int>(static_cast<double>(ixLockTickets) / ratio);
        } else if (ixLockUsed > 0) {
            writeRet = static_cast<int>(static_cast<double>(ixLockUsed) / ratio);
        } else {
            writeRet = static_cast<int>(static_cast<double>(FlowControl::kMaxTickets) / ratio);
        }
        // calculate read tickets
        if ((isLockTickets > 0 && isLockTickets < FlowControl::kMaxTickets) &&
            (isLockUsed > 0)) {
            if (ratio > 1.0) {
                // If the ratio is greater than 1.0, we want to reduce the number of tickets
                readRet = std::min(static_cast<int>(static_cast<double>(isLockUsed) / ratio),
                                   static_cast<int>(static_cast<double>(isLockTickets) / ratio));
            } else {
                // If the ratio is less than 1.0, we want to increase the number of tickets
                readRet = std::max(static_cast<int>(static_cast<double>(isLockUsed) / ratio),
                                   static_cast<int>(static_cast<double>(isLockTickets) / ratio));
            }
        } else if (isLockTickets > 0 && isLockTickets < FlowControl::kMaxTickets) {
            readRet = static_cast<int>(static_cast<double>(isLockTickets) / ratio);
        } else if (isLockUsed > 0) {
            readRet = static_cast<int>(static_cast<double>(isLockUsed) / ratio);
        } else {
            readRet = static_cast<int>(static_cast<double>(FlowControl::kMaxTickets) / ratio);
        }
    }
    writeRet = std::max(writeRet, gFlowControlMinTicketsPerSecond.load());
    readRet = std::max(readRet, gFlowControlMinTicketsPerSecond.load());
    LOGV2_DEBUG(7000044,
                DEBUG_LOG_LEVEL,
                "OOMFlowControl debug.",
                "writeRet"_attr = writeRet,
                "readRet"_attr = readRet,
                "usedSize"_attr = usedSize,
                "softLimit"_attr = softLimit,
                "adjusted ratio"_attr = ratio,
                "original ratio"_attr = origRatio,
                "ixLockUsed"_attr = ixLockUsed,
                "isLockUsed"_attr = isLockUsed,
                "lastIXLockTickets"_attr = ixLockTickets,
                "lastISLockTickets"_attr = isLockTickets);
    // save tickets
    if (curType == OOMFlowControlOperationType::kWriteAndRead ||
        curType == OOMFlowControlOperationType::kWriteOnly) {
        _lastTargetWriteTicketsPermitted.store(writeRet);
    } else {
        _lastTargetWriteTicketsPermitted.store(FlowControl::kMaxTickets);
    }
    if (curType == OOMFlowControlOperationType::kWriteAndRead ||
        curType == OOMFlowControlOperationType::kReadOnly) {
        _lastTargetReadTicketsPermitted.store(readRet);
    } else {
        _lastTargetReadTicketsPermitted.store(FlowControl::kMaxTickets);
    }
}
#else
void OOMFlowControl::updateNumTickets() {
    _dismissRisk(kNoTcmalloc);
}
#endif

BSONObj OOMFlowControl::generateSection(OperationContext* opCtx,
                                        const BSONElement& configElement) const {
    BSONObjBuilder bob;

    bob.append("enabled",
               (gSoftMemoryLimitMB.load() > 0 &&
                gOOMFlowControlOperationType.load() != OOMFlowControlOperationType::kNone));
    bob.append("targetWriteRateLimit", _lastTargetWriteTicketsPermitted.load());
    bob.append("targetReadRateLimit", _lastTargetReadTicketsPermitted.load());
    bob.append("lastIXLockAcquired", _lastPeriodIXLocksAcquired.load());
    bob.append("lastISLockAcquired", _lastPeriodISLocksAcquired.load());

    return bob.obj();
}

std::tuple<std::int64_t, std::int64_t> OOMFlowControl::_getLocksUsedLastPeriod() {
    SingleThreadedLockStats stats;
    reportGlobalLockingStats(&stats);
    std::int64_t ixCount = stats.get(resourceIdGlobal, LockMode::MODE_IX).numAcquisitions;
    std::int64_t isCount = stats.get(resourceIdGlobal, LockMode::MODE_IS).numAcquisitions;
    std::int64_t ixRet = ixCount - _lastIXLockAcquisitions;
    std::int64_t isRet = isCount - _lastISLockAcquisitions;
    _lastIXLockAcquisitions = ixCount;
    _lastISLockAcquisitions = isCount;
    _lastPeriodIXLocksAcquired.store(ixRet);
    _lastPeriodISLocksAcquired.store(isRet);
    return std::make_tuple(ixRet, isRet);
}

#if defined(MONGO_HAVE_GPERFTOOLS_TCMALLOC)
void OOMFlowControl::_dismissRisk(OOMFlowControl::DismissReason reason,
                                  uint64_t usedSize,
                                  uint64_t softLimit) {
    if (gIsUnderOOMRisk.load()) {
        gIsUnderOOMRisk.store(false);
        gIsUnderOOMRiskTimeMicros.fetchAndAddRelaxed(1000000);
        resetTCMallocParameters();
        // print log
        switch (reason) {
        case kUnlimited:
            LOGV2_INFO(7000045, "Dismiss OOM risk by setting softMemoryLimit to unlimited.");
            break;
        case kFailedToGetHeapSize:
            LOGV2_INFO(7000046, "Dismiss OOM risk by failed to get heap size.");
            break;
        case kMemoryUsageBelowSoftLimit:
            LOGV2_INFO(7000047,
                       "Dismiss OOM risk by memory usage below soft limit.",
                       "usedSizeMB"_attr = usedSize,
                       "softLimitMB"_attr = softLimit);
            break;
        case kNoTcmalloc:
            break;
        }
    }
    _lastTargetWriteTicketsPermitted.store(FlowControl::kMaxTickets);
    _lastTargetReadTicketsPermitted.store(FlowControl::kMaxTickets);
}
#else
void OOMFlowControl::_dismissRisk(OOMFlowControl::DismissReason reason,
                                  uint64_t usedSize,
                                  uint64_t softLimit) {
    _lastTargetWriteTicketsPermitted.store(FlowControl::kMaxTickets);
    _lastTargetReadTicketsPermitted.store(FlowControl::kMaxTickets);
}
#endif

}  // namespace mongo
