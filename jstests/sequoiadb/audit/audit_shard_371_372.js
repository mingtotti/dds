let testFunc = function (db) {
    "use strict";

    var testDBName = 'audit_371_372_shardKey';
    var testCLName = 'audit_shardKey';
    var testDB = db.getSiblingDB(testDBName);
    assert.commandWorked(testDB.dropDatabase());

    const beforeCmd = Date.now();
    var testCL = testDB.getCollection(testCLName);
    assert.writeOK(testCL.insert({ a: 1, b: 2, t: 'dummydata' }));
    assert.commandWorked(testDB.adminCommand({ enableSharding: testDBName }));
    assert.commandWorked(testCL.createIndex({ a: 1}, { name: 'idx_a' }));
    assert.commandWorked(testDB.adminCommand({ shardCollection: testDBName + '.' + testCLName, key: { a: 1 } }));

    assert.commandWorked(testCL.createIndex({ a: 1, b: 1 }, { name: 'idx_ab' }));
    assert.commandWorked(testDB.adminCommand({ refineCollectionShardKey: testDBName + '.' + testCLName, key: { a: 1, b: 1 } }));

    const beforeLoad = Date.now();
    var auditColl = getAllAuditEvents(db);

    assert.eq(1, auditColl.count({
        atype: "shardCollection",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.ns': testDBName + '.' + testCLName,
        result: 0,
    }), "FAILED, audit log: " + tojson(auditColl.find().toArray()));

    assert.eq(1, auditColl.count({
        atype: "refineCollectionShardKey",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.ns': testDBName + '.' + testCLName,
        result: 0,
    }), "FAILED, audit log: ");

    cleanUp(db);
};

(function () {
    var conn = auditTestShardedCluster();
    testFunc(conn.s0.getDB('test'));

    conn.stop();
}());