let testFunc = function (db) {
    "use strict";

    createAdminUserForAudit(db);
    var adminDB = db.getSiblingDB('admin');
    adminDB.auth('admin', 'admin');

    var testDBName = 'audit_356_update';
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
        testDB.foo.updateMany({ 'a': i }, { $set: { 'bar': 0 } });
    }
    for (var i = 0; i < 3; i++) {
        testDB.foo.updateMany({ 'a': { $lt: i * 10 } }, { $set: { 'bar': i } });
    }
    adminDB.logout();


    // Verify that audit event was update.
    const beforeLoad = Date.now();
    var auditColl = getAllAuditEvents(db,true);

    var selectOption = {
        atype: "authCheck",
        ts: withinInterval(beforeCmd, beforeLoad),
        users: { $elemMatch: { user: 'admin', db: 'admin' } },
        'param.ns': testDBName + '.' + 'foo',
        'param.command': 'update',
        result: 0, // <-- Authorization successful
    };
    assert.eq(13, auditColl.count(selectOption), "FAILED, audit log update authcheck is not equal");

    var selectOption = {
        atype: "updateOperation",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.ns': testDBName + '.' + 'foo',
        result: 0, // <-- update successful
    };
    assert.eq(4000, auditColl.count(selectOption), "FAILED, audit log update count is not equal ");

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