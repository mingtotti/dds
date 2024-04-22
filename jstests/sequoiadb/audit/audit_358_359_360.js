let testFunc = function (db) {
    "use strict";

    var testDBName = 'audit_358_createDatabase';
    var testDB = db.getSiblingDB(testDBName);
    assert.commandWorked(testDB.dropDatabase());

    var adminDB = db.getSiblingDB('admin');
    adminDB.auth('admin', 'admin');

    adminDB.runCommand({ setParameter: 1, 'auditAuthorizationSuccess': true });

    var collectionName = 'audit_cl_395';
    var collectionName2 = 'audit_cl_395_new';
    var viewName = 'audit_view_360';
    const beforeCmd = Date.now();

    assert.commandWorked(testDB.createCollection(collectionName));
    assert.commandWorked(testDB.getCollection(collectionName).renameCollection(collectionName2));

    var docs = [];
    for (var i = 0; i < 10; i++) {
        docs.push({ "a": i });
    }
    testDB.collectionName2.insertMany(docs);
    testDB.createView(viewName, collectionName2, [{ $match: { a: { $gt: 5 } } }]);
    testDB.viewName.drop();

    assert(testDB.getCollection(collectionName2).drop());
    assert.commandWorked(testDB.dropDatabase());

    const beforeLoad = Date.now();
    var auditColl = getAllAuditEvents(db);
    assert.eq(1, auditColl.count({
        atype: "createDatabase",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.ns': testDBName,
        result: 0,
    }), "FAILED, audit log: " + tojson(auditColl.find().toArray()));

    assert.eq(1, auditColl.count({
        atype: "dropDatabase",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.ns': testDBName,
        result: 0,
    }), "FAILED, audit log: " + tojson(auditColl.find().toArray()));

    assert.eq(1, auditColl.count({
        atype: "createCollection",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.ns': testDBName + '.' + collectionName,
        result: 0,
    }), "FAILED, audit log: " + tojson(auditColl.find().toArray()));

    assert.eq(1, auditColl.count({
        atype: "renameCollection",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.old': testDBName + '.' + collectionName,
        'param.new': testDBName + '.' + collectionName2,
        result: 0,
    }), "FAILED, audit log: " + tojson(auditColl.find().toArray()));

    assert.eq(1, auditColl.count({
        atype: "dropCollection",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.ns': testDBName + '.' + collectionName2,
        result: 0,
    }), "FAILED, audit log: " + tojson(auditColl.find().toArray()));

    assert.eq(1, auditColl.count({
        atype: "createView",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.ns': testDBName + '.' + viewName,
        'param.viewOn': testDBName + '.' + collectionName2,
        result: 0,
    }), "FAILED, audit log: " + tojson(auditColl.find().toArray()));

    assert.eq(1, auditColl.count({
        atype: "dropView",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.ns': testDBName + '.' + viewName,
        'param.viewOn': testDBName + '.' + collectionName2,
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