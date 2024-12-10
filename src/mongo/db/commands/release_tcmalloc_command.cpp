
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

#include "mongo/db/commands.h"
#include "mongo/db/operation_context.h"
#include "mongo/base/init.h"  
#include "mongo/bson/util/bson_extract.h"
#include "mongo/db/service_context.h"
#include "mongo/db/auth/authorization_session.h"
#include "mongo/db/auth/privilege.h"
#include "mongo/db/audit.h"
#include "mongo/db/commands/oplog_application_checks.h"
#include "mongo/db/repl/apply_ops.h"
#include "mongo/db/repl/repl_client_info.h"
#include "mongo/db/catalog/collection_catalog.h"
#include "mongo/db/catalog/document_validation.h"
#include "mongo/db/s/operation_sharding_state.h"
#include "mongo/db/client.h"
#include "mongo/util/scopeguard.h"

#include <string>
using std::string;
using std::stringstream;

#if defined(MONGO_HAVE_GPERFTOOLS_TCMALLOC)
#include <gperftools/malloc_extension.h>
#endif


namespace mongo {

class ReleaseTcmallocCmd : public ErrmsgCommandDeprecated {
public:

    ReleaseTcmallocCmd() : ErrmsgCommandDeprecated("releaseTcmalloc"){}


    bool supportsWriteConcern(const BSONObj& cmd) const override {
        return false;
    }

    AllowedOnSecondary secondaryAllowed(ServiceContext*) const override {
        return AllowedOnSecondary::kAlways;
    }

    bool adminOnly() const override {
        return true;
    }

    Status checkAuthForCommand(Client* client,
                               const std::string& dbname,
                               const BSONObj& cmdObj) const override{
        AuthorizationSession* authzSession = AuthorizationSession::get(client);
        if (authzSession->isAuthorizedForActionsOnResource(ResourcePattern::forClusterResource(),
                                                           ActionType::releaseTcmalloc)) {
            return Status::OK();
        }
        return Status(ErrorCodes::Unauthorized, "Unauthorized");
    }

    std::string help() const override {
        return "adminCommand({releaseTcmalloc : 1})";
    }

    virtual bool errmsgRun(OperationContext* opCtx,
             const std::string& db,
             const BSONObj& cmdObj,
             string& errmsg,
             BSONObjBuilder& result) final {

#if defined(MONGO_HAVE_GPERFTOOLS_TCMALLOC)

    repl::ReplicationCoordinator* replCoord = repl::ReplicationCoordinator::get(opCtx);
    if(replCoord->getMemberState().primary() && !cmdObj["force"].trueValue()){
        errmsg = 
            "will not run releaseTcmalloc on an active replica set primary."
            " use force:true to force.";
        return false;
    }
    size_t page_free_bytes_before = 0;
    size_t page_free_bytes_after = 0;

    MallocExtension::instance()->GetNumericProperty("tcmalloc.pageheap_free_bytes",&page_free_bytes_before);

    result.appendNumber("pageheap_free_bytes before ",static_cast<long long>(page_free_bytes_before));

    MallocExtension::instance()->ReleaseFreeMemory();

    MallocExtension::instance()->GetNumericProperty("tcmalloc.pageheap_free_bytes",&page_free_bytes_after);
    result.appendNumber("pageheap_free_bytes after ",static_cast<long long>(page_free_bytes_after));
    result.appendNumber("pageheap_free_bytes released ",static_cast<long long>(page_free_bytes_before-page_free_bytes_after));
    return true;
#else
    errmsg = "Tcmalloc is not deployed.";
    return false;
#endif
    }
};
static ReleaseTcmallocCmd releaseTcmallocCmd;
}
