/**
 *    Copyright (C) 2019-present MongoDB, Inc.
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

#define MONGO_LOGV2_DEFAULT_COMPONENT ::mongo::logv2::LogComponent::kDefault

#include "mongo/platform/basic.h"

#include "mongo/db/concurrency/flow_control_ticketholder.h"

#include "mongo/db/operation_context.h"
#include "mongo/logv2/log.h"
#include "mongo/util/time_support.h"

namespace mongo {
namespace {
const auto getFlowControlTicketholder =
    ServiceContext::declareDecoration<std::unique_ptr<FlowControlTicketholder>>();
}  // namespace

void FlowControlTicketholder::CurOp::writeToBuilder(BSONObjBuilder& infoBuilder) {
    infoBuilder.append("waitingForFlowControl", waiting);
    BSONObjBuilder flowControl(infoBuilder.subobjStart("flowControlStats"));
    if (ticketsAcquired > 0) {
        flowControl.append("acquireCount", ticketsAcquired);
    }

    if (acquireWaitCount) {
        flowControl.append("acquireWaitCount", acquireWaitCount);
    }

    if (timeAcquiringMicros) {
        flowControl.append("timeAcquiringMicros", timeAcquiringMicros);
    }
    flowControl.done();
}

FlowControlTicketholder* FlowControlTicketholder::get(ServiceContext* service) {
    return getFlowControlTicketholder(service).get();
}

FlowControlTicketholder* FlowControlTicketholder::get(ServiceContext& service) {
    return getFlowControlTicketholder(service).get();
}

FlowControlTicketholder* FlowControlTicketholder::get(OperationContext* opCtx) {
    return get(opCtx->getClient()->getServiceContext());
}

void FlowControlTicketholder::set(ServiceContext* service,
                                  std::unique_ptr<FlowControlTicketholder> flowControl) {
    auto& globalFlow = getFlowControlTicketholder(service);
    globalFlow = std::move(flowControl);
}

void FlowControlTicketholder::refreshTo(TicketType type, int numTickets) {
    invariant(numTickets >= 0);
    invariant(type < kTicketTypeMax);
    auto& ticketholder = _ticketholders[type];
    stdx::lock_guard<Latch> lk(ticketholder._mutex);
    LOGV2_DEBUG(20518,
                4,
                "Refreshing {type} tickets. Before: {tickets} Now: {numTickets}",
                "type"_attr = (type == kReadTicket ? "Read" : "Write"),
                "tickets"_attr = ticketholder._tickets,
                "numTickets"_attr = numTickets);
    ticketholder._tickets = numTickets;
    ticketholder._cv.notify_all();
}

void FlowControlTicketholder::getTicket(TicketType type,
                                        OperationContext* opCtx,
                                        FlowControlTicketholder::CurOp* stats) {
    invariant(type < kTicketTypeMax);
    auto& ticketholder = _ticketholders[type];
    stdx::unique_lock<Latch> lk(ticketholder._mutex);
    if (ticketholder._inShutdown) {
        return;
    }

    LOGV2_DEBUG(20519, 4, "Taking ticket.",
                "Type"_attr = (type == kReadTicket ? "Read" : "Write"),
                "Available"_attr = ticketholder._tickets);
    if (ticketholder._tickets == 0) {
        ++stats->acquireWaitCount;
    }

    auto currentWaitTime = curTimeMicros64();
    auto updateTotalTime = [&]() {
        auto oldWaitTime = std::exchange(currentWaitTime, curTimeMicros64());
        auto waitTimeDelta = currentWaitTime - oldWaitTime;
        _totalTimeAcquiringMicros.fetchAndAddRelaxed(waitTimeDelta);
        stats->timeAcquiringMicros += waitTimeDelta;
    };

    stats->waiting = true;
    ON_BLOCK_EXIT([&] {
        // When this block exits, update the time one last time and note that getTicket() is no
        // longer waiting.
        updateTotalTime();
        stats->waiting = false;
    });

    if (0 == ticketholder._tickets) {
        // getTicket() should block until there are tickets or the Ticketholder is in shutdown
        while (!opCtx->waitForConditionOrInterruptFor(
            ticketholder._cv, lk, Milliseconds(500), [&] {
                return ticketholder._tickets > 0 || ticketholder._inShutdown; })) {
            updateTotalTime();
        }
    }

    if (ticketholder._inShutdown) {
        return;
    }

    ++stats->ticketsAcquired;
    --ticketholder._tickets;
}

// Should only be called once, during shutdown.
void FlowControlTicketholder::setInShutdown() {
    LOGV2(20520, "Stopping further Flow Control ticket acquisitions.");
    for (auto& ticketholder : _ticketholders) {
        stdx::lock_guard<Latch> lk(ticketholder._mutex);
        ticketholder._cv.notify_all();
        ticketholder._inShutdown = true;
    }
}

}  // namespace mongo
