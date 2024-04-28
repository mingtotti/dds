/**
 *    Copyright (C) 2018-present MongoDB, Inc.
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

#include <cstring>
#include <filesystem>
#include <libcgroup.h>

#include "mongo/util/cgroup_util.h"
#include "mongo/platform/process_id.h"

namespace mongo::cgroup_util {

namespace {

class CGroupGuard {
public:
    CGroupGuard() = delete;
    CGroupGuard(const CGroupGuard&) = delete;
    CGroupGuard& operator=(const CGroupGuard&) = delete;
    CGroupGuard(CGroupGuard&& o) = delete;
    CGroupGuard& operator=(CGroupGuard&& o) = delete;

    explicit CGroupGuard(const char* controllerName) {
        if (_initVersion(controllerName) &&
            _initControllerPath(controllerName) &&
            _initCGroup()) {
            _controller = cgroup_get_controller(_ptr, controllerName);
        }
    }

    ~CGroupGuard() {
        _controller = nullptr;
        if (_path) {
            free(_path);
            _path = nullptr;
        }
        if (_ptr) {
            cgroup_free(&_ptr);
            _ptr = nullptr;
        }
    }

    cg_version_t getVersion() {
        return _version;
    }

    cgroup_controller* getController() {
        return _controller;
    }

protected:
    void _reset() {
        if (_path) {
            free(_path);
            _path = nullptr;
        }
        if (_ptr) {
            cgroup_free(&_ptr);
            _ptr = nullptr;
        }
        _version = cg_version_t::CGROUP_UNK;
    }

    bool _initVersion(const char* controller) {
        if (cgroup_get_controller_version(controller, &_version)) {
            return false;
        }
        return true;
    }

    bool _initControllerPath(const char* controller) {
        FILE* pidFD = NULL;
        bool isUnified = (_version == CGROUP_V2);
        char* path = NULL;

        pid_t pid = ProcessId::getCurrent().toNative();

        if (asprintf(&path, "/proc/%d/cgroup", pid) <= 0) {
            return false;
        }

        pidFD = fopen(path, "re");
        if (!pidFD) {
            return false;
        }

        while (!feof(pidFD)) {
            char controllers[FILENAME_MAX];
            char cgroupPath[FILENAME_MAX + 1];
            int num = 0;

            /*
             * with unified mode, the /proc/pid/cgroup the output is
             * similar to that of cgroup legacy and hybrid modes:
             * hierarchy-ID:controller-list:cgroup-path
             *
             * the difference is that in cgroup v2:
             * - hierarchy-ID is always 0 (one hierarchy allowed)
             * - controller-list is empty
             */
            if (isUnified) {
                int ret = fscanf(pidFD, "%d::%4096s\n", &num, cgroupPath);
                if (ret != 2) {
                    ret = fscanf(pidFD, "%*[^\n]\n");
                    if (ret == 0)
                        continue;
                    break;
                }
                _path = strdup(cgroupPath);
                break;
            } else {
                int ret = fscanf(pidFD, "%d:%[^:]:%4096s\n", &num, controllers, cgroupPath);
                if (ret != 3) {
                    break;
                }
                char* savedptr = nullptr;
                char* token = nullptr;
                token = strtok_r(controllers, ",", &savedptr);
                while (token) {
                    if (strncmp(controller, token, strlen(controller) + 1) == 0) {
                        _path = strdup(cgroupPath);
                        break;
                    }
                    token = strtok_r(NULL, ",", &savedptr);
                }
            }
        }

        fclose(pidFD);
        if (!_path) {
            return false;
        }
        return true;
    }

    bool _initCGroup() {
        _ptr = cgroup_new_cgroup(_path);
        if (!_ptr) {
            return false;
        }
        if (cgroup_get_cgroup(_ptr)) {
            return false;
        }
        return true;
    }

private:
    char* _path = nullptr;
    cgroup* _ptr = nullptr;
    cg_version_t _version = cg_version_t::CGROUP_UNK;
    cgroup_controller* _controller = nullptr;
};

}  // namespace

boost::optional<double> getCPUQuotaInCore() {
    CGroupGuard guard("cpu");
    cg_version_t version = guard.getVersion();
    cgroup_controller* controller = guard.getController();
    if (!controller) {
        return {};
    }
    double result = 0.0;
    bool isUnlimited = false;
    switch (version) {
        case CGROUP_V1: {
            int64_t cfs_period_us = 0, cfs_quota_us = 0;
            if (cgroup_get_value_int64(controller, "cpu.cfs_period_us", &cfs_period_us) ||
                cgroup_get_value_int64(controller, "cpu.cfs_quota_us", &cfs_quota_us)) {
                // Failed to get values, assume unlimited
                isUnlimited = true;
            } else if (cfs_quota_us == -1 || cfs_quota_us == 0) {
                // Unlimited
                isUnlimited = true;
            } else {
                result = (double)cfs_quota_us / (double)cfs_period_us;
            }
            break;
        }
        case CGROUP_V2: {
            char* str = nullptr;
            if (cgroup_get_value_string(controller, "cpu.max", &str)) {
                // Failed to get value, assume unlimited
                isUnlimited = true;
            } else {
                std::istringstream iss(str);
                std::string quota, period;
                iss >> quota >> period;
                free(str);
                if (quota == "max") {
                    // Unlimited
                    isUnlimited = true;
                } else {
                    double quotaValue = std::stod(quota);
                    double periodValue = std::stod(period);
                    if (periodValue == 0) {
                        isUnlimited = true;
                    } else {
                        result = quotaValue / periodValue;
                    }
                }
            }
            break;
        }
        default: {
            // Unknown cgroup version, assume unlimited
            isUnlimited = true;
            break;
        }
    }
    if (isUnlimited) {
        return {};
    }
    return result;
}

boost::optional<std::int64_t> getMemoryLimitInBytes() {
    CGroupGuard guard("memory");
    cg_version_t version = guard.getVersion();
    cgroup_controller* controller = guard.getController();
    if (!controller) {
        return {};
    }

    std::int64_t result = 0;
    bool isUnlimited = false;
    switch (version) {
        case CGROUP_V1: {
            if (cgroup_get_value_int64(controller, "memory.limit_in_bytes", &result)) {
                // Failed to get value, assume unlimited
                isUnlimited = true;
            } else {
                // For v1, a large value means unlimited
                static constexpr int64_t max_bytes_on_v1 = 9000000000000000000;
                if (result >= max_bytes_on_v1) {
                    isUnlimited = true;
                }
            }
            break;
        }
        case CGROUP_V2: {
            if (cgroup_get_value_int64(controller, "memory.max", &result)) {
                // Failed to get value, assume unlimited
                isUnlimited = true;
            }
            break;
        }
        default: {
            // Unknown cgroup version, assume unlimited
            isUnlimited = true;
            break;
        }
    }
    if (isUnlimited) {
        return {};
    }
    return result;
}

}  // namespace mongo::cgroup_util