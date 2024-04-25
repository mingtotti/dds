/***************************************** 
@description : DDS-614:存在与rateLimit冲突的值，修改rateLimit
@author      : chenzejia
@create_time : 2023/11/30
@lastModify_time : 
******************************************/
(function () {
    'use strict';

    var conn = MongoRunner.runMongod({ slowOpSampleRate: 0.7 });
    var db = conn.getDB('test');
    {
        var res = db.runCommand({ profile: 0, ratelimit: 100 });
        assert.commandFailed(res, "set both sampleRate and ratelimit to non-default values should fail");
        assert.eq(res.errmsg, "cannot set both sampleRate/filter and ratelimit to non-default values");
    }
    MongoRunner.stopMongod(conn);

    // SDBDDS-117 Native bug, not handling
    // conn = MongoRunner.runMongod({ profileFilter: "{op:'insert'}" });
    // db = conn.getDB('test');
    // {
    //     var res = db.runCommand({ profile: 0, ratelimit: 100 });
    //     assert.commandFailed(res, "set both filter and ratelimit to non-default values should fail");
    //     assert.eq(res.errmsg, "cannot set both sampleRate/filter and ratelimit to non-default values");
    // }
    //MongoRunner.stopMongod(conn);
})();