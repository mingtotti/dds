/* -*- Mode: C++; tab-width: 8; indent-tabs-mode: nil; c-basic-offset: 2 -*-
 * vim: set ts=8 sts=2 et sw=2 tw=80:
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at http://mozilla.org/MPL/2.0/. */

#ifndef util_CharsetInterface_h
#define util_CharsetInterface_h

#include "mozilla/Maybe.h"
#include "mozilla/Tuple.h"
#include "mozilla/Utf8.h"
#include "unicode/ucnv.h"
#include "util/Unicode.h"
#include <functional>
#include <memory>

namespace js {

typedef std::function<mozilla::Tuple<UConverter*, UErrorCode>()>
  GetUConverterFunc;
typedef std::function<size_t(const char16_t*, size_t)>
  GetDeflatedStringLengthFunc;
typedef std::function<uint32_t(const uint8_t*, size_t)>
  GetOneUcs4CharFunc;
typedef std::function<size_t()> GetMinSizeToDetectCPSizeFunc ;
typedef std::function<size_t(const uint8_t*)>
  GetCPSizeFunc;
typedef std::function<bool(const uint8_t*, size_t, int&)>
  CheckCPValidFunc;
typedef std::function<uint8_t*(const uint8_t*)>
  ConvertToUTF8Func;
typedef std::function<uint8_t*(const uint8_t*)>
  ConvertFromUTF8Func;
typedef std::function<bool(uint8_t)> IsTailingByteFunc;

struct CharsetInterface {
  GetUConverterFunc GetUConverter = nullptr;
  GetDeflatedStringLengthFunc GetDeflatedStringLength = nullptr;

  /*
   * Convert a UTF-8 character sequence into a UCS-4 character and return that
   * character. It is assumed that the caller already checked that the sequence
   * is valid.
   */
  GetOneUcs4CharFunc GetOneUcs4Char = nullptr;

  GetCPSizeFunc GetCPSize = nullptr;
  CheckCPValidFunc CheckCPValid = nullptr;

  ConvertToUTF8Func ConvertToUTF8 = nullptr;
  ConvertFromUTF8Func ConvertFromUTF8 = nullptr;

  IsTailingByteFunc IsTailingByte = nullptr;

  bool canReverseSearch = false;

  CharsetInterface();
};

CharsetInterface& GetGlobCharsetInterface();
void initCharsetInterfaceUTF8();
void initCharsetInterfaceGB18030();

template <typename CharT>
size_t GetDeflatedStringLength(const CharT* chars, size_t nchars) {
  std::unique_ptr<char16_t[]> utf16Buffer;
  const char16_t* utf16BufferPtr = nullptr;
    if (sizeof(CharT) == 2) {
    utf16BufferPtr = (const char16_t*)chars;
  } else {
    utf16Buffer.reset(new char16_t[nchars]);
    utf16BufferPtr = utf16Buffer.get();
    for (int i = 0; i < nchars; ++i) {
      utf16Buffer[i] = chars[i];
    }
  }
  return GetGlobCharsetInterface().GetDeflatedStringLength(utf16BufferPtr, nchars);
}

template <typename Iter, typename EndIter, class OnBadLeadUnit,
          class OnNotEnoughUnits, class OnBadTrailingUnit, class OnBadCodePoint,
          class OnNotShortestForm>
MOZ_ALWAYS_INLINE mozilla::Maybe<char32_t> DecodeOneCodePointInline(
    const mozilla::Utf8Unit aLeadUnit, Iter* aIter, const EndIter& aEnd,
    OnBadLeadUnit aOnBadLeadUnit, OnNotEnoughUnits aOnNotEnoughUnits,
    OnBadTrailingUnit aOnBadTrailingUnit, OnBadCodePoint aOnBadCodePoint,
    OnNotShortestForm aOnNotShortestForm) {
  int size = 0;
  uint8_t tmp[4] = {0};
  tmp[0] = aLeadUnit.toUint8();
  MOZ_ASSERT(!IsAscii(tmp[0]));
  tmp[1] = mozilla::Utf8Unit(*(*aIter)++).toUint8();
  size = GetGlobCharsetInterface().GetCPSize(tmp);
  if (4 == size) {
    tmp[2] = mozilla::Utf8Unit(*(*aIter)++).toUint8();
    tmp[3] = mozilla::Utf8Unit(*(*aIter)++).toUint8();
    size = 4;
  } else if (3 == size) {
    tmp[2] = mozilla::Utf8Unit(*(*aIter)++).toUint8();
  } else {
    size = 2;
  }

  char32_t ucs4Char = GetGlobCharsetInterface().GetOneUcs4Char(tmp, size);
  return mozilla::Some(ucs4Char);
}

template <typename Iter, typename EndIter, class OnBadLeadUnit,
          class OnNotEnoughUnits, class OnBadTrailingUnit, class OnBadCodePoint,
          class OnNotShortestForm>
MOZ_ALWAYS_INLINE mozilla::Maybe<char32_t> DecodeOneCodePoint(
    const mozilla::Utf8Unit aLeadUnit, Iter* aIter, const EndIter& aEnd,
    OnBadLeadUnit aOnBadLeadUnit, OnNotEnoughUnits aOnNotEnoughUnits,
    OnBadTrailingUnit aOnBadTrailingUnit, OnBadCodePoint aOnBadCodePoint,
    OnNotShortestForm aOnNotShortestForm) {
  return DecodeOneCodePointInline(aLeadUnit, aIter, aEnd, aOnBadLeadUnit,
                                  aOnNotEnoughUnits, aOnBadTrailingUnit,
                                  aOnBadCodePoint, aOnNotShortestForm);
}

template <typename Iter, typename EndIter>
MOZ_ALWAYS_INLINE mozilla::Maybe<char32_t> DecodeOneCodePoint(
    const mozilla::Utf8Unit aLeadUnit, Iter* aIter, const EndIter& aEnd) {
  // aOnBadLeadUnit is called when |aLeadUnit| itself is an invalid lead unit in
  // a multi-unit code point.  It is passed no arguments: the caller already has
  // |aLeadUnit| on hand, so no need to provide it again.
  auto onBadLeadUnit = []() {};

  // aOnNotEnoughUnits is called when |aLeadUnit| properly indicates a code
  // point length, but there aren't enough units from |*aIter| to |aEnd| to
  // satisfy that length.  It is passed the number of code units actually
  // available (according to |aEnd - *aIter|) and the number of code units that
  // |aLeadUnit| indicates are needed.  Both numbers include the contribution
  // of |aLeadUnit| itself: so |aUnitsAvailable <= 3|, |aUnitsNeeded <= 4|, and
  // |aUnitsAvailable < aUnitsNeeded|.  As above, it also is not passed the lead
  // code unit.
  auto onNotEnoughUnits = [](uint8_t aUnitsAvailable, uint8_t aUnitsNeeded) {};

  // aOnBadTrailingUnit is called when one of the trailing code units implied by
  // |aLeadUnit| doesn't match the 0b10xx'xxxx bit pattern that all UTF-8
  // trailing code units must satisfy.  It is passed the total count of units
  // observed (including |aLeadUnit|).  The bad trailing code unit will
  // conceptually be at |(*aIter)[aUnitsObserved - 1]| if this functor is
  // called, and so |aUnitsObserved <= 4|.
  auto onBadTrailingUnit = [](uint8_t aUnitsObserved) {};

  // aOnBadCodePoint is called when a structurally-correct code point encoding
  // is found, but the *value* that is encoded is not a valid code point: either
  // because it exceeded the U+10FFFF Unicode maximum code point, or because it
  // was a UTF-16 surrogate.  It is passed the non-code point value and the
  // number of code units used to encode it.
  auto onBadCodePoint = [](char32_t aBadCodePoint, uint8_t aUnitsObserved) {};

  // aOnNotShortestForm is called when structurally-correct encoding is found,
  // but the encoded value should have been encoded in fewer code units (e.g.
  // mis-encoding U+0000 as 0b1100'0000 0b1000'0000 in two code units instead of
  // as 0b0000'0000).  It is passed the mis-encoded code point (which will be
  // valid and not a surrogate) and the count of code units that mis-encoded it.
  auto onNotShortestForm = [](char32_t aBadCodePoint, uint8_t aUnitsObserved) {
  };

  return DecodeOneCodePointInline(aLeadUnit, aIter, aEnd, onBadLeadUnit,
                                  onNotEnoughUnits, onBadTrailingUnit,
                                  onBadCodePoint, onNotShortestForm);
}

} /* namespace js */

#endif /* util_CharsetInterface_h */
