/***************************************** 
@description : DDS-615:实例已设置rateLimit，修改其他冲突值
@author      : chenzejia
@create_time : 2023/11/30
@lastModify_time : 
******************************************/
(function () {
    'use strict';

    var conn = MongoRunner.runMongod({ rateLimit: 100 });
    var db = conn.getDB('test');
    {
        var res = db.runCommand({ profile: 0, sampleRate: 0.7 });
        assert.commandFailed(res, "set both sampleRate and ratelimit to non-default values should fail");
        assert.eq(res.errmsg, "cannot set both sampleRate/filter and ratelimit to non-default values");
        var res = db.runCommand({ profile: 0, filter: { op: 'insert' } });
        assert.commandFailed(res, "set both filter and ratelimit to non-default values should fail");
        assert.eq(res.errmsg, "cannot set both sampleRate/filter and ratelimit to non-default values");
    }
    MongoRunner.stopMongod(conn);
})();