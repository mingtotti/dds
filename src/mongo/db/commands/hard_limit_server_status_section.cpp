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

#include "mongo/db/commands/server_status.h"

#include <filesystem>
#include <libcgroup.h>

namespace mongo {
namespace {
class HardLimitServerStatusSection : public ServerStatusSection {
private:
    static constexpr StringData kUnlimited = "unlimited"_sd;

    class CgroupGuard {
    public:
        CgroupGuard() = default;
        CgroupGuard(cgroup* ptr) : _ptr(ptr) {}
        CgroupGuard(const CgroupGuard&) = delete;
        CgroupGuard& operator=(const CgroupGuard&) = delete;
        CgroupGuard(CgroupGuard&& o) {
            std::swap(_ptr, o._ptr);
        }
        CgroupGuard& operator=(CgroupGuard&& o) {
            std::swap(_ptr, o._ptr);
            return *this;
        }
        ~CgroupGuard() {
            cgroup_free(&_ptr);
        }

    private:
        cgroup* _ptr = nullptr;
    };

public:
    HardLimitServerStatusSection() : ServerStatusSection("hardLimit") {
        cgroup_init();
    }

    bool includeByDefault() const override {
        return true;
    }

    BSONObj generateSection(OperationContext* opCtx,
                            const BSONElement& configElement) const override {
        BSONObjBuilder builder;
        _appendCpu(builder);
        _appendMemory(builder);
        return builder.obj();
    }

private:
    int _getCurrentControllerPath(pid_t pid, const char* controller, char** current_path) const {
        FILE* pid_cgroup_fd = NULL;
        enum cg_version_t version;
        bool unified = false;
        char* path = NULL;
        int ret;

        ret = cgroup_get_controller_version(controller, &version);
        if (ret) {
            ret = ECGINVAL;
            goto cleanup_path;
        }
        unified = (version == CGROUP_V2);

        ret = asprintf(&path, "/proc/%d/cgroup", pid);
        if (ret <= 0) {
            return ret;
        }

        ret = ECGROUPNOTEXIST;
        pid_cgroup_fd = fopen(path, "re");
        if (!pid_cgroup_fd)
            goto cleanup_path;

        while (!feof(pid_cgroup_fd)) {
            char controllers[FILENAME_MAX];
            char cgroup_path[FILENAME_MAX + 1];
            char* savedptr;
            char* token;
            int num;

            /*
             * with unified mode, the /proc/pid/cgroup the output is
             * similar to that of cgroup legacy and hybrid modes:
             * hierarchy-ID:controller-list:cgroup-path
             *
             * the difference is that in cgroup v2:
             * - hierarchy-ID is always 0 (one hierarchy allowed)
             * - controller-list is empty
             */
            if (unified) {
                ret = fscanf(pid_cgroup_fd, "%d::%4096s\n", &num, cgroup_path);
                if (ret != 2) {
                    if (unified) {
                        ret = fscanf(pid_cgroup_fd, "%*[^\n]\n");
                        if (ret == 0)
                            continue;
                    }

                    ret = ECGOTHER;
                    goto done;
                }

                *current_path = strdup(cgroup_path);
                if (!*current_path) {
                    ret = ECGOTHER;
                    goto done;
                }
                ret = 0;
                goto done;
            }

            ret = fscanf(pid_cgroup_fd, "%d:%[^:]:%4096s\n", &num, controllers, cgroup_path);

            if (ret != 3) {
                ret = ECGOTHER;
                goto done;
            }

            token = strtok_r(controllers, ",", &savedptr);
            while (token) {
                if (strncmp(controller, token, strlen(controller) + 1) == 0) {
                    *current_path = strdup(cgroup_path);
                    if (!*current_path) {
                        ret = ECGOTHER;
                        goto done;
                    }
                    ret = 0;
                    goto done;
                }
                token = strtok_r(NULL, ",", &savedptr);
            }
        }

    done:
        fclose(pid_cgroup_fd);
    cleanup_path:
        free(path);

        return ret;
    }

    std::pair<CgroupGuard, cgroup_controller*> _getController(const char* name) const {
        cgroup* c = nullptr;
        cgroup_controller* controller = nullptr;
        char* path = nullptr;
        CgroupGuard cguard;
        if (_getCurrentControllerPath(ProcessId::getCurrent().toNative(), name, &path)) {
            controller = nullptr;
            goto done;
        }

        {
            c = cgroup_new_cgroup(path);
            if (!c) {
                goto done;
            }
            cguard = CgroupGuard(c);
            if (cgroup_get_cgroup(c)) {
                controller = nullptr;
                goto done;
            }
            controller = cgroup_get_controller(c, name);
        }

    done:
        if (path) {
            free(path);
        }
        return std::make_pair(std::move(cguard), controller);
    }

    void _appendCpu(BSONObjBuilder& builder) const {
        auto [cguard, controller] = _getController("cpu");
        if (!controller) {
            return;
        }

        cg_version_t version;
        if (cgroup_get_controller_version("cpu", &version)) {
            return;
        }

        switch (version) {
            case CGROUP_V1: {
                int64_t cfs_period_us = 0, cfs_quota_us = 0;
                if (cgroup_get_value_int64(controller, "cpu.cfs_period_us", &cfs_period_us)) {
                    return;
                }
                if (cgroup_get_value_int64(controller, "cpu.cfs_quota_us", &cfs_quota_us)) {
                    return;
                }
                if (cfs_quota_us == -1) {
                    builder.append("cpu", kUnlimited);
                } else {
                    builder.append("cpu", (double)cfs_quota_us / (double)cfs_period_us);
                }
                break;
            }
            case CGROUP_V2: {
                char* str = nullptr;
                if (cgroup_get_value_string(controller, "cpu.max", &str)) {
                    return;
                }
                std::istringstream iss(str);
                std::string quota, period;
                iss >> quota >> period;
                if (quota == "max") {
                    builder.append("cpu", kUnlimited);
                } else {
                    builder.append("cpu", std::stod(quota) / std::stod(period));
                }

                if (str) {
                    free(str);
                }
                break;
            }
            default:
                break;
        }
        return;
    }

    void _appendMemory(BSONObjBuilder& builder) const {
        auto [cguard, controller] = _getController("memory");
        if (!controller) {
            return;
        }

        cg_version_t version;
        if (cgroup_get_controller_version("memory", &version)) {
            return;
        }

        switch (version) {
            case CGROUP_V1: {
                int64_t bytes = 0;
                if (!cgroup_get_value_int64(controller, "memory.limit_in_bytes", &bytes)) {
                    static constexpr int64_t max_bytes_on_v1 = 9000000000000000000;
                    if (bytes >= max_bytes_on_v1) {
                        builder.append("memory", kUnlimited);
                    } else {
                        builder.append("memory", bytes);
                    }
                }
                break;
            }
            case CGROUP_V2: {
                int64_t bytes;
                int ret = cgroup_get_value_int64(controller, "memory.max", &bytes);
                if (ret == ECGINVAL) {
                    char* max = nullptr;
                    if (cgroup_get_value_string(controller, "memory.max", &max)) {
                        return;
                    }
                    if (strcmp(max, "max") == 0) {
                        builder.append("memory", kUnlimited);
                    } else {
                        builder.append("memory", max);
                    }
                    free(max);
                } else if (ret == 0) {
                    builder.append("memory", bytes);
                }
                break;
            }
            default:
                break;
        }
        return;
    }
} hardLimitServerStatusSection;
}  // namespace
}  // namespace mongo