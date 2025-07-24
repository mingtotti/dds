/**
 *    Copyright (C) 2024-present SequoiaDB Ltd.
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

#include <atomic>
#include <cstring>
#include <filesystem>
#include <libcgroup.h>
#include <mutex>

#include "mongo/platform/atomic_word.h"
#include "mongo/platform/mutex.h"
#include "mongo/platform/process_id.h"
#include "mongo/util/cgroup_util.h"
#include <sstream>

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
        _reset();
    }

    cg_version_t getVersion() {
        return _version;
    }

    cgroup_controller* getController() {
        return _controller;
    }

protected:
    void _reset() {
        _controller = nullptr;
        if (_pidPath) {
            free(_pidPath);
            _pidPath = nullptr;
        }
        if (_cgroupPath) {
            free(_cgroupPath);
            _cgroupPath = nullptr;
        }
        if (_ptr) {
            cgroup_free(&_ptr);
            _ptr = nullptr;
        }
        _version = cg_version_t::CGROUP_UNK;
    }

    bool _initVersion(const char* controllerName) {
        if (cgroup_get_controller_version(controllerName, &_version)) {
            return false;
        }
        return true;
    }

    bool _initControllerPath(const char* controllerName) {
        FILE* pidFD = NULL;
        bool isUnified = (_version == CGROUP_V2);

        pid_t pid = ProcessId::getCurrent().toNative();

        if (asprintf(&_pidPath, "/proc/%d/cgroup", pid) <= 0) {
            return false;
        }

        pidFD = fopen(_pidPath, "re");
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
                _cgroupPath = strdup(cgroupPath);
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
                    if (strncmp(controllerName, token, strlen(controllerName) + 1) == 0) {
                        _cgroupPath = strdup(cgroupPath);
                        break;
                    }
                    token = strtok_r(NULL, ",", &savedptr);
                }
            }
        }

        fclose(pidFD);
        if (!_cgroupPath) {
            return false;
        }
        return true;
    }

    bool _initCGroup() {
        _ptr = cgroup_new_cgroup(_cgroupPath);
        if (!_ptr) {
            return false;
        }
        if (cgroup_get_cgroup(_ptr)) {
            return false;
        }
        return true;
    }

private:
    char* _pidPath = nullptr;
    char* _cgroupPath = nullptr;
    cgroup* _ptr = nullptr;
    cg_version_t _version = cg_version_t::CGROUP_UNK;
    cgroup_controller* _controller = nullptr;
};

}  // namespace

void initCGroup() {
    static bool s_isCGroupInited = false;
    if (!s_isCGroupInited) {
        cgroup_init();
        s_isCGroupInited = true;
    }
}

boost::optional<double> getCPUQuotaInCore() {
    CGroupGuard guard("cpu");
    cg_version_t version = guard.getVersion();
    cgroup_controller* controller = guard.getController();
    if (!controller) {
        return boost::none;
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
        return boost::none;
    }
    return result;
}

boost::optional<std::int64_t> getMemoryLimitInBytes() {
    CGroupGuard guard("memory");
    cg_version_t version = guard.getVersion();
    cgroup_controller* controller = guard.getController();
    if (!controller) {
        return boost::none;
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
        return boost::none;
    }
    return result;
}

boost::optional<double> getCPUSoftQuotaInCore() {
    return boost::none;
}

boost::optional<std::int64_t> getMemorySoftLimitInBytes() {
    CGroupGuard guard("memory");
    cg_version_t version = guard.getVersion();
    cgroup_controller* controller = guard.getController();
    if (!controller) {
        return boost::none;
    }

    std::int64_t result = 0;
    bool isUnlimited = false;
    switch (version) {
        case CGROUP_V1: {
            if (cgroup_get_value_int64(controller, "memory.soft_limit_in_bytes", &result)) {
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
            if (cgroup_get_value_int64(controller, "memory.high", &result)) {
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
        return boost::none;
    }
    return result;
}

boost::optional<std::tuple<std::int64_t, std::int64_t>> getIOLimitsInBytes() {
    CGroupGuard guard("io");
    cg_version_t version = guard.getVersion();
    cgroup_controller* controller = guard.getController();
    if (!controller) {
        return boost::none;
    }
    if (version < CGROUP_V2) {
        return boost::none;
    }
    char* str = nullptr;
    if (cgroup_get_value_string(controller, "io.max", &str)) {
        // Failed to get value, assume unlimited
        return boost::none;
    }
    std::string res(str);
    free(str);
    std::int64_t readMax = -1;
    std::int64_t writeMax = -1;
    bool foundReadMax = false;
    bool foundWriteMax = false;
    std::string line;
    {
        std::istringstream iss(res);
        if (!std::getline(iss, line)) {
            return boost::none;
        }
    }
    std::istringstream iss2(line);
    if (iss2.eof()) {
        return boost::none;
    }
    std::string device;
    if (!(iss2 >> device)) {
        return boost::none;
    }
    std::string token;
    while (iss2 >> token) {
        size_t pos = token.find('=');
        if (pos != std::string::npos) {
            std::string key = token.substr(0, pos);
            std::string value = token.substr(pos + 1);
            if (key == "rbps") {
                if (value == "max") {
                    readMax = -1;
                } else {
                    readMax = std::stoll(value);
                }
                foundReadMax = true;
            } else if (key == "wbps") {
                if (value == "max") {
                    writeMax = -1;
                } else {
                    writeMax = std::stoll(value);
                }
                foundWriteMax = true;
            }
        }
        if (foundReadMax && foundWriteMax) {
            break;
        }
    }

    return {std::make_tuple(readMax, writeMax)};
}

}  // namespace mongo::cgroup_util