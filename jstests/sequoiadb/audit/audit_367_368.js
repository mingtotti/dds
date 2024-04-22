let testFunc = function (db) {
    "use strict";

    var testDBName = 'audit_367_368_dropAllRoles_dropAllUsers';
    var testDB = db.getSiblingDB(testDBName);
    assert.commandWorked(testDB.dropDatabase());

    const beforeCmd = Date.now();

    testDB.dropAllRoles();
    testDB.dropAllUsers();

    const beforeLoad = Date.now();
    var auditColl = getAllAuditEvents(db);

    assert.eq(1, auditColl.count({
        atype: "dropAllRoles",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.db': testDBName,
        result: 0,
    }), "FAILED, dropAllRoles audit log error");

    assert.eq(1, auditColl.count({
        atype: "dropAllUsers",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.db': testDBName,
        result: 0,
    }), "FAILED, dropAllUsers audit log error");

    cleanUp(db);
};

// standalone mode test
(function () {
    var conn = auditTestStandalone();
    testFunc(conn.getDB('test'));

    MongoRunner.stopMongod(conn);
}());

// replica set mode test
(function () {
    var conn = auditTestReplicaSet();
    testFunc(conn.getPrimary().getDB('test'));

    conn.stopSet();
}());

// sharded cluster mode test
(function () {
    var conn = auditTestShardedCluster();
    testFunc(conn.s0.getDB('test'));

    conn.stop();
}());