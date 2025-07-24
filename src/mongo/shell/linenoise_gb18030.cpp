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

#include "mongo/shell/linenoise_gb18030.h"
#include "mk_wcwidth.h"
#include "mongo/shell/linenoise_utf8.h"
#include "unicode/putil.h"
#include "unicode/ucnv.h"
#include "unicode/utypes.h"
#include <stdexcept>

#ifdef _WIN32
#include "mongo/platform/windows_basic.h"
#include "mongo/util/text.h"
#include <io.h>
#else
#include <unistd.h>
#endif

namespace linenoise_gb18030 {

UConverter* getGB18030UConverter() {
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
    return gb18030Cnv.get();
}

UConverter* getUTF8UConverter() {
    static thread_local UErrorCode uConverterErr = U_ZERO_ERROR;
    static thread_local std::shared_ptr<UConverter> utf8Cnv(
        ucnv_open("UTF8", &uConverterErr), ucnv_close);
    if (U_FAILURE(uConverterErr)) {
        throw std::runtime_error(
            U_FILE_ACCESS_ERROR == uConverterErr ?
            std::string("Failed to get UTF8 convertor, please check if ICU_DATA environment variable is set") :
            std::string("Failed to get UTF8 convertor, error: " ) + u_errorName(uConverterErr)
        );
    }
    return utf8Cnv.get();
}

int convertToUTF8( const uchar8* source8,
                   size_t sourceLengthInBytes,
                   uchar8* dest8,
                   size_t destLengthInBytes) {
    int convertedLength = 0;
    UErrorCode uConverterErr = U_ZERO_ERROR;
    UConverter* gb18030Cnv = getGB18030UConverter();
    UConverter* utf8Cnv = getUTF8UConverter();
    uchar8* destStart = dest8;
    ucnv_convertEx(utf8Cnv,
                   gb18030Cnv,
                   reinterpret_cast<char**>(&dest8),
                   reinterpret_cast<char*>(dest8 + destLengthInBytes),
                   reinterpret_cast<const char**>(&source8),
                   reinterpret_cast<const char*>(source8 + sourceLengthInBytes),
                   nullptr,
                   nullptr,
                   nullptr,
                   nullptr,
                   true,
                   true,
                   &uConverterErr);
    if (U_FAILURE(uConverterErr)) {
        throw std::runtime_error(
            U_FILE_ACCESS_ERROR == uConverterErr ?
            std::string("Failed to convert GB18030 to UTF8, please check if ICU_DATA environment variable is set") :
            std::string("Failed to convert GB18030 to UTF8, error: " ) + u_errorName(uConverterErr)
        );
    }
    convertedLength = dest8 - destStart;
    return convertedLength;
}

int convertToGB18030( const uchar8* source8,
                      size_t sourceLengthInBytes,
                      uchar8* dest8,
                      size_t destLengthInBytes) {
    int convertedLength = 0;
    UErrorCode uConverterErr = U_ZERO_ERROR;
    UConverter* gb18030Cnv = getGB18030UConverter();
    UConverter* utf8Cnv = getUTF8UConverter();
    uchar8* destStart = dest8;
    ucnv_convertEx(gb18030Cnv,
                   utf8Cnv,
                   reinterpret_cast<char**>(&dest8),
                   reinterpret_cast<char*>(dest8 + destLengthInBytes),
                   reinterpret_cast<const char**>(&source8),
                   reinterpret_cast<const char*>(source8 + sourceLengthInBytes),
                   nullptr,
                   nullptr,
                   nullptr,
                   nullptr,
                   true,
                   true,
                   &uConverterErr);
    if (U_FAILURE(uConverterErr)) {
        throw std::runtime_error(
            U_FILE_ACCESS_ERROR == uConverterErr ?
            std::string("Failed to convert UTF8 to GB18030, please check if ICU_DATA environment variable is set") :
            std::string("Failed to convert UTF8 to GB18030, error: " ) + u_errorName(uConverterErr)
        );
    }
    convertedLength = dest8 - destStart;
    return convertedLength;
}

/**
 * Convert a null terminated UTF-8 string from UTF-8 and store it in a uchar32 destination buffer
 * Always null terminates the destination string if at least one character position is available
 * Errors in the UTF-8 encoding will be handled in two ways: the erroneous characters will be
 * converted to the Unicode error character U+FFFD and flag bits will be set in the
 * conversionErrorCode int.
 *
 * @param uchar32output                 Destination uchar32 buffer
 * @param utf8input                     Source UTF-8 string
 * @param outputBufferSizeInCharacters  Destination buffer size in characters
 * @param outputUnicodeCharacterCount   Number of uchar32 characters placed in output buffer
 * @param conversionErrorCode           Flag bits from enum BadUTF8, or zero if no error
 */
void copyString8to32(uchar32* uchar32output,
                     const uchar8* utf8input,
                     size_t outputBufferSizeInCharacters,
                     size_t& outputUnicodeCharacterCount,
                     int& conversionErrorCode) {
    conversionErrorCode = BadGB18030_no_error;
    if (outputBufferSizeInCharacters == 0) {
        outputUnicodeCharacterCount = 0;
        return;
    }
    static const uchar32 errorCharacter = 0xFFFD;
    const uchar8* pIn = utf8input;
    uchar32* pOut = uchar32output;
    uchar32 res;
    int reducedBufferSize = outputBufferSizeInCharacters - 1;
    while (*pIn && (pOut - uchar32output) < reducedBufferSize) {
        // default to error character so we don't set this in 18 places below
        res = errorCharacter;

        if (pIn[0] <= 0x7F) {
            res = pIn[0];
            pIn += 1;
        } else if (pIn[0] >= 0x81 && pIn[0] <= 0xFE) {
            if (!pIn[1]) {
                // need next byte
                break;
            } else if ((pIn[1] >= 0x40 && pIn[1] <= 0x7E) ||
                (pIn[1] >= 0x80 && pIn[1] <= 0xFE)) {
                uchar8 tmp8[4] = { 0 };
                uchar32 tmp32[2];
                size_t ucharCount;
                int errorCode;
                convertToUTF8( pIn, 2, tmp8, 4);
                linenoise_utf8::copyString8to32( tmp32, tmp8, 2, ucharCount, errorCode);
                if (ucharCount) {
                    res = tmp32[0];
                } else {
                    conversionErrorCode |= errorCode;
                }
                pIn += 2;
            } else if (pIn[1] >= 0x30 && pIn[1] <= 0x39) {
                if (!pIn[2]) {
                    // need next byte
                    break;
                } else if ((pIn[2] >= 0x81 && pIn[2] <= 0xFE)) {
                    if (!pIn[3]) {
                        // need next byte
                        break;
                    } else if ((pIn[3] >= 0x30 && pIn[3] <= 0x39)) {
                        uchar8 tmp8[4] = { 0 };
                        uchar32 tmp32[2];
                        size_t ucharCount;
                        int errorCode;
                        convertToUTF8( pIn, 4, tmp8, 4);
                        linenoise_utf8::copyString8to32( tmp32, tmp8, 2, ucharCount, errorCode);
                        if (ucharCount) {
                            res = tmp32[0];
                        } else {
                            conversionErrorCode |= errorCode;
                        }
                        pIn += 4;
                    } else {
                        conversionErrorCode |= BadGB18030_invalid_byte;
                        pIn += 4;
                    }
                } else {
                    conversionErrorCode |= BadGB18030_invalid_byte;
                    pIn += 3;
                }
            } else {
                conversionErrorCode |= BadGB18030_invalid_byte;
                pIn += 2;
            }
        } else {
            conversionErrorCode |= BadGB18030_invalid_byte;
            pIn += 1;
        }
        *pOut++ = res;
    }
    *pOut = 0;
    outputUnicodeCharacterCount = pOut - uchar32output;
}

/**
 * Copy a null terminated uchar32 string to a uchar32 destination buffer
 * Always null terminates the destination string if at least one character position is available
 *
 * @param dest32                    Destination uchar32 buffer
 * @param source32                  Source uchar32 string
 * @param destLengthInCharacters    Destination buffer length in characters
 */
void copyString32(uchar32* dest32, const uchar32* source32, size_t destLengthInCharacters) {
    if (destLengthInCharacters) {
        while (*source32 && --destLengthInCharacters > 0) {
            *dest32++ = *source32++;
        }
        *dest32 = 0;
    }
}

/**
 * Convert a specified number of uchar32 characters from a possibly null terminated uchar32 string
 * to UTF-8 and store it in a uchar8 destination buffer
 * Always null terminates the destination string if at least one character position is available
 *
 * @param dest8                     Destination uchar8 buffer
 * @param source32                  Source uchar32 string
 * @param outputBufferSizeInBytes   Destination buffer size in bytes
 * @param charCount                 Maximum number of uchar32 characters to process
 * @return                          Count of bytes written to output buffer, not including null
 *                                  terminator
 */
size_t copyString32to8counted(uchar8* dest8,
                              const uchar32* source32,
                              size_t outputBufferSizeInBytes,
                              size_t charCount) {
    size_t outputUTF8ByteCount = 0;
    if (outputBufferSizeInBytes) {
        size_t reducedBufferSize = outputBufferSizeInBytes - 4;
        while (charCount-- && *source32 && outputUTF8ByteCount < reducedBufferSize) {
            uchar8 tmpU[5] = {0}, tmpG[5] = {0};
            size_t tmpSize = linenoise_utf8::copyString32to8counted(tmpU, source32, 5, 1);
            source32++;
            int converted = convertToGB18030(tmpU, tmpSize, tmpG, 5);
            for (int i = 0; i < converted; ++ i ) {
                *dest8++ = tmpG[i];
            }
            outputUTF8ByteCount += converted;
        }
        *dest8 = 0;
    }
    return outputUTF8ByteCount;
}

/**
 * Convert a null terminated uchar32 string to UTF-8 and store it in a uchar8 destination buffer
 * Always null terminates the destination string if at least one character position is available
 *
 * @param dest8                     Destination uchar8 buffer
 * @param source32                  Source uchar32 string
 * @param outputBufferSizeInBytes   Destination buffer size in bytes
 * @return                          Count of bytes written to output buffer, not including null
 *                                  terminator
 */
size_t copyString32to8(uchar8* dest8, const uchar32* source32, size_t outputBufferSizeInBytes) {
    return copyString32to8counted(dest8, source32, outputBufferSizeInBytes, 0x7FFFFFFF);
}

int getNWidth(uchar32* buf32, int length) {
    return mk_wcswidth_cjk(reinterpret_cast<const int*>(buf32), length);
}

int getWidth(uchar32 char32) {
    return mk_wcwidth_cjk((int)(char32));
}

}  // namespace linenoise_gb18030
