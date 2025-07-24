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

#define MONGO_LOGV2_DEFAULT_COMPONENT ::mongo::logv2::LogComponent::kDefault

#include "mongo/db/charset/charset_icu_convertor.h"
#include "mongo/base/error_codes.h"


#include "mongo/bson/bsonobj.h"
#include "mongo/db/server_options.h"
#include "mongo/idl/basic_types_gen.h"
#include "mongo/logv2/log.h"
#include "mongo/util/assert_util.h"


#include "mongo/util/assert_util_core.h"
#include "unicode/putil.h"
#include "unicode/ucnv.h"
#include "unicode/utypes.h"

namespace mongo {

CharsetICUConvertor::CharsetICUConvertor(CharsetEnum inCharset,
                                         CharsetEnum outCharset,
                                         UConverter* inConv,
                                         UConverter* outConv)
    : _inCharset(inCharset), _outCharset(outCharset) {
    invariant(inConv);
    invariant(outConv);
    _inConverter = inConv;
    _outConverter = outConv;
    // WARNING: utf-8 converter' ucnv_getMaxCharSize returns 3
    _estimateMaxSize = 4;  // ucnv_getMaxCharSize(_outConverter);
    invariant(_estimateMaxSize > 0);
}

CharsetConvertorInterface* CharsetICUConvertor::make(CharsetEnum inCharset,
                                                     CharsetEnum outCharset) {
    UErrorCode err = U_ZERO_ERROR;
    StringData inCharsetName = Charset_serializer(inCharset);
    StringData outCharsetName = Charset_serializer(outCharset);
    UConverter *inConv = nullptr, *outConv = nullptr;

    inConv = ucnv_open(inCharsetName.rawData(), &err);
    // Report warning if inConv is not available
    if (U_FAILURE(err)) {
        LOGV2_WARNING(ErrorCodes::CharsetNotAvailable,
                      "Input charset is not available",
                      "inCharsetName"_attr = inCharsetName,
                      "errorInfo"_attr = u_errorName(err));
        return nullptr;
    }

    outConv = ucnv_open(outCharsetName.rawData(), &err);
    // Report warning if outConv is not available
    if (U_FAILURE(err)) {
        ucnv_close(inConv);
        inConv = nullptr;
        LOGV2_WARNING(ErrorCodes::CharsetNotAvailable,
                      "Output charset is not available",
                      "outCharsetName"_attr = outCharsetName,
                      "errorInfo"_attr = u_errorName(err));
        return nullptr;
    }

    return new CharsetICUConvertor(inCharset, outCharset, inConv, outConv);
}

CharsetConvertorInterface* CharsetICUConvertor::clone(const CharsetConvertorInterface* other) {
    if (!other) {
        return nullptr;
    }
    const CharsetICUConvertor* otherConvertor =
        dynamic_cast<const CharsetICUConvertor*>(other);
    invariant(otherConvertor);
    UConverter *inConv = nullptr, *outConv = nullptr;
    UErrorCode err = U_ZERO_ERROR;
    if (otherConvertor->_inConverter) {
        inConv = ucnv_safeClone(otherConvertor->_inConverter, nullptr, nullptr, &err);
        if (U_FAILURE(err)) {
            LOGV2_WARNING(ErrorCodes::CharsetNotAvailable,
                          "Failed to clone input converter",
                          "errorInfo"_attr = u_errorName(err));
            return nullptr;
        }
    }
    if (otherConvertor->_outConverter) {
        outConv = ucnv_safeClone(otherConvertor->_outConverter, nullptr, nullptr, &err);
        if (U_FAILURE(err)) {
            LOGV2_WARNING(ErrorCodes::CharsetNotAvailable,
                          "Failed to clone output converter",
                          "errorInfo"_attr = u_errorName(err));
            if (inConv) {
                ucnv_close(inConv);
                inConv = nullptr;
            }
            return nullptr;
        }
    }
    return new CharsetICUConvertor(otherConvertor->_getInCharset(),
                                   otherConvertor->_getOutCharset(),
                                   inConv,
                                   outConv);
}

CharsetICUConvertor::~CharsetICUConvertor() {
    if (_inConverter) {
        ucnv_close(_inConverter);
        _inConverter = nullptr;
    }
    if (_outConverter) {
        ucnv_close(_outConverter);
        _outConverter = nullptr;
    }
}

void CharsetICUConvertor::convertToBuffer(const char* inBuffer,
                                          int inSize,
                                          char* outBuffer,
                                          int outSize,
                                          int& convertedInSize,
                                          int& convertedOutSize) const {
    if ((_getInCharset() == _getOutCharset()) || (!_inConverter) || (!_outConverter)) {
        int copySize = std::min(inSize, outSize);
        memcpy(outBuffer, inBuffer, copySize);
        convertedInSize = copySize;
        convertedOutSize = copySize;
        return;
    } else if ((0 == inSize) || (0 == outSize)) {
        convertedInSize = 0;
        convertedOutSize = 0;
        return;
    }

    UErrorCode err = U_ZERO_ERROR;
    const char* originInBuffer = inBuffer;
    char* originOutBuffer = outBuffer;
    ucnv_convertEx(_outConverter,
                   _inConverter,
                   &outBuffer,
                   outBuffer + outSize,
                   &inBuffer,
                   inBuffer + inSize,
                   NULL,
                   NULL,
                   NULL,
                   NULL,  // Offsets not used
                   true,
                   true,  // Reset and flush
                   &err);
    uassert(ErrorCodes::CharsetConvertFailed,
            str::stream() << "Failed to convert from " << Charset_serializer(_getInCharset())
                          << " to " << Charset_serializer(_getOutCharset())
                          << ", error: " << u_errorName(err),
            !U_FAILURE(err));

    convertedInSize = inBuffer - originInBuffer;
    convertedOutSize = outBuffer - originOutBuffer;
}

void CharsetICUConvertor::convert(const std::string& inString, std::string& outString) const {
    return convert(StringData(inString), outString);
}

void CharsetICUConvertor::convert(const StringData& inString, std::string& outString) const {
    if (_getInCharset() == _getOutCharset()) {
        outString.assign(inString.rawData(), inString.size());
        return;
    } else if (!_inConverter || !_outConverter) {
        outString.assign(inString.rawData(), inString.size());
        return;
    } else if (inString.empty()) {
        outString.clear();
        return;
    }
    int convertedInSize = 0, convertedOutSize = 0;
    BufBuilder builder(inString.size() * _estimateMaxSize);
    convertToBuffer(inString.rawData(),
                    inString.size(),
                    builder.buf(),
                    builder.capacity(),
                    convertedInSize,
                    convertedOutSize);
    invariant(convertedInSize == static_cast<int>(inString.size()));
    outString.assign(builder.buf(), convertedOutSize);
}

void CharsetICUConvertor::convert(const BSONObj& inObject, BSONObj& outObject) const {
    if (_getInCharset() == _getOutCharset()) {
        outObject = inObject;
        return;
    } else if (!_inConverter || !_outConverter) {
        outObject = inObject;
        return;
    }
    BSONObjBuilder builder;
    _convert(inObject, builder);
    outObject = builder.obj();
}

void CharsetICUConvertor::_convert(const BSONObj& inObject, BSONObjBuilder& outBuilder) const {
    BSONObjIterator it(inObject);
    while (it.more()) {
        BSONElement elem = it.next();
        StringData fieldName(elem.fieldName());
        std::string newFieldName;
        convert(fieldName, newFieldName);

        switch (elem.type()) {
            case MinKey:
            case Undefined:
            case MaxKey:
            case jstNULL:
            case NumberDouble:
            case BinData:
            case jstOID:
            case Bool:
            case Date:
            case NumberInt:
            case bsonTimestamp:
            case NumberLong:
            case NumberDecimal: {
                outBuilder.appendAs(elem, newFieldName);
                break;
            }
            case Code: {
                std::string outString;
                convert(elem.valueStringData(), outString);
                outBuilder.appendCode(newFieldName, outString);
                break;
            }
            case Symbol: {
                std::string outString;
                convert(elem.valueStringData(), outString);
                outBuilder.appendSymbol(newFieldName, outString);
                break;
            }
            case String: {
                std::string outString;
                convert(elem.valueStringData(), outString);
                outBuilder.append(newFieldName, outString);
                break;
            }
            case Object: {
                BSONObjBuilder subBuilder(outBuilder.subobjStart(newFieldName));
                _convert(elem.embeddedObject(), subBuilder);
                subBuilder.doneFast();
                break;
            }
            case Array: {
                BSONArrayBuilder subBuilder(outBuilder.subarrayStart(newFieldName));
                _convert(elem.embeddedObject(), subBuilder);
                subBuilder.doneFast();
                break;
            }
            case RegEx: {
                std::string outString, outOptions;
                convert(StringData(elem.regex()), outString);
                convert(StringData(elem.regexFlags()), outOptions);
                outBuilder.appendRegex(newFieldName, outString, outOptions);
                break;
            }
            case DBRef: {
                std::string outNS;
                convert(StringData(elem.dbrefNS()), outNS);
                outBuilder.appendDBRef(newFieldName, outNS, elem.dbrefOID());
                break;
            }
            case CodeWScope: {
                std::string outCode;
                BSONObj outCodeObj;
                convert(StringData(elem.codeWScopeCode()), outCode);
                convert(elem.codeWScopeObject(), outCodeObj);
                outBuilder.appendCodeWScope(newFieldName, outCode, outCodeObj);
                break;
            }
            default: {
                MONGO_UNREACHABLE
            }
        }
    }
}

void CharsetICUConvertor::_convert(const BSONObj& inObject, BSONArrayBuilder& outBuilder) const {
    BSONObjIterator it(inObject);
    while (it.more()) {
        BSONElement elem = it.next();

                switch (elem.type()) {
            case MinKey:
            case Undefined:
            case MaxKey:
            case jstNULL:
            case NumberDouble:
            case BinData:
            case jstOID:
            case Bool:
            case Date:
            case NumberInt:
            case bsonTimestamp:
            case NumberLong:
            case NumberDecimal: {
                outBuilder.append(elem);
                break;
            }
            case Code: {
                std::string outString;
                convert(elem.valueStringData(), outString);
                outBuilder.appendCode(outString);
                break;
            }
            case Symbol: {
                std::string outString;
                convert(elem.valueStringData(), outString);
                outBuilder.appendSymbol(outString);
                break;
            }
            case String: {
                std::string outString;
                convert(elem.valueStringData(), outString);
                outBuilder.append(outString);
                break;
            }
            case Object: {
                BSONObjBuilder subBuilder(outBuilder.subobjStart());
                _convert(elem.embeddedObject(), subBuilder);
                subBuilder.doneFast();
                break;
            }
            case Array: {
                BSONArrayBuilder subBuilder(outBuilder.subarrayStart());
                _convert(elem.embeddedObject(), subBuilder);
                subBuilder.doneFast();
                break;
            }
            case RegEx: {
                std::string outString, outOptions;
                convert(StringData(elem.regex()), outString);
                convert(StringData(elem.regexFlags()), outOptions);
                outBuilder.appendRegex(outString, outOptions);
                break;
            }
            case DBRef: {
                std::string outNS;
                convert(StringData(elem.dbrefNS()), outNS);
                BSONDBRef outRef(outNS, elem.dbrefOID());
                outBuilder.append(outRef);
                break;
            }
            case CodeWScope: {
                std::string outCode;
                BSONObj outCodeObj;
                convert(StringData(elem.codeWScopeCode()), outCode);
                convert(elem.codeWScopeObject(), outCodeObj);
                outBuilder.appendCodeWScope(outCode, outCodeObj);
                break;
            }
            default: {
                MONGO_UNREACHABLE
            }
        }
    }
}

}  // namespace mongo
