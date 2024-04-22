let testFunc = function (db) {
    "use strict";

    var adminDB = db.getSiblingDB('admin');
    adminDB.auth('admin', 'admin');
    adminDB.runCommand({ setParameter: 1, 'auditAuthorizationSuccess': true });

    var testDBName = 'audit_363_364_createUser';
    var testDB = db.getSiblingDB(testDBName);
    assert.commandWorked(testDB.dropDatabase());


    const beforeCmd = Date.now();
    var userObj = { user: 'john', pwd: 'john', roles: [{ role: 'userAdmin', db: testDBName }] };
    testDB.createUser(userObj);

    var updateObj = { roles: [{ role: 'userAdmin', db: testDBName }, { role: 'dbAdmin', db: testDBName }] }
    testDB.updateUser(userObj.user, updateObj);


    var updateRole = ['userAdmin'];
    testDB.grantRolesToUser(userObj.user, updateRole);

    testDB.revokeRolesFromUser(userObj.user, updateRole);

    testDB.dropUser(userObj.user);

    const beforeLoad = Date.now();
    var auditColl = getAllAuditEvents(db);

    assert.eq(1, auditColl.count({
        atype: "createUser",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.db': testDBName,
        'param.user': userObj.user,
        'param.roles': { $elemMatch: userObj.roles[0] },
        result: 0,
    }), "FAILED, audit log: " + tojson(auditColl.find().toArray()));

    assert.eq(1, auditColl.count({
        atype: "updateUser",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.db': testDBName,
        'param.user': userObj.user,
        'param.roles': { $elemMatch: updateObj.roles[0] },
        'param.roles': { $elemMatch: updateObj.roles[1] },
        result: 0,
    }), "FAILED, audit log: " + tojson(auditColl.find().toArray()));

    assert.eq(1, auditColl.count({
        atype: "dropUser",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.db': testDBName,
        'param.user': userObj.user,
        result: 0,
    }), "FAILED, audit log: " + tojson(auditColl.find().toArray()));

    assert.eq(1, auditColl.count({
        atype: "grantRolesToUser",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.db': testDBName,
        'param.user': userObj.user,
        result: 0,
    }), "FAILED, audit log: " + tojson(auditColl.find().toArray()));

    assert.eq(1, auditColl.count({
        atype: "revokeRolesFromUser",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.db': testDBName,
        'param.user': userObj.user,
        //'param.roles': updateObj.roles,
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