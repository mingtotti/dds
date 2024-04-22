let testFunc = function (db) {
    "use strict";

    var testDBName = 'audit_370_shardOp';
    var testDB = db.getSiblingDB(testDBName);
    assert.commandWorked(testDB.dropDatabase());

    const beforeCmd = Date.now();
    let shardname = "testreplset";

    const replTest = new ReplSetTest({ name: shardname, nodes: 1 });
    replTest.startSet({ shardsvr: "" });
    replTest.initiate();
    let connstr = replTest.getURL();
    print("@@@@@@@@@@connstr: " + connstr);
    assert.commandWorked(testDB.adminCommand({ addShard: connstr, name: shardname }));

    assert.commandWorked(testDB.adminCommand({ enableSharding: testDBName }));
    assert.commandWorked(testDB.dropDatabase());
    let cmdcnt = 0;
    var removeRet;
    do {
        ++cmdcnt;
        removeRet = testDB.adminCommand({ removeShard: shardname });
        assert.commandWorked(removeRet);
        sleep(1000);
        assert(cmdcnt < 30, "removeShard failed");
    } while (removeRet.state != 'completed');
    replTest.stopSet();

    const beforeLoad = Date.now();
    var auditColl = getAllAuditEvents(db);

    var select = {
        atype: "addShard",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.connectionString': connstr,
        result: 0,
    };
    assert.eq(2, auditColl.count(select), "FAILED, audit log: " + tojson(auditColl.find(select).toArray()));

    var select = {
        atype: "enableSharding",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.ns': testDBName,
        result: 0,
    };
    assert.eq(1, auditColl.count(select), "FAILED, audit log: " + tojson(auditColl.find(select).toArray()));

    var select = {
        atype: "removeShard",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.shard': shardname,
        result: 0,
    }
    assert.eq(cmdcnt, auditColl.count(select), "FAILED, audit log: " + tojson(auditColl.find(select).toArray()));

    cleanUp(db);
};

(function () {
    var conn = auditTestShardedCluster();
    testFunc(conn.s0.getDB('test'));

    conn.stop();
}());