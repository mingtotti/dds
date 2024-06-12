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

#pragma once

#include <cstdint>
#include <deque>

#include "mongo/db/commands/server_status.h"
#include "mongo/db/operation_context.h"
#include "mongo/db/service_context.h"
#include "mongo/platform/atomic_word.h"
#include "mongo/platform/mutex.h"

namespace mongo {

class OOMFlowControl : public ServerStatusSection {
public:
    OOMFlowControl();
    virtual ~OOMFlowControl() override;

    static OOMFlowControl* get(ServiceContext* service);
    static OOMFlowControl* get(ServiceContext& service);
    static OOMFlowControl* get(OperationContext* ctx);

    static void set(ServiceContext* service, std::unique_ptr<OOMFlowControl> oomFlowControl);

    void updateLockAcquisitions(std::int64_t curIXLockAcquisitions,
                                std::int64_t curISLockAcquisitions);

    void updateNumTickets();

    int getNumWriteTickets() {
        return _lastTargetWriteTicketsPermitted.loadRelaxed();
    }

    int getNumReadTickets() {
        return _lastTargetReadTicketsPermitted.loadRelaxed();
    }

    /**
     * <ServerStatusSection>
     */
    virtual bool includeByDefault() const override {
        return true;
    }

    /**
     * <ServerStatusSection>
     */
    virtual BSONObj generateSection(OperationContext* opCtx,
                                    const BSONElement& configElement) const override;

private:
    std::tuple<std::int64_t, std::int64_t> _getLocksUsedLastPeriod();

    enum DismissReason {
        kUnlimited,
        kFailedToGetHeapSize,
        kMemoryUsageBelowSoftLimit,
        kNoTcmalloc
    };

    void _dismissRisk(DismissReason reason,
                      uint64_t usedSize = 0,
                      uint64_t softLimit = 0);

private:
    AtomicWord<int> _lastTargetWriteTicketsPermitted{0};
    AtomicWord<int> _lastTargetReadTicketsPermitted{0};
    AtomicWord<std::int64_t> _lastPeriodIXLocksAcquired{0};
    AtomicWord<std::int64_t> _lastPeriodISLocksAcquired{0};

    std::int64_t _lastIXLockAcquisitions = 0;
    std::int64_t _lastISLockAcquisitions = 0;
    std::uint64_t _lastMemUsed = 0;

    mutable Mutex _sampledMutex = MONGO_MAKE_LATCH("OOMFlowControl::_sampledMutex");
    // Sample of (IX lock acquisitions, IS lock acquisitions)
    typedef std::tuple<std::int64_t, std::int64_t> Sample;
    std::deque<Sample> _samples;
};

}  // namespace mongo
