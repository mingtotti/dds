(function () {
    "use strict";
    load('jstests/sequoiadb/audit/_audit_commlib.js');

    var port = allocatePorts(1);
    var dbpath = getDBPath();
    var auditPath = dbpath + '/auditLog_standalone.json';
    var startServer = function (extraParams) {
        var params = Object.merge({
            auditDestination: 'file',
            auditPath: auditPath,
            auditFormat: 'JSON'
        }, extraParams);
        conn = MongoRunner.runMongod(
            Object.merge({ port: port, }, params));
        return conn;
    }
    var stopServer = function (conn) {
        MongoRunner.stopMongod(conn);
    }
    var restartServer = function (conn) {
        stopServer(conn);
        return startServer({ noCleanData: true });
    }
    // start/shutdown
    var conn = startServer();
    const beforeCmd = Date.now();
    conn = restartServer(conn);

    const beforeLoad = Date.now();
    var auditColl = getAllAuditEvents(conn.getDB('admin'));

    assert.eq(1, auditColl.count({
        atype: "shutdown",
        ts: withinInterval(beforeCmd, beforeLoad),
        result: 0,
    }), "FAILED, audit log: " + tojson(auditColl.find().toArray()));

    assert.eq(1, auditColl.count({
        atype: "logout",
        ts: withinInterval(beforeCmd, beforeLoad),
        result: 0,
    }), "FAILED, audit log: " + tojson(auditColl.find().toArray()));

    assert.eq(1, auditColl.count({
        atype: "startupOptions",
        ts: withinInterval(beforeCmd, beforeLoad),
        result: 0,
    }), "FAILED, audit log: " + tojson(auditColl.find().toArray()));

    stopServer(conn);
}());
