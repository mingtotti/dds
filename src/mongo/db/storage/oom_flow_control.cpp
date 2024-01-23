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
#include <gperftools/malloc_extension.h>
#include <fmt/format.h>
#include <limits>

#include "mongo/db/concurrency/flow_control_ticketholder.h"
#include "mongo/db/concurrency/lock_manager_defs.h"
#include "mongo/db/server_options.h"
#include "mongo/db/storage/flow_control.h"
#include "mongo/db/storage/flow_control_parameters_gen.h"
#include "mongo/db/storage/oom_flow_control_parameters_gen.h"
#include "mongo/db/storage/oom_flow_control_parameters.h"
#include "mongo/util/tcmalloc_set_parameter.h"
#include "mongo/logv2/log.h"

#define DEBUG_LOG_LEVEL 4

namespace mongo {

namespace {
const auto getOOMFlowControl = ServiceContext::declareDecoration<std::unique_ptr<OOMFlowControl>>();
}

OOMFlowControl::OOMFlowControl()
    : ServerStatusSection("oomFlowControl") {
    _lastTargetWriteTicketsPermitted.store(FlowControl::kMaxTickets);
    syncTCMallocParameters();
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
    std::int64_t ixRet = curIXLockAcquisitions - _lastIXLockAcquisitions;
    std::int64_t isRet = curISLockAcquisitions - _lastISLockAcquisitions;
    _lastIXLockAcquisitions = curIXLockAcquisitions;
    _lastISLockAcquisitions = curISLockAcquisitions;
    _lastPeriodIXLocksAcquired.store(ixRet);
    _lastPeriodISLocksAcquired.store(isRet);
}

void OOMFlowControl::updateNumTickets() {
    uint64_t softLimit = gSoftMemoryLimitMB.load();
    size_t usedSizeFromTCMalloc = 0;
    uint64_t lastUsedSize = 0, usedSize = 0;
    OOMFlowControlOperationType curType = gOOMFlowControlOperationType.load();
    int writeRet = FlowControl::kMaxTickets;
    int readRet = FlowControl::kMaxTickets;
    auto ixLockUsed = _lastPeriodIXLocksAcquired.loadRelaxed();
    auto isLockUsed = _lastPeriodISLocksAcquired.loadRelaxed();
    if (softLimit == 0 ||
        curType == OOMFlowControlOperationType::kNone) {
        _lastTargetWriteTicketsPermitted.store(FlowControl::kMaxTickets);
        _lastTargetReadTicketsPermitted.store(FlowControl::kMaxTickets);
        return;
    }
    if (!MallocExtension::instance()->GetNumericProperty("generic.heap_size", &usedSizeFromTCMalloc)) {
        _lastTargetWriteTicketsPermitted.store(FlowControl::kMaxTickets);
        _lastTargetReadTicketsPermitted.store(FlowControl::kMaxTickets);
        return;
    }
    usedSize = usedSizeFromTCMalloc >> 20;
    if (usedSize <= softLimit) {
        if (_isUnderOOMRisk.load()) {
            _isUnderOOMRisk.store(false);
            _isUnderOOMRiskTimeMicros.fetchAndAddRelaxed(1000000);
            resetTCMallocParameters();
        }
        _lastTargetWriteTicketsPermitted.store(FlowControl::kMaxTickets);
        _lastTargetReadTicketsPermitted.store(FlowControl::kMaxTickets);
        return;
    }
    if (!_isUnderOOMRisk.load()) {
        lastUsedSize = softLimit;
        _isUnderOOMRisk.store(true);
        _isUnderOOMRiskCount.fetchAndAddRelaxed(1);
        setTCMallocParametersUnderOOMRisk();
    } else {
        lastUsedSize = _lastMemUsed;
        _isUnderOOMRiskTimeMicros.fetchAndAddRelaxed(1000000);
    }
    _lastMemUsed = usedSize;
    double ratio = static_cast<double>(usedSize) /static_cast<double>(lastUsedSize) ;
    if (ixLockUsed > 0) {
        writeRet = static_cast<int>(static_cast<double>(ixLockUsed) / ratio);
    } else {
        writeRet = static_cast<int>(static_cast<double>(FlowControl::kMaxTickets) / ratio);
    }
    if (isLockUsed > 0) {
        readRet = static_cast<int>(static_cast<double>(isLockUsed) / ratio);
    } else {
        readRet = static_cast<int>(static_cast<double>(FlowControl::kMaxTickets) / ratio);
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
                "ratio"_attr = ratio,
                "ixLockUsed"_attr = ixLockUsed,
                "isLockUsed"_attr = isLockUsed);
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
    bob.append("isUnderOOMRisk", _isUnderOOMRisk.load());
    bob.append("isUnderOOMRiskCount", _isUnderOOMRiskCount.load());
    bob.append("isUnderOOMTimeMicros", _isUnderOOMRiskTimeMicros.load());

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

}  // namespace mongo
