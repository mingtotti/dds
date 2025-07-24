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

#include "util/UTF8Interface.h"
#include <stdexcept>

using mozilla::MakeTuple;
using mozilla::Tie;
using mozilla::Tuple;

namespace js {
namespace utf8 {

Tuple<UConverter*, UErrorCode> GetUConverter() {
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

}
}