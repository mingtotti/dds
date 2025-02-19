/*======
This file is part of Percona Server for MongoDB.

Copyright (C) 2018-present Percona and/or its affiliates. All rights reserved.

    This program is free software: you can redistribute it and/or modify
    it under the terms of the Server Side Public License, version 1,
    as published by MongoDB, Inc.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    Server Side Public License for more details.

    You should have received a copy of the Server Side Public License
    along with this program. If not, see
    <http://www.mongodb.com/licensing/server-side-public-license>.

    As a special exception, the copyright holders give permission to link the
    code of portions of this program with the OpenSSL library under certain
    conditions as described in each individual source file and distribute
    linked combinations including the program with the OpenSSL library. You
    must comply with the Server Side Public License in all respects for
    all of the code used other than as permitted herein. If you modify file(s)
    with this exception, you may extend this exception to your version of the
    file(s), but you are not obligated to do so. If you do not wish to do so,
    delete this exception statement from your version. If you delete this
    exception statement from all source files in the program, then also delete
    it in the license file.
======= */

#pragma once

#include <map>
#include <memory>
#include <mutex>
#include <shared_mutex>

#include "mongo/base/status.h"

namespace mongo {

class OperationContext;

class StorageCachedExtension {
public:
    StorageCachedExtension() = default;
    virtual ~StorageCachedExtension() = default;

    virtual Status onRecovery(OperationContext* opCtx, bool fromUnclean, bool readonly) = 0;
    virtual void onFlush(OperationContext* opCtx) = 0;
    virtual void onBackup(OperationContext* opCtx) = 0;
    virtual void onCheckpoint(OperationContext* opCtx) = 0;
    virtual std::string getName() const = 0;
};

class StorageCachedExtensionManager {
public:
    StorageCachedExtensionManager() = default;
    ~StorageCachedExtensionManager() {
        std::unique_lock<std::shared_mutex> lock(_mutex);
        _extensions.clear();
    }

    bool registerExtension(std::shared_ptr<StorageCachedExtension> extension) {
        std::unique_lock<std::shared_mutex> lock(_mutex);
        if (_extensions.count(extension->getName()) > 0) {
            return false;
        }
        _extensions[extension->getName()] = extension;
        return true;
    }

    void unregisterExtension(const std::string &name) {
        std::unique_lock<std::shared_mutex> lock(_mutex);
        _extensions.erase(name);
    }

    std::shared_ptr<StorageCachedExtension> getExtension(const std::string &name) {
        std::shared_lock<std::shared_mutex> lock(_mutex);
        auto iter = _extensions.find(name);
        if (iter != _extensions.end()) {
            return iter->second;
        }
        return nullptr;
    }

    Status onRecovery(OperationContext* opCtx, bool fromUnclean, bool readonly) {
        std::shared_lock<std::shared_mutex> lock(_mutex);
        for (auto& [name, extension] : _extensions) {
            Status res = extension->onRecovery(opCtx, fromUnclean, readonly);
            if (!res.isOK()) {
                return res;
            }
        }
        return Status::OK();
    }

    void onFlush(OperationContext* opCtx) {
        std::shared_lock<std::shared_mutex> lock(_mutex);
        for (auto& [name, extension] : _extensions) {
            extension->onFlush(opCtx);
        }
    }

    void onBackup(OperationContext* opCtx) {
        std::shared_lock<std::shared_mutex> lock(_mutex);
        for (auto& [name, extension] : _extensions) {
            extension->onBackup(opCtx);
        }
    }

    void onCheckpoint(OperationContext* opCtx) {
        std::shared_lock<std::shared_mutex> lock(_mutex);
        for (auto& [name, extension] : _extensions) {
            extension->onCheckpoint(opCtx);
        }
    }

protected:
    std::shared_mutex _mutex;
    std::map<std::string, std::shared_ptr<StorageCachedExtension>> _extensions;
};

}  // end of sequoiadb namespace.
