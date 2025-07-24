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

#include <algorithm>
#include <functional>
#include <memory>
#include <string.h>

namespace linenoise_charset {

typedef unsigned char uchar8;  // UTF-8 octet
typedef char32_t uchar32;      // Unicode code point

typedef std::function<void(uchar32*, const uchar32*, size_t)>
    copyString32Func;
typedef std::function<void(uchar8*, const uchar32*, size_t)>
    copyString32to8Func;
typedef std::function<void(uchar32*, const uchar8*, size_t, size_t&, int&)>
    copyString8to32Func;
typedef std::function<size_t(uchar8*, const uchar32*, size_t, size_t)>
    copyString32to8countedFunc;
typedef std::function<int(uchar32*, int)> getNWidthFunc;
typedef std::function<int(uchar32)> getWidthFunc;

struct StringInterface {
    copyString32Func copyString32 = nullptr;
    copyString32to8Func copyString32to8 = nullptr;
    copyString8to32Func copyString8to32 = nullptr;
    copyString32to8countedFunc copyString32to8counted = nullptr;
    getNWidthFunc getNWidth = nullptr;
    getWidthFunc getWidth = nullptr;

    StringInterface();
};

StringInterface& getStringInterface();
void initStringInterfaceUTF8();
void initStringInterfaceGB18030();

/**
 * Count characters (i.e. Unicode code points, array elements) in a null terminated uchar32 string
 *
 * @param str32     Source uchar32 string
 * @return          std::string length in characters
 */
size_t strlen32(const uchar32* str32);

/**
 * Compare two uchar32 null-terminated strings with length parameter
 *
 * @param first32   First std::string to compare
 * @param second32  Second std::string to compare
 * @param length    Maximum number of characters to compare
 * @return          Negative if first < second, positive if first > second, zero if equal
 */
int strncmp32(uchar32* first32, uchar32* second32, size_t length);

/**
 * Internally convert an array of uchar32 characters of specified length to UTF-8 and write it to
 * fileHandle
 *
 * @param fileHandle                File handle to write to
 * @param string32                  Source uchar32 character array, may not be null terminated
 * @param sourceLengthInCharacters  Number of source characters to convert and write
 * @return                          Number of bytes written, -1 on error
 */
int write32(int fileHandle, const uchar32* string32, unsigned int sourceLengthInCharacters);

/**
 * Template and classes for uchar8 and uchar32 strings
 */
template <typename char_type>
struct UtfStringMixin {
    typedef char_type char_t;  // inherited

    UtfStringMixin() : _len(0), _cap(0), _chars(0) {}

    UtfStringMixin(const UtfStringMixin& other)  // copies like std::string
        : _len(other._len), _cap(other._len + 1), _chars(other._chars), _str(new char_t[_cap]) {
        memcpy(_str.get(), other._str.get(), _cap * sizeof(char_t));
    }

    UtfStringMixin& operator=(UtfStringMixin copy) {
        this->swap(copy);
        return *this;
    }

    char_t* get() const {
        return _str.get();
    }
    char_t& operator[](size_t idx) {
        return _str[idx];
    }
    const char_t& operator[](size_t idx) const {
        return _str[idx];
    }

    size_t length() const {
        return _len;
    }
    size_t capacity() const {
        return _cap;
    }
    size_t chars() const {
        return _chars;
    }

    void swap(UtfStringMixin& other) {
        std::swap(_len, other._len);
        std::swap(_cap, other._cap);
        std::swap(_chars, other._chars);
        _str.swap(other._str);
    }

protected:
    size_t _len;    // in units of char_t without nul
    size_t _cap;    // size of _str buffer including nul
    size_t _chars;  // number of codepoints
    std::unique_ptr<char_t[]> _str;
};

struct Utf32String;
struct Utf8String;

struct Utf8String : public UtfStringMixin<uchar8> {
    Utf8String() {}
    explicit Utf8String(const uchar32* s, int chars = -1) {
        if (chars == -1) {
            initFrom32(s, strlen32(s));
        } else {
            initFrom32(s, chars);
        }
    }
    explicit Utf8String(const Utf32String& c);  // defined after utf32String

private:
    void initFrom32(const uchar32* s, int chars) {
        _chars = chars;
        _cap = _chars * sizeof(uchar32) + 1;
        _str.reset(new char_t[_cap]);
        _len = getStringInterface().copyString32to8counted(_str.get(), s, _cap, chars);
    }
};

struct Utf32String : public UtfStringMixin<uchar32> {
    Utf32String() {}
    explicit Utf32String(const uchar32* s) {
        _chars = _len = strlen32(s);
        _cap = _len + 1;
        _str.reset(new uchar32[_cap]);
        memcpy(_str.get(), s, _cap * sizeof(uchar32));
    }
    explicit Utf32String(const uchar32* s, int textLen) {
        _chars = _len = textLen;
        _cap = _len + 1;
        _str.reset(new uchar32[_cap]);
        memcpy(_str.get(), s, _len * sizeof(uchar32));
        _str[_len] = 0;
    }
    explicit Utf32String(const uchar8* s, int chars = -1) {
        initFrom8(s, chars);
    }
    explicit Utf32String(const Utf8String& c) {
        initFrom8(c.get(), c.chars());
    }
    explicit Utf32String(size_t reserve) {
        _len = 0;
        _cap = reserve;
        _chars = 0;
        _str.reset(new uchar32[_cap]);
        _str[0] = 0;
    }
    void initFromBuffer(void) {
        _chars = _len = strlen32(_str.get());
    }

private:
    void initFrom8(const uchar8* s, int chars) {
        Utf32String temp;
        if (chars == -1) {
            temp._cap = strlen(reinterpret_cast<const char*>(s)) + 1;  // worst case ASCII
        } else {
            temp._cap = chars + 1;
        }
        temp._str.reset(new char_t[temp._cap]);
        int error;
        getStringInterface().copyString8to32(temp._str.get(), s, temp._cap, temp._chars, error);
        temp._len = temp._chars;
        this->swap(temp);
    }
};

inline Utf8String::Utf8String(const Utf32String& s) {
    initFrom32(s.get(), s.chars());
}

}  // namespace linenoise
