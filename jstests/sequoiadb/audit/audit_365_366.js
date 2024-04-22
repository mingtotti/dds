let testFunc = function (db) {
    "use strict";

    var adminDB = db.getSiblingDB('admin');
    adminDB.auth('admin', 'admin');
    adminDB.runCommand({ setParameter: 1, 'auditAuthorizationSuccess': true });

    var testDBName = 'audit_365_366_modifyRole';
    var testDB = db.getSiblingDB(testDBName);
    assert.commandWorked(testDB.dropDatabase());

    testDB.createCollection('foo');

    const beforeCmd = Date.now();
    var roleName = 'role_365_366';
    var roleObj = { role: roleName, privileges: [], roles: [] };
    testDB.createRole(roleObj);

    var updateObj = { privileges: [{ resource: { db: testDBName, collection: '' }, actions: ['find'] }], roles: [] };
    testDB.updateRole(roleName, updateObj);

    var updateObj = [{ resource: { db: testDBName, collection: '' }, actions: ['insert'] }];
    testDB.grantPrivilegesToRole(roleName, updateObj);

    testDB.revokePrivilegesFromRole(roleName, updateObj);

    var updateObj = ["read"];
    testDB.grantRolesToRole(roleName, updateObj);

    testDB.revokeRolesFromRole(roleName, updateObj);

    testDB.dropRole(roleName);

    const beforeLoad = Date.now();
    var auditColl = getAllAuditEvents(db);

    assert.eq(1, auditColl.count({
        atype: "createRole",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.db': testDBName,
        'param.role': roleName,
        result: 0,
    }), "FAILED, audit log: " + tojson(auditColl.find().toArray()));

    assert.eq(1, auditColl.count({
        atype: "updateRole",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.db': testDBName,
        'param.role': roleName,
        result: 0,
    }), "FAILED, audit log: " + tojson(auditColl.find().toArray()));

    assert.eq(1, auditColl.count({
        atype: "dropRole",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.db': testDBName,
        'param.role': roleName,
        result: 0,
    }), "FAILED, audit log: " + tojson(auditColl.find().toArray()));

    assert.eq(1, auditColl.count({
        atype: "grantPrivilegesToRole",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.db': testDBName,
        'param.role': roleName,
        result: 0,
    }), "FAILED, audit log: " + tojson(auditColl.find().toArray()));

    assert.eq(1, auditColl.count({
        atype: "revokePrivilegesFromRole",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.db': testDBName,
        'param.role': roleName,
        result: 0,
    }), "FAILED, audit log: " + tojson(auditColl.find().toArray()));

    assert.eq(1, auditColl.count({
        atype: "grantRolesToRole",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.db': testDBName,
        'param.role': roleName,
        result: 0,
    }), "FAILED, audit log: " + tojson(auditColl.find().toArray()));

    assert.eq(1, auditColl.count({
        atype: "revokeRolesFromRole",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.db': testDBName,
        'param.role': roleName,
        result: 0,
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