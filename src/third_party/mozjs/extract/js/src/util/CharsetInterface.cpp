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

#include "util/CharsetInterface.h"

#include "util/UTF8Interface.h"
#include "util/GB18030Interface.h"

namespace js {

CharsetInterface::CharsetInterface()
  : GetUConverter(utf8::GetUConverter),
    GetDeflatedStringLength(utf8::GetDeflatedStringLength),
    GetOneUcs4Char(utf8::GetOneUcs4Char),
    GetCPSize(utf8::GetCPSize),
    CheckCPValid(utf8::CheckCPValid),
    ConvertToUTF8(utf8::ConvertToUTF8),
    ConvertFromUTF8(utf8::ConvertFromUTF8),
    canReverseSearch(true) {
}

CharsetInterface& GetGlobCharsetInterface() {
  static CharsetInterface charSetInterface;
  return charSetInterface;
}

void initCharsetInterfaceUTF8() {
  GetGlobCharsetInterface().GetUConverter = utf8::GetUConverter;
  GetGlobCharsetInterface().GetDeflatedStringLength = utf8::GetDeflatedStringLength;
  GetGlobCharsetInterface().GetOneUcs4Char = utf8::GetOneUcs4Char;
  GetGlobCharsetInterface().GetCPSize = utf8::GetCPSize;
  GetGlobCharsetInterface().CheckCPValid = utf8::CheckCPValid;
  GetGlobCharsetInterface().ConvertToUTF8 = utf8::ConvertToUTF8;
  GetGlobCharsetInterface().ConvertFromUTF8 = utf8::ConvertFromUTF8;
  GetGlobCharsetInterface().canReverseSearch = true;
}

void initCharsetInterfaceGB18030() {
  GetGlobCharsetInterface().GetUConverter = gb18030::GetUConverter;
  GetGlobCharsetInterface().GetDeflatedStringLength = gb18030::GetDeflatedStringLength;
  GetGlobCharsetInterface().GetOneUcs4Char = gb18030::GetOneUcs4Char;
  GetGlobCharsetInterface().GetCPSize = gb18030::GetCPSize;
  GetGlobCharsetInterface().CheckCPValid = gb18030::CheckCPValid;
  GetGlobCharsetInterface().ConvertToUTF8 = gb18030::ConvertToUTF8;
  GetGlobCharsetInterface().ConvertFromUTF8 = gb18030::ConvertFromUTF8;
  GetGlobCharsetInterface().canReverseSearch = false;
}

}