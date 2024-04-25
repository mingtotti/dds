/***************************************** 
@description : DDS-609:部署实例配置rateLimit
               DDS-610:启动实例，指定rateLimit超范围
@author      : chenzejia
@create_time : 2023/11/30
@lastModify_time : 
******************************************/
(function () {
    'use strict';

    // set rateLimit 100 on the command line
    var conn = MongoRunner.runMongod({ rateLimit: 100 });
    var db = conn.getDB('test');

    // compare reported rateLimit with the value set on the command line
    {
        var ps = db.getProfilingStatus();
        assert.eq(ps.was, 0);
        assert.eq(ps.slowms, 100);
        assert.eq(ps.ratelimit, 100);
    }
    MongoRunner.stopMongod(conn);

    // test rateLimit boundary
    conn = MongoRunner.runMongod({ rateLimit: 0 });
    db = conn.getDB('test');
    {
        var ps = db.getProfilingStatus();
        assert.eq(ps.was, 0);
        assert.eq(ps.slowms, 100);
        assert.eq(ps.ratelimit, 1);
    }
    MongoRunner.stopMongod(conn);
    conn = MongoRunner.runMongod({ rateLimit: 1000 });
    db = conn.getDB('test');
    {
        var ps = db.getProfilingStatus();
        assert.eq(ps.was, 0);
        assert.eq(ps.slowms, 100);
        assert.eq(ps.ratelimit, 1000);
    }
    MongoRunner.stopMongod(conn);


    clearRawMongoProgramOutput();
    assert.throws(() => MongoRunner.runMongod({ rateLimit: -1 }));
    assert(rawMongoProgramOutput().includes(
        "operationProfiling.rateLimit must be greater than or equal to 0"));

    clearRawMongoProgramOutput();
    assert.throws(() => MongoRunner.runMongod({ rateLimit: 1001 }));
    assert(rawMongoProgramOutput().includes(
        "operationProfiling.rateLimit must be less than or equal to 1000"));

})();
