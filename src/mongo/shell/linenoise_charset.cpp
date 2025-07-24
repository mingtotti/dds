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

#include "mongo/shell/linenoise_charset.h"
#include "mongo/shell/linenoise_utf8.h"
#include "mongo/shell/linenoise_gb18030.h"

#ifdef _WIN32
#include "mongo/platform/windows_basic.h"
#include "mongo/util/text.h"
#include <io.h>
#else
#include <unistd.h>
#endif

namespace linenoise_charset {

StringInterface::StringInterface()
: copyString32(linenoise_utf8::copyString32),
  copyString32to8(linenoise_utf8::copyString32to8),
  copyString8to32(linenoise_utf8::copyString8to32),
  copyString32to8counted(linenoise_utf8::copyString32to8counted),
  getNWidth(linenoise_utf8::getNWidth),
  getWidth(linenoise_utf8::getWidth) {}

StringInterface& getStringInterface() {
    static StringInterface stringInterface;
    return stringInterface;
}

static void _initStringInterface(copyString32Func copyString32,
                                 copyString32to8Func copyString32to8,
                                 copyString8to32Func copyString8to32,
                                 copyString32to8countedFunc copyString32to8counted,
                                 getNWidthFunc getNWidth,
                                 getWidthFunc getWidth)
{
    StringInterface& interface = getStringInterface();
    interface.copyString32 = copyString32;
    interface.copyString32to8 = copyString32to8;
    interface.copyString8to32 = copyString8to32;
    interface.copyString32to8counted = copyString32to8counted;
    interface.getNWidth = getNWidth;
    interface.getWidth = getWidth;
}

void initStringInterfaceUTF8() {
    _initStringInterface(linenoise_utf8::copyString32,
                         linenoise_utf8::copyString32to8,
                         linenoise_utf8::copyString8to32,
                         linenoise_utf8::copyString32to8counted,
                         linenoise_utf8::getNWidth,
                         linenoise_utf8::getWidth);
}

void initStringInterfaceGB18030() {
    _initStringInterface(linenoise_gb18030::copyString32,
                         linenoise_gb18030::copyString32to8,
                         linenoise_gb18030::copyString8to32,
                         linenoise_gb18030::copyString32to8counted,
                         linenoise_gb18030::getNWidth,
                         linenoise_gb18030::getWidth);
}

/**
 * Count characters (i.e. Unicode code points, array elements) in a null terminated uchar32 string
 *
 * @param str32     Source uchar32 string
 * @return          String length in characters
 */
size_t strlen32(const uchar32* str32) {
    size_t length = 0;
    while (*str32++) {
        ++length;
    }
    return length;
}

/**
 * Compare two uchar32 null-terminated strings with length parameter
 *
 * @param first32   First string to compare
 * @param second32  Second string to compare
 * @param length    Maximum number of characters to compare
 * @return          Negative if first < second, positive if first > second, zero if equal
 */
int strncmp32(uchar32* first32, uchar32* second32, size_t length) {
    while (length--) {
        if (*first32 == 0 || *first32 != *second32) {
            return *first32 - *second32;
        }
        ++first32;
        ++second32;
    }
    return 0;
}

/**
 * Internally convert an array of uchar32 characters of specified length to UTF-8 and write it to
 * fileHandle
 *
 * @param fileHandle                File handle to write to
 * @param string32                  Source uchar32 characters, may not be null terminated
 * @param sourceLengthInCharacters  Number of source characters to convert and write
 * @return                          Number of bytes written, -1 on error
 */
int write32(int fileHandle, const uchar32* string32, unsigned int sourceLengthInCharacters) {
    size_t tempBufferBytes = 4 * sourceLengthInCharacters + 1;
    std::unique_ptr<char[]> tempCharString(new char[tempBufferBytes]);
    size_t count = getStringInterface().copyString32to8counted(
                                        reinterpret_cast<uchar8*>(tempCharString.get()),
                                        string32,
                                        tempBufferBytes,
                                        sourceLengthInCharacters);
#if defined(_WIN32)
    if (_isatty(fileHandle)) {
        bool success = mongo::writeUtf8ToWindowsConsole(tempCharString.get(), count);
        if (!success) {
            return -1;
        }
        return count;
    } else {
        return _write(fileHandle, tempCharString.get(), count);
    }
#else
    return write(fileHandle, tempCharString.get(), count);
#endif
}

}  // namespace linenoise
