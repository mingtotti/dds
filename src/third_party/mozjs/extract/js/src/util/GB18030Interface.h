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

#ifndef util_GB18030Interface_h
#define util_GB18030Interface_h

#include "mozilla/Tuple.h"
#include "unicode/ucnv.h"
#include "util/Unicode.h"
#include <memory>

namespace js {
namespace gb18030 {

mozilla::Tuple<UConverter*, UErrorCode> GetUConverter();

size_t GetDeflatedStringLength(const char16_t* chars, size_t nchars);
uint32_t GetOneUcs4Char(const uint8_t* chars, size_t nchars);

size_t GetCPSize(const uint8_t* chars) {
  int n = 0;
  if (chars[0] < 0x80) {
    n = 1;
  } else if (chars[1] >= 0x30 && chars[1] <= 0x39) {
    n = 4;
  } else {
    n = 2;
  }
  return n;
}

bool CheckCPValid(const uint8_t* chars, size_t nchars, int& cp) {
  // Check the leading byte.
  if (2 != nchars && 4 != nchars) {
    cp = 1;
    return false;
  }
  return true;
}

uint8_t* ConvertToUTF8(const uint8_t* line);
uint8_t* ConvertFromUTF8(const uint8_t* line);

} /* namespace gb18030 */
} /* namespace js */

#endif /* util_GB18030Interface_h */
