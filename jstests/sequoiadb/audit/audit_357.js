let testFunc = function (db) {
    "use strict";

    createAdminUserForAudit(db);
    var adminDB = db.getSiblingDB('admin');
    adminDB.auth('admin', 'admin');

    var testDBName = 'audit_357_remove';
    var testDB = db.getSiblingDB(testDBName);
    assert.commandWorked(testDB.dropDatabase());

    adminDB.runCommand({ setParameter: 1, 'auditAuthorizationSuccess': true });
    // Admin should be allowed to perform the operation.
    // NOTE: We expect NOT to see an audit event
    // when an 'admin' user performs this operation.
    var docs = [];
    for (var i = 0; i < 100; i++) {
        docs.push({ "a": i });
    }
    for (var i = 0; i < 100; i++) {
        testDB.foo.insertMany(docs);
    }

    const beforeCmd = Date.now();
    for (var i = 0; i < 10; i++) {
        testDB.foo.remove({ 'a': i });
    }
    for (var i = 0; i < 5; i++) {
        testDB.foo.remove({ 'a': { $lt: i * 10 } });
    }
    adminDB.logout();


    // Verify that audit event was remove.
    const beforeLoad = Date.now();
    var auditColl = getAllAuditEvents(db,true);

    // Audit check event
    var selectOption = {
        atype: "authCheck",
        ts: withinInterval(beforeCmd, beforeLoad),
        users: { $elemMatch: { user: 'admin', db: 'admin' } },
        'param.ns': testDBName + '.' + 'foo',
        'param.command': 'delete',
        result: 0, // <-- Authorization successful
    };
    assert.eq(15, auditColl.count(selectOption), "FAILED, audit log delete authcheck is not equal");

    var selectOption = {
        atype: "removeOperation",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.ns': testDBName + '.' + 'foo',
        result: 0, // <-- remove successful
    };
    assert.eq(4000, auditColl.count(selectOption), "FAILED, audit log delete count is not equal ");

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