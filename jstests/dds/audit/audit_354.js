let testFunc = function (db) {
    "use strict";

    createAdminUserForAudit(db);
    var adminDB = db.getSiblingDB('admin');
    adminDB.auth('admin', 'admin');

    var testDBName = 'audit_354_authenticate';
    var testDB = db.getSiblingDB(testDBName);
    assert.commandWorked(testDB.dropDatabase());


    var userObj = { user: 'john', pwd: 'john', roles: [{ role: 'dbAdmin', db: testDBName }] };
    testDB.createUser(userObj);
    adminDB.logout();

    let beforeCmd = Date.now();
    // Test authentication failure
    assert(!testDB.auth(userObj.user, 'nope'), "incorrectly able to auth as john (pwd nope)");
    // Test authentication success
    assert(testDB.auth(userObj.user, userObj.pwd), "could not auth as john (pwd john)");
    testDB.logout();

    let beforeLoad = Date.now();
    var auditColl = getAllAuditEvents(db,true);
    assert.eq(1, auditColl.count({
        atype: 'authenticate',
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.user': 'john',
        'param.mechanism': 'SCRAM-SHA-256',
        'param.db': testDBName,
        result: 0,
    }), "FAILED, audit log: " + tojson(auditColl.find().toArray()));

    // ErrorCodes::AuthenticationFailed in src/mongo/base/error_codes.err
    var authenticationFailureCode = 18;

    assert.eq(1, auditColl.count({
        atype: 'authenticate',
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.user': 'john',
        'param.mechanism': 'SCRAM-SHA-256',
        'param.db': testDBName,
        result: authenticationFailureCode,
    }), "FAILED, audit log: " + tojson(auditColl.find().toArray()));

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