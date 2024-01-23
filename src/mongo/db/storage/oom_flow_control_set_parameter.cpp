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

#include "mongo/platform/basic.h"

#include "mongo/base/init.h"
#include "mongo/base/parse_number.h"
#include "mongo/base/status.h"
#include "mongo/base/status_with.h"
#include "mongo/db/jsobj.h"
#include "mongo/util/str.h"
#include "mongo/db/storage/oom_flow_control_parameters.h"
#include "mongo/db/storage/oom_flow_control_parameters_gen.h"

namespace mongo {

AtomicWord<std::uint64_t> gSoftMemoryLimitMB{0};
AtomicWord<OOMFlowControlOperationType> gOOMFlowControlOperationType{OOMFlowControlOperationType::kWriteOnly};

void SoftMemoryLimitMBServerParameter::append(OperationContext* txn,
                                              BSONObjBuilder& b,
                                              const std::string& name) {
    b.appendNumber(name, static_cast<long long>(gSoftMemoryLimitMB.load()));
}

Status SoftMemoryLimitMBServerParameter::set(const BSONElement& newValueElement) {
    if (!newValueElement.isNumber()) {
        return {ErrorCodes::TypeMismatch,
                str::stream() << "Expected server parameter " << name()
                              << " to have numeric type, but found "
                              << newValueElement.toString(false) << " of type "
                              << typeName(newValueElement.type())};
    }
    long long valueAsLongLong = newValueElement.safeNumberLong();
    if (valueAsLongLong < 0) {
        return Status(ErrorCodes::BadValue,
                      str::stream()
                      << "Value " << valueAsLongLong << " is out of range for sortMemoryLimitMB; "
                      << "expected a value greater than 0");
    }
    gSoftMemoryLimitMB.store(static_cast<std::uint64_t>(valueAsLongLong));
    return Status::OK();
}

Status SoftMemoryLimitMBServerParameter::setFromString(const std::string& str) {
    long long valueAsLongLong;
    Status status = NumberParser{}(str, &valueAsLongLong);
    if (!status.isOK()) {
        return status;
    }
    if (valueAsLongLong < 0) {
        return Status(ErrorCodes::BadValue,
                      str::stream()
                      << "Value " << valueAsLongLong << " is out of range for sortMemoryLimitMB; "
                      << "expected a value greater than 0");
    }
    gSoftMemoryLimitMB.store(static_cast<std::uint64_t>(valueAsLongLong));
    return Status::OK();
}

void OOMFlowControlOperationFlagsServerParameter::append(OperationContext* txn,
                                                         BSONObjBuilder& b,
                                                         const std::string& name) {
    b.appendNumber(name, static_cast<int>(gOOMFlowControlOperationType.load()));
}

Status OOMFlowControlOperationFlagsServerParameter::set(const BSONElement& newValueElement) {
    if (!newValueElement.isNumber()) {
        return {ErrorCodes::TypeMismatch,
                str::stream() << "Expected server parameter " << name()
                              << " to have numeric type, but found "
                              << newValueElement.toString(false) << " of type "
                              << typeName(newValueElement.type())};
    }
    OOMFlowControlOperationType value = OOMFlowControlOperationType_parse({name()}, newValueElement.safeNumberInt());
    gOOMFlowControlOperationType.store(value);
    return Status::OK();
}

Status OOMFlowControlOperationFlagsServerParameter::setFromString(const std::string& str) {
    int valueAsInt = 0;
    Status status = NumberParser{}(str, &valueAsInt);
    if (!status.isOK()) {
        return status;
    }
    OOMFlowControlOperationType value = OOMFlowControlOperationType_parse({name()}, valueAsInt);
    gOOMFlowControlOperationType.store(value);
    return Status::OK();
}

bool oomFlowControlOnWrite() {
    if (gSoftMemoryLimitMB.load() > 0 ) {
        OOMFlowControlOperationType curType = gOOMFlowControlOperationType.load() ;
        return curType == OOMFlowControlOperationType::kWriteAndRead ||
               curType == OOMFlowControlOperationType::kWriteOnly;
    }
    return false;
}

bool oomFlowControlOnRead() {
    if (gSoftMemoryLimitMB.load() > 0 ) {
        OOMFlowControlOperationType curType = gOOMFlowControlOperationType.load() ;
        return curType == OOMFlowControlOperationType::kWriteAndRead ||
               curType == OOMFlowControlOperationType::kReadOnly;
    }
    return false;
}

}  // namespace mongo
