/**
 *    Copyright (C) 2023-present SequoiaDB Ltd.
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

#include "mongo/db/charset/charset_convertor_interface.h"
#include "mongo/idl/basic_types_gen.h"
#include <memory>

struct UConverter;

namespace mongo {

/**
 * An ICU encoder for encoding objects with character set.
 *
 * All methods are thread-safe.
 *
 * Does not throw exceptions.
 */
class CharsetICUConvertor final : public CharsetConvertorInterface {
    CharsetICUConvertor(const CharsetICUConvertor&) = delete;
    CharsetICUConvertor& operator=(const CharsetICUConvertor&) = delete;
    CharsetICUConvertor(CharsetEnum inCharset,
                        CharsetEnum outCharset,
                        UConverter* inConv,
                        UConverter* outConv);

public:
    static CharsetConvertorInterface* make(CharsetEnum inCharset,
                                           CharsetEnum outCharset);
    static CharsetConvertorInterface* clone(const CharsetConvertorInterface* other);

    virtual ~CharsetICUConvertor();

    virtual void convertToBuffer(const char* inBuffer,
                                 int inSize,
                                 char* outBuffer,
                                 int outSize,
                                 int& convertedInSize,
                                 int& convertedOutSize) const final;

    virtual void convertToString(const StringData& inString, std::string& outString) const final {
        convert(inString, outString);
    }

    virtual int estimateConvertedSize(int inSize) const final {
        return _estimateMaxSize * inSize;
    }

    virtual void convert(const std::string& inString, std::string& outString) const final;
    virtual void convert(const StringData& inString, std::string& outString) const final;
    virtual void convert(const BSONObj& inObject, BSONObj& outObject) const final;

protected:
    void _convert(const BSONObj& inObject, BSONObjBuilder& outBuilder) const;
    void _convert(const BSONObj& inObject, BSONArrayBuilder& outBuilder) const;

    CharsetEnum _getInCharset() const {
        return _inCharset;
    }

    CharsetEnum _getOutCharset() const {
        return _outCharset;
    }

protected:
    int _estimateMaxSize;
    UConverter* _inConverter;
    UConverter* _outConverter;

private:
    const CharsetEnum _inCharset;
    const CharsetEnum _outCharset;
};

}  // namespace mongo
