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

#include "mongo/util/str.h"
#define MONGO_LOGV2_DEFAULT_COMPONENT ::mongo::logv2::LogComponent::kDefault

#include "mongo/db/charset/charset_convertor_factory.h"
#include "mongo/db/charset/charset_icu_convertor.h"
#include "mongo/logv2/log.h"

namespace mongo {

static std::unique_ptr<CharsetConvertorInterface> convertors[kNumCharsetEnum][kNumCharsetEnum] = {
    {nullptr, nullptr}, {nullptr, nullptr}};
static bool isConvertorInitialized = false;

void CharsetConvertorFactory::init() {
    invariant(!isConvertorInitialized);
    for (uint32_t in = 0; in < kNumCharsetEnum; ++in) {
        for (uint32_t out = 0; out < kNumCharsetEnum; ++out) {
            if (in != out) {
                CharsetEnum inCharset = static_cast<CharsetEnum>(in);
                CharsetEnum outCharset = static_cast<CharsetEnum>(out);
                convertors[in][out] =
                        std::unique_ptr<CharsetConvertorInterface>(_create(inCharset, outCharset));
                if (!convertors[in][out]) {
                    LOGV2_WARNING(ErrorCodes::CharsetNotAvailable,
                                  "Failed to build convertor",
                                  "inCharset"_attr = Charset_serializer(inCharset),
                                  "outCharset"_attr = Charset_serializer(outCharset));
                }
            } else {
                convertors[in][out] = nullptr;
            }
        }
    }
    isConvertorInitialized = true;
}

bool CharsetConvertorFactory::isValid(CharsetEnum inCharset, CharsetEnum outCharset) {
    uint32_t in = static_cast<uint32_t>(inCharset);
    uint32_t out = static_cast<uint32_t>(outCharset);
    invariant(in < kNumCharsetEnum);
    invariant(out < kNumCharsetEnum);
    return convertors[in][out].get() != nullptr;
}

CharsetConvertorInterface* CharsetConvertorFactory::get(CharsetEnum inCharset,
                                                        CharsetEnum outCharset) {
    return _clone(inCharset, outCharset);
}

CharsetConvertorInterface* CharsetConvertorFactory::_clone(
    CharsetEnum inCharset, CharsetEnum outCharset) {
    uint32_t in = static_cast<uint32_t>(inCharset);
    uint32_t out = static_cast<uint32_t>(outCharset);
    invariant(in < kNumCharsetEnum);
    invariant(out < kNumCharsetEnum);
    return CharsetICUConvertor::clone(convertors[in][out].get());
}

CharsetConvertorInterface* CharsetConvertorFactory::_create(
    CharsetEnum inCharset, CharsetEnum outCharset) {
    return CharsetICUConvertor::make(inCharset, outCharset);
}

}  // namespace mongo
