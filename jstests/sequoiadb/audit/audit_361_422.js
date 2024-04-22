let testFunc = function (db) {
    "use strict";

    var testDBName = 'audit_361_422_createIndex';
    var collectionName = 'audit_cl_361';
    var testDB = db.getSiblingDB(testDBName);
    assert.commandWorked(testDB.dropDatabase());

    // insert some data to index
    var testCL = testDB.getCollection(collectionName);
    var n = 100;
    for (var i = 0; i < n; ++i) {
        assert.writeOK(testCL.insert({ a: i, b: n - i, t: 'lotsofdummydata' }));
    }

    const beforeCmd = Date.now();
    var indexName = 'idx_a';
    assert.commandWorked(testCL.createIndex({ a: 1 }, { name: indexName }));
    assert.commandWorked(testCL.dropIndex(indexName));

    var msg = "it's a trap!"
    assert.commandWorked(testDB.runCommand({ logApplicationMessage: msg }));

    const beforeLoad = Date.now();
    var auditColl = getAllAuditEvents(db);

    // two records are logged with param.indexBuildState:
    // - IndexBuildStarted
    // - IndexBuildSucceeded
    assert.eq(2, auditColl.count({
        atype: "createIndex",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.ns': testDBName + '.' + collectionName,
        'param.indexName': indexName,
        result: 0,
    }), "FAILED, audit log: " + tojson(auditColl.find().toArray()));

    assert.eq(1, auditColl.count({
        atype: "dropIndex",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.ns': testDBName + '.' + collectionName,
        'param.indexName': indexName,
        result: 0,
    }), "FAILED, audit log: " + tojson(auditColl.find().toArray()));

    assert.eq(1, auditColl.count({
        atype: "applicationMessage",
        ts: withinInterval(beforeCmd, beforeLoad),
        'param.msg': msg,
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