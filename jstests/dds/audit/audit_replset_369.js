let testFunc = function (replTest) {
    "use strict";
    load('jstests/replsets/rslib.js');

    var testDBName = 'audit_369_reconfig';
    var db = replTest.getPrimary().getDB(testDBName);

    var oldConfig = assert.commandWorked(db.adminCommand({ replSetGetConfig: 1 })).config;
    var newConfig = assert.commandWorked(db.adminCommand({ replSetGetConfig: 1 })).config;
    newConfig.settings.heartbeatTimeoutSecs = 15;

    const beforeCmd = Date.now();
    reconfig(replTest, newConfig);
    sleep(5000);

    const beforeLoad = Date.now();
    var auditColl = getAllAuditEvents(db);

    assert.eq(1, auditColl.count({
        atype: "replSetReconfig",
        ts: withinInterval(beforeCmd, beforeLoad),
        // old version is not set, so we do not query for it here
        'param.old._id': oldConfig._id,
        'param.old.settings.heartbeatTimeoutSecs': oldConfig.settings.heartbeatTimeoutSecs,
        'param.new._id': newConfig._id,
        'param.new.settings.heartbeatTimeoutSecs': newConfig.settings.heartbeatTimeoutSecs,
        result: 0,
    }), "FAILED, audit log: " + tojson(auditColl.find({atype: "replSetReconfig"}).toArray()));

    cleanUp(db);
};

// replica set mode test
(function () {
    var conn = auditTestReplicaSet();
    testFunc(conn);

    conn.stopSet();
}());