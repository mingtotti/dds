let testFunc = function (db) {
    "use strict";

    createAdminUserForAudit(db);
    var adminDB = db.getSiblingDB('admin');
    adminDB.auth('admin', 'admin');

    var testDBName = 'audit_355_insert';
    var testDB = db.getSiblingDB(testDBName);
    assert.commandWorked(testDB.dropDatabase());

    adminDB.runCommand({ setParameter: 1, 'auditAuthorizationSuccess': true });
    const beforeCmd = Date.now();

    var docs = [];
    for (var i = 0; i < 100; i++) {
        testDB.foo.insert({ 'a': i });
        docs.push({ "a": i });
    }
    for (var i = 0; i < 100; i++) {
        testDB.foo.insertMany(docs);
    }

    adminDB.logout();

    const beforeLoad = Date.now();
    var auditColl = getAllAuditEvents(db,true);

    var selectOption = {
        atype: "authCheck",
        ts: withinInterval(beforeCmd, beforeLoad),
        users: { $elemMatch: { user: 'admin', db: 'admin' } },
        'param.ns': testDBName + '.' + 'foo',
        'param.command': 'insert',
        result: 0, // <-- Authorization successful
    };
    assert.eq(200, auditColl.count(selectOption), "insert audit log error ");

    var selectOption = {
        atype: "insertOperation",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.ns': testDBName + '.' + 'foo',
        result: 0, // <-- insert successful
    };
    assert.eq(10100, auditColl.count(selectOption), "insert operator log error");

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