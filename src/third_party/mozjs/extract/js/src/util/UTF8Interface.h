/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: nil; c-basic-offset: 2 -*-
 * vim: set ts=8 sts=2 et sw=2 tw=80:
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef util_UTF8_h
#define util_UTF8_h

#include "mozilla/Tuple.h"
#include "mozilla/Utf8.h"
#include "unicode/ucnv.h"
#include "util/Unicode.h"
#include <memory>

namespace js {
namespace utf8 {

enum {
  INVALID_UTF8 = UINT32_MAX
} invalidState;

mozilla::Tuple<UConverter*, UErrorCode> GetUConverter();

size_t GetDeflatedStringLength(const char16_t* chars, size_t nchars) {
  size_t nbytes = nchars;
  for (const char16_t* end = chars + nchars; chars < end; chars++) {
    char16_t c = *chars;
    if (c < 0x80) {
      continue;
    }
    uint32_t v;
    if (js::unicode::IsSurrogate(c)) {
      /* nbytes sets 1 length since this is surrogate pair. */
      if (js::unicode::IsTrailSurrogate(c) || (chars + 1) == end) {
        nbytes += 2; /* Bad Surrogate */
        continue;
      }
      char16_t c2 = chars[1];
      if (!js::unicode::IsTrailSurrogate(c2)) {
        nbytes += 2; /* Bad Surrogate */
        continue;
      }
      v = js::unicode::UTF16Decode(c, c2);
      nbytes--;
      chars++;
    } else {
      v = c;
    }
    v >>= 11;
    nbytes++;
    while (v) {
      v >>= 5;
      nbytes++;
    }
  }
  return nbytes;
}

uint32_t GetOneUcs4Char(const uint8_t* chars, size_t nchars) {
  MOZ_ASSERT(1 <= nchars && nchars <= 4);

  if (nchars == 1) {
    MOZ_ASSERT(!(*chars & 0x80));
    return *chars;
  }

  /* from Unicode 3.1, non-shortest form is illegal */
  static const uint32_t minucs4Table[] = {0x80, 0x800, js::unicode::NonBMPMin};

  MOZ_ASSERT((*chars & (0x100 - (1 << (7 - nchars)))) ==
             (0x100 - (1 << (8 - nchars))));
  uint32_t ucs4Char = *chars++ & ((1 << (7 - nchars)) - 1);
  uint32_t minucs4Char = minucs4Table[nchars - 2];
  while (--nchars) {
    MOZ_ASSERT((*chars & 0xC0) == 0x80);
    ucs4Char = (ucs4Char << 6) | (*chars++ & 0x3F);
  }

  if (MOZ_UNLIKELY(ucs4Char < minucs4Char)) {
    return INVALID_UTF8;
  }

  if (MOZ_UNLIKELY(js::unicode::IsSurrogate(ucs4Char))) {
    return INVALID_UTF8;
  }

  return ucs4Char;
}

size_t GetCPSize(const uint8_t* chars) {
  // Non-ASCII code unit.  Determine its length in bytes (n).
  size_t n = 1;
  while (chars[0] & (0x80 >> n)) {
    n++;
  }
  return n;
}

bool CheckCPValid(const uint8_t* chars, size_t nchars, int& cp) {
  // Check the leading byte.
  if (nchars < 2 || nchars > 4) {
    cp = 1;
    return false;
  }

  // Check the second byte.  From Unicode Standard v6.2, Table 3-7
  // Well-Formed UTF-8 Byte Sequences.
  uint8_t v0 = (uint8_t)chars[0];
  uint8_t v1 = (uint8_t)chars[1];
  if ((v0 == 0xE0 && (v1 & 0xE0) != 0xA0) ||  // E0 A0~BF
      (v0 == 0xED && (v1 & 0xE0) != 0x80) ||  // ED 80~9F
      (v0 == 0xF0 && (v1 & 0xF0) == 0x80) ||  // F0 90~BF
      (v0 == 0xF4 && (v1 & 0xF0) != 0x80))    // F4 80~8F
  {
    cp = 1;
    return false;
  }

  // Check the continuation bytes.
  for (uint32_t m = 1; m < nchars; m++) {
    if ((chars[m] & 0xC0) != 0x80) {
      cp = m;
      return false;
    }
  }

  return true;
}

uint8_t* ConvertToUTF8(const uint8_t* line) {
  return const_cast<uint8_t*>(line);
}

uint8_t* ConvertFromUTF8(const uint8_t* line) {
  return const_cast<uint8_t*>(line);
}

} /* namespace utf8 */
} /* namespace js */

#endif /* util_UTF8_h */
