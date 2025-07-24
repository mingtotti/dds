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

#include "util/GB18030Interface.h"
#include <stdexcept>

using mozilla::MakeTuple;
using mozilla::Tie;
using mozilla::Tuple;

namespace js {
namespace gb18030 {

Tuple<UConverter*, UErrorCode> GetUConverter() {
  static thread_local UErrorCode uConverterErr = U_ZERO_ERROR;
  static thread_local std::shared_ptr<UConverter> gb18030Cnv(
      ucnv_open("GB18030", &uConverterErr), ucnv_close);
  if (U_FAILURE(uConverterErr)) {
    throw std::runtime_error(
      U_FILE_ACCESS_ERROR == uConverterErr ?
      std::string("Failed to get GB18030 convertor, please check if ICU_DATA environment variable is set") :
      std::string("Failed to get GB18030 convertor, error: " ) + u_errorName(uConverterErr)
    );
  }
  return mozilla::MakeTuple(gb18030Cnv.get(), uConverterErr);
}

Tuple<UConverter*, UErrorCode> _GetUTF8Converter() {
  static thread_local UErrorCode uConverterErr = U_ZERO_ERROR;
  static thread_local std::shared_ptr<UConverter> utf8Cnv(
      ucnv_open("UTF8", &uConverterErr), ucnv_close);
  if (U_FAILURE(uConverterErr)) {
    throw std::runtime_error(
      U_FILE_ACCESS_ERROR == uConverterErr ?
      std::string("Failed to get UTF8 convertor, please check if ICU_DATA environment variable is set") :
      std::string("Failed to get UTF8 convertor, error: " ) + u_errorName(uConverterErr));
  }
  return mozilla::MakeTuple(utf8Cnv.get(), uConverterErr);
}

Tuple<UConverter*, UErrorCode> _GetUCS4Converter() {
  static thread_local UErrorCode uConverterErr = U_ZERO_ERROR;
  static thread_local std::shared_ptr<UConverter> ucs4Cnv(
      ucnv_open("UCS4", &uConverterErr), ucnv_close);
  if (U_FAILURE(uConverterErr)) {
    throw std::runtime_error(
      U_FILE_ACCESS_ERROR == uConverterErr ?
      std::string("Failed to get UCS4 convertor, please check if ICU_DATA environment variable is set") :
      std::string("Failed to get UCS4 convertor, error: " ) + u_errorName(uConverterErr));
  }
  return mozilla::MakeTuple(ucs4Cnv.get(), uConverterErr);
}

size_t GetDeflatedStringLength(const char16_t* chars, size_t nchars) {
  size_t nbytes = nchars;
  UConverter* gb18030Conv = nullptr;
  UErrorCode uConverterErr = U_ZERO_ERROR;
  Tie(gb18030Conv, uConverterErr) = GetUConverter();
  const char16_t* utf16BufferPtr = chars;
  std::unique_ptr<uint8_t[]> utf8Buffer;
  int utf8Lenght = nchars * 4;
  utf8Buffer.reset(new uint8_t[utf8Lenght]);
  uint8_t* utf8BufferPtr = utf8Buffer.get();
  ucnv_fromUnicode(gb18030Conv,
                   (char**)(&utf8BufferPtr), (const char*)(utf8BufferPtr + utf8Lenght),
                   &utf16BufferPtr, utf16BufferPtr + nchars,
                   nullptr, true, &uConverterErr);
  ucnv_reset(gb18030Conv);
  if (U_FAILURE(uConverterErr)) {
    throw std::runtime_error(
      std::string("Failed convert GB18030 characters to get deflated string length, error: " ) + u_errorName(uConverterErr));
  }
  nbytes = utf8BufferPtr - utf8Buffer.get();
  return nbytes;
}

uint32_t GetOneUcs4Char(const uint8_t* chars, size_t nchars) {
  MOZ_ASSERT(1 == nchars || 2 = nchars || 4 == nchars);
  UConverter* gb18030Conv = nullptr;
  UConverter* ucs4Conv = nullptr;
  UErrorCode uConverterErr = U_ZERO_ERROR;
  Tie(gb18030Conv, uConverterErr) = GetUConverter();
  Tie(ucs4Conv, uConverterErr) = _GetUCS4Converter();
  char32_t ucs4cBuffer[2] = {0};
  char32_t* ucs4cBufferPtr = ucs4cBuffer;
  const uint8_t* origBufferPtr = chars;
  ucnv_convertEx(ucs4Conv, gb18030Conv,
                 (char**)(&ucs4cBufferPtr), (const char*)(ucs4cBufferPtr + 2),
                 (const char**)(&origBufferPtr), (const char *)(origBufferPtr + nchars),
                 nullptr, nullptr, nullptr, nullptr, true, true, &uConverterErr);
  ucnv_reset(gb18030Conv);
  ucnv_reset(ucs4Conv);
  if (U_FAILURE(uConverterErr)) {
    throw std::runtime_error(
      std::string("Failed convert GB18030 characters to UCS4, error: " ) + u_errorName(uConverterErr));
  }
  // 0 index is BOM
  if (0xFEFF != ucs4cBuffer[0]) {
    throw std::runtime_error(
      std::string("Failed convert GB18030 characters to UCS4, error: failed to get bom"));
  }
  return ucs4cBuffer[1];
}

uint8_t* ConvertToUTF8(const uint8_t* line) {
  UConverter* gb18030Conv = nullptr;
  UConverter* utf8Conv = nullptr;
  UErrorCode uConverterErr = U_ZERO_ERROR;
  Tie(gb18030Conv, uConverterErr) = GetUConverter();
  Tie(utf8Conv, uConverterErr) = _GetUTF8Converter();
  int length = strlen((const char*)line);
  int utf8Length = length*4 + 1;
  uint8_t* utf8Buffer = (uint8_t*)malloc(utf8Length);
  if (!utf8Buffer) {
    return nullptr;
  }
  uint8_t* utf8WritePointer = utf8Buffer;
  ucnv_convertEx(utf8Conv, gb18030Conv,
                 (char**)(&utf8WritePointer), (const char*)(utf8WritePointer + utf8Length),
                 (const char**)(&line), (const char*)(line + length),
                 nullptr, nullptr, nullptr, nullptr, true, true, &uConverterErr);
  ucnv_reset(gb18030Conv);
  ucnv_reset(utf8Conv);
  if (U_FAILURE(uConverterErr)) {
    throw std::runtime_error(
      std::string("Failed convert GB18030 characters to UTF8, error: " ) + u_errorName(uConverterErr));
  }
  *utf8WritePointer = '\0';
  return utf8Buffer;
}

uint8_t* ConvertFromUTF8(const uint8_t* line) {
  UConverter* gb18030Conv = nullptr;
  UConverter* utf8Conv = nullptr;
  UErrorCode uConverterErr = U_ZERO_ERROR;
  Tie(gb18030Conv, uConverterErr) = GetUConverter();
  Tie(utf8Conv, uConverterErr) = _GetUTF8Converter();
  int length = strlen((const char*)line);
  int utf8Length = length*4 + 1;
  uint8_t* utf8Buffer = (uint8_t*)malloc(utf8Length);
  if (!utf8Buffer) {
    throw std::bad_alloc();
    return nullptr;
  }
  uint8_t* utf8WritePointer = utf8Buffer;
  ucnv_convertEx(gb18030Conv, utf8Conv,
                 (char**)(&utf8WritePointer), (const char*)(utf8WritePointer + utf8Length),
                 (const char**)(&line), (const char*)(line + length),
                 nullptr, nullptr, nullptr, nullptr, true, true, &uConverterErr);
  ucnv_reset(gb18030Conv);
  ucnv_reset(utf8Conv);
  if (U_FAILURE(uConverterErr)) {
    throw std::runtime_error(
      std::string("Failed convert UTF8 characters to GB18030, error: " ) + u_errorName(uConverterErr));
  }
  *utf8WritePointer = '\0';
  return utf8Buffer;
}

}
}