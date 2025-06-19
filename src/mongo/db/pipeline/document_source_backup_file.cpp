/**
 *    Copyright (C) 2018-present SequoiaDB, Inc.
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

#define MONGO_LOGV2_DEFAULT_COMPONENT ::mongo::logv2::LogComponent::kQuery

#include "mongo/db/pipeline/document_source_backup_file.h"
#include "mongo/base/error_codes.h"
#include "mongo/bson/bsonmisc.h"
#include "mongo/bson/bsontypes.h"
#include "mongo/logv2/log.h"
#include "mongo/platform/basic.h"

#include <streambuf>

namespace mongo {

namespace {
constexpr StringData kBackupId = "backupId"_sd;
constexpr StringData kFile = "file"_sd;
constexpr StringData kByteOffset = "byteOffset"_sd;

// 16MB - 8KB
static constexpr int kBlockSize = 16769024;

// We only link this file into mongod so this stage doesn't exist in mongos
REGISTER_INTERNAL_DOCUMENT_SOURCE(_backupFile,
                                  DocumentSourceBackupFile::LiteParsed::parse,
                                  DocumentSourceBackupFile::createFromBson,
                                  true);
}  // namespace

using boost::intrusive_ptr;

std::unique_ptr<DocumentSourceBackupFile::LiteParsed> DocumentSourceBackupFile::LiteParsed::parse(
    const NamespaceString& nss, const BSONElement& spec) {

    return std::make_unique<DocumentSourceBackupFile::LiteParsed>(spec.fieldName());
}

const char* DocumentSourceBackupFile::getSourceName() const {
    return kStageName.rawData();
}

Value DocumentSourceBackupFile::serialize(const SerializationOptions& opts) const {
    return Value(Document{{getSourceName(),
                           Document{{kBackupId, Value(_options.backupId)},
                                    {kFile, Value(_options.file)},
                                    {kByteOffset, Value((long long)_options.byteOffset)}}}});
}

DocumentSource::GetNextResult DocumentSourceBackupFile::doGetNext() {
    Document doc;
    if (_fd.eof()) {
        return GetNextResult::makeEOF();
    }

    if (!_buf) {
        _buf = std::make_unique<char[]>(kBlockSize);
    }

    auto offset = _fd.tellg();
    uassert(
        ErrorCodes::FileStreamFailed,
        str::stream() << "Error reading file " << _options.file
            << ", expected offset " << _offset << ", actural offset " << offset,
        offset == _offset
    );
    _fd.read(_buf.get(), kBlockSize);
    uassert(
        ErrorCodes::FileStreamFailed,
        str::stream() << "Error reading file " << _options.file << " at offset " << _offset,
        !_fd.bad()
    );
    int byteRead = _fd.gcount();
    bool eof = _fd.eof();

    // check backup ID
    auto hooks = BackupCursorHooks::get(pExpCtx->opCtx->getServiceContext());
    uassert(ErrorCodes::CursorKilled,
            str::stream() << "Backup with ID " << _options.backupId.toString() << " was closed while "
                << "reading backup file " << _options.file,
            hooks->isFileReturnedByCursor(_options.backupId, _options.file));

    doc = Document{{"byteOffset", Value(static_cast<long long>(_offset))},
                   {"data", Value(BSONBinData(_buf.get(), byteRead, BinDataGeneral))},
                   {"endOfFile", Value(eof)}};

    _offset += byteRead;

    return doc;
}

intrusive_ptr<DocumentSource> DocumentSourceBackupFile::createFromBson(
    BSONElement spec, const intrusive_ptr<ExpressionContext>& pExpCtx) {
    pExpCtx->tailableMode = TailableModeEnum::kNormal;

    uassert(ErrorCodes::FailedToParse,
            str::stream() << kStageName << " parameters must be specified in an object, but found: "
                          << typeName(spec.type()),
            spec.type() == Object);

    std::optional<UUID> backupId;
    std::optional<std::string> fileName;
    std::optional<off_t> byteOffset;

    for (auto&& elem : spec.embeddedObject()) {
        const auto fieldName = elem.fieldNameStringData();
        if (fieldName == kBackupId) {
            uassert(ErrorCodes::TypeMismatch,
                    str::stream() << "The '" << fieldName << "' parameter of the " << kStageName
                                  << " stage must be a UUID value, but found: "
                                  << typeName(elem.type()),
                    elem.type() == BSONType::BinData && elem.binDataType() == BinDataType::newUUID);
            auto res = UUID::parse(elem);
            uassert(ErrorCodes::TypeMismatch,
                    str::stream() << "The '" << fieldName << "' parameter of the " << kStageName
                                  << "stage failed to parse as UUID",
                    res.isOK());
            backupId = res.getValue();
        } else if (fieldName == kFile) {
            uassert(ErrorCodes::TypeMismatch,
                    str::stream() << "The '" << fieldName << "' parameter of the " << kStageName
                                  << " stage must be a string value, but found: "
                                  << typeName(elem.type()),
                    elem.type() == BSONType::String);
            fileName = elem.String();
        } else if (fieldName == kByteOffset) {
            uassert(ErrorCodes::TypeMismatch,
                    str::stream() << "The '" << fieldName << "' parameter of the " << kStageName
                                  << " stage must be a integer, but found: "
                                  << typeName(elem.type()),
                    elem.type() == BSONType::NumberInt || elem.type() == BSONType::NumberLong);
            byteOffset = elem.safeNumberLong();
        }
    }

    uassert(ErrorCodes::InvalidOptions,
            str::stream() << "Required parameter missing: " << kBackupId,
            backupId);
    uassert(ErrorCodes::InvalidOptions,
            str::stream() << "Required parameter missing: " << kFile,
            fileName);
    uassert(ErrorCodes::InvalidOptions,
            str::stream() << "Required parameter missing: " << kByteOffset,
            byteOffset);

    auto hooks = BackupCursorHooks::get(pExpCtx->opCtx->getServiceContext());
    uassert(ErrorCodes::CursorKilled,
            str::stream() << "Backup with ID " << backupId->toString() << " was closed while "
                << "reading backup file " << *fileName,
            hooks->isFileReturnedByCursor(*backupId, *fileName));

    return new DocumentSourceBackupFile(
        Options{
            *backupId,
            std::move(*fileName),
            *byteOffset,
        },
        pExpCtx);
}

DocumentSourceBackupFile::DocumentSourceBackupFile(Options&& options,
                                                   const intrusive_ptr<ExpressionContext>& expCtx)
    : DocumentSource(kStageName, expCtx),
      _options(std::move(options)),
      _fd(_options.file, std::ios::binary),
      _offset(_options.byteOffset) {
    uassert(ErrorCodes::FileOpenFailed,
            str::stream() << "File " << _options.file << " is not open",
            _fd.is_open());
    _fd.seekg(_offset);
    uassert(ErrorCodes::FileOpenFailed,
            str::stream() << "Failed to set read position " << _offset << " in file " << _options.file,
            !_fd.fail());
}

DocumentSourceBackupFile::~DocumentSourceBackupFile() {
    _fd.close();
}
}  // namespace mongo
