/**
 *    Copyright (C) 2023-present SequoaDB, Inc.
 *
 *    This program is free software: you can redistribute it and/or modify
 *    it under the terms of the Server Side Public License, version 1,
 *    as published by SequoaDB, Inc.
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

#include "mongo/db/index/vector_index/util/hardware.h"
#include "mongo/db/index/vector_index/space/space.h"

namespace mongo {
namespace vector_index {

template<typename MTYPE>
class QuantizerInterface {
public:
    QuantizerInterface(SpaceInterface<MTYPE>* space)
    : _space(space) {
    };

    virtual ~QuantizerInterface() = default;

    virtual size_t getDim() const {
        return _space->getDim();
    }

    virtual size_t getQuantizedDim() const = 0;
    virtual size_t getQuantizedSize() const = 0;
    virtual void encode(const void *from, void *to) const = 0;
    virtual bool isTheSame(const void *encoded, const void *decoded) = 0;

    virtual float calcDist(const void* pVect1, const void* pVect2) = 0;

protected:
    SpaceInterface<MTYPE> *_space;
};

} // namespace vector_index
} // namespace mongo