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

#include "mongo/db/commands/server_status.h"
#include "mongo/util/cgroup_util.h"
#include <shared_mutex>

namespace mongo {
namespace {
class HardLimitServerStatusSection : public ServerStatusSection {
private:
    static constexpr StringData kUnlimited = "unlimited"_sd;

public:
    HardLimitServerStatusSection() : ServerStatusSection("hardLimit") {
        cgroup_util::initCGroup();
    }

    bool includeByDefault() const override {
        return true;
    }

    BSONObj generateSection(OperationContext* opCtx,
                            const BSONElement& configElement) const override {
        BSONObjBuilder builder;
        _appendCpu(builder);
        _appendMemory(builder);
        _appendIO(builder);
        return builder.obj();
    }

private:
    void _appendCpu(BSONObjBuilder& builder) const {
        auto res = cgroup_util::getCPUQuotaInCore();
        if (res) {
            builder.append("cpu", *res);
        } else {
            builder.append("cpu", kUnlimited);
        }
    }

    void _appendMemory(BSONObjBuilder& builder) const {
        auto res = cgroup_util::getMemoryLimitInBytes();
        if (res) {
            builder.append("memory", *res);
        } else {
            builder.append("memory", kUnlimited);
        }
    }

    void _appendIO(BSONObjBuilder& builder) const {
        auto res = cgroup_util::getIOLimitsInBytes();
        if (res) {
            BSONObjBuilder subBuilder(builder.subobjStart("io"));
            std::int64_t readMax = std::get<0>(*res);
            if (readMax <= 0) {
                subBuilder.append("readMax", kUnlimited);
            } else {
                subBuilder.append("readMax", readMax);
            }
            std::int64_t writeMax = std::get<1>(*res);
            if (writeMax <= 0) {
                subBuilder.append("writeMax", kUnlimited);
            } else {
                subBuilder.append("writeMax", writeMax);
            }
            subBuilder.doneFast();
        } else {
            BSONObjBuilder subBuilder(builder.subobjStart("io"));
            subBuilder.append("readMax", kUnlimited);
            subBuilder.append("writeMax", kUnlimited);
            subBuilder.doneFast();
        }
    }
} hardLimitServerStatusSection;
}  // namespace
}  // namespace mongo