/***************************************** 
@description : DDS-613:修改rateLimit
@author      : chenzejia
@create_time : 2023/11/30
@lastModify_time : 
******************************************/
(function () {
    'use strict';

    var conn = MongoRunner.runMongod({});
    var db = conn.getDB('test');

    // set rateLimit by profile command
    {
        var res = db.runCommand({ profile: 0, ratelimit: 100 });
        assert.commandWorked(res, "'profile' command failed to set profiling options");
        assert.eq(res.was, 0);
        assert.eq(res.slowms, 100);
        assert.eq(res.ratelimit, 1);
    }
    // get current rateLimit
    {
        res = db.getSiblingDB('admin').runCommand({ getParameter: 1, "profilingRateLimit": 1 });
        assert.commandWorked(res, "getParameter failed to get profilingRateLimit");
        assert.eq(res.profilingRateLimit, 100);
        res = db.getProfilingStatus();
        assert.eq(res.ratelimit, 100);
    }
    // set rateLimit by setParameter command
    {
        res = db.getSiblingDB('admin').runCommand({ setParameter: 1, "profilingRateLimit": 50 });
        assert.commandWorked(res, "setParameter failed to set profilingRateLimit");
    }
    // get current rateLimit
    {
        res = db.getSiblingDB('admin').runCommand({ getParameter: 1, "profilingRateLimit": 1 });
        assert.commandWorked(res, "getParameter failed to get profilingRateLimit");
        assert.eq(res.profilingRateLimit, 50);
        res = db.getProfilingStatus();
        assert.eq(res.ratelimit, 50);
    }
    // set rateLimit out of range
    {
        // setParameter
        res = db.getSiblingDB('admin').runCommand({ setParameter: 1, "profilingRateLimit": 1001 });
        assert.commandFailed(res, "setParameter succefully set profilingRateLimit when it should not");
        assert.eq(res.errmsg, "Bad value for profilingRateLimit: 1001.  Supported range is 0-1000")
        res = db.getSiblingDB('admin').runCommand({ setParameter: 1, "profilingRateLimit": -1 });
        assert.commandFailed(res, "setParameter succefully set profilingRateLimit when it should not");
        assert.eq(res.errmsg, "Bad value for profilingRateLimit: -1.  Supported range is 0-1000")
        // profile
        res = db.runCommand({ profile: 0, ratelimit: 1001 });
        assert.commandFailed(res, "'profile' command succefully set profilingRateLimit when it should not");
        assert.eq(res.errmsg, "ratelimit must be between 0 and 1000 inclusive")
        res = db.runCommand({ profile: 0, ratelimit: -1 });
        assert.commandFailed(res, "'profile' command succefully set profilingRateLimit when it should not");
        assert.eq(res.errmsg, "ratelimit must be between 0 and 1000 inclusive")
    }
    MongoRunner.stopMongod(conn);
})();