/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: nil; c-basic-offset: 2 -*-
 * vim: set ts=8 sts=2 et sw=2 tw=80:
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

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
