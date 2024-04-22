var getDBPath = function () {
    return MongoRunner.dataDir !== undefined ?
        MongoRunner.dataDir : '/data/db';
}

var auditTestStandalone = function () {
    var dbpath = getDBPath();
    var auditPath = dbpath + '/auditLog_standalone.json';
        removeFile(auditPath);
    var port = allocatePorts(1);

    var params = {
        auditDestination: 'file',
        auditPath: auditPath,
        auditFormat: 'JSON',
        auditFilter: '{ "param.ns": { $ne: "auditLog.auditEvents"}}'
    };
    var conn = MongoRunner.runMongod(
        Object.merge({
            port: port,
            dbpath: dbpath,
        }, params)
    );
    return conn;
}

var auditTestReplicaSet = function () {
    var dbpath = getDBPath();
    var auditPath1 = dbpath + '/auditLog_repl1.json';
    var auditPath2 = dbpath + '/auditLog_repl2.json';
    removeFile(auditPath1);
    removeFile(auditPath2);

    var replTest = new ReplSetTest({
        name: 'auditTestReplSet', cleanData: true, nodes: [
            {
                auditPath: auditPath1,
                auditDestination: 'file',
                auditFormat: 'JSON',
                auditFilter: '{ "param.ns": { $ne: "auditLog.auditEvents"}}'
            },
            {
                auditPath: auditPath2,
                auditDestination: 'file',
                auditFormat: 'JSON',
                auditFilter: '{ "param.ns": { $ne: "auditLog.auditEvents"}}'
            },
        ]
    });
    replTest.startSet();
    var config = {
        _id: 'auditTestReplSet',
        members: [
            { _id: 0, host: getHostName() + ":" + replTest.ports[0], priority: 2 },
            { _id: 1, host: getHostName() + ":" + replTest.ports[1], priority: 1 },
        ]
    };
    replTest.initiate(config);
    return replTest;
}

var auditTestShardedCluster = function () {
    var dbpath = getDBPath();
    var auditPath_s0 = dbpath + '/auditLog-s0.json';
    var auditPath_d0 = dbpath + '/auditLog-d0.json';
    var auditPath_c0 = dbpath + '/auditLog-c0.json';
    removeFile(auditPath_s0);
    removeFile(auditPath_d0);
    removeFile(auditPath_c0);

    var st = new ShardingTest({
        name: 'auditTestSharding',
        verbose: 1,
        mongos: [
            {
                auditPath: auditPath_s0,
                auditDestination: 'file',
                auditFormat: 'JSON',
                auditFilter: '{ "param.ns": { $ne: "auditLog.auditEvents"}}'
            }
        ],
        shards: 1,
        config: 1,
        other: {
            shardOptions: {
                auditPath: auditPath_d0,
                auditDestination: 'file',
                auditFormat: 'JSON',
                auditFilter: '{ "param.ns": { $ne: "auditLog.auditEvents"}}'
            },
            configOptions: {
                auditPath: auditPath_c0,
                auditDestination: 'file',
                auditFormat: 'JSON',
                auditFilter: '{ "param.ns": { $ne: "auditLog.auditEvents"}}'
            },
        },
    });
    return st;
}

var getAllAuditEvents = function (db, useAuth) {
    var auditCS = "auditLog";
    var auditCL = "auditEvents";

    // Make all audit events durable
    // To make "non-durable" events like auth checks or app messages durable
    // we need to put some "durable" events after them.
    // Those extra events won't affect our tests because all tests search
    // events only in strict time range  (beforeCmd, beforeLoad).
    db.adminCommand({ sync: 1 });
    sleep(1000);

    var adminDB = db.getSiblingDB('admin');
    var testDB = db.getSiblingDB(auditCS);
    // drop collection
    testDB[auditCL].drop();
    // load data from audit log file
    var auditCollection = testDB.getCollection(auditCL);

    var auth = ((useAuth !== undefined) && (useAuth != false)) ? true : false;
    if (auth) {
        assert(adminDB.auth('admin', 'admin'), "could not auth as admin (pwd admin)");
    }

    // 通过db连接判断mongodb部署模式
    var isSharded = adminDB.isMaster().msg == 'isdbgrid';

    if (isSharded) {
        // sharding
        var dbpath = getDBPath();
        loadAuditEventsFile(auditCollection, dbpath + '/auditLog-s0.json');
        loadAuditEventsFile(auditCollection, dbpath + '/auditLog-d0.json');
        loadAuditEventsFile(auditCollection, dbpath + '/auditLog-c0.json');
    }
    else {
        // standalone/ replica set
        var auditOptions = adminDB.runCommand('auditGetOptions');
        var auditPath = auditOptions.path;
        loadAuditEventsFile(auditCollection, auditPath);
    }

    // allow duplicate audit log lines with "unique: false"
    // because during some runs of audit_<something>_sharding.js tests
    // we observed "logout" records with identical timestamps
    assert.commandWorked(auditCollection.createIndex(
        { atype: 1, ts: 1, local: 1, remote: 1, users: 1, param: 1, result: 1 },
        { unique: false }
    ));

    return auditCollection;
}

var loadAuditEventsFile = function (collection, filePath) {
    cat(filePath)
        .split('\n')
        .filter(line => line.length > 0)
        .forEach(ev => collection.insert(parseJsonCanonical(ev)));
}

// Get a query that matches any timestamp generated in the interval
// of (t - n) <= t <= now for some time t.
var withinFewSecondsBefore = function (t, n) {
    fewSecondsAgo = t - ((n !== undefined ? n : 3) * 1000);
    return { '$gte': new Date(fewSecondsAgo), '$lte': new Date() };
}

// Get a query that matches any timestamp generated in the interval
// of t <= x <= e for some timestamps t and e.
var withinInterval = function (t, e = Date.now()) {
    return { '$gte': new Date(t), '$lte': new Date(e) };
}

// Create Admin user.  Used for authz tests.
var createAdminUserForAudit = function (db) {
    var adminDB = db.getSiblingDB('admin');
    adminDB.createUser({
        'user': 'admin',
        'pwd': 'admin',
        'roles': ['readWriteAnyDatabase',
            'userAdminAnyDatabase',
            'clusterAdmin']
    });
}

// Creates a User with limited permissions. Used for authz tests.
var createNoPermissionUserForAudit = function (db, testdb) {
    var passwordUserNameUnion = 'tom';
    var adminDB = db.getSiblingDB('admin');
    adminDB.auth('admin', 'admin');
    testdb.createUser({ 'user': 'tom', 'pwd': 'tom', 'roles': [] });
    adminDB.logout();
    return passwordUserNameUnion;
}

var cleanUp = function (db) {
    var adminDB = db.getSiblingDB('admin');
    adminDB.auth('admin', 'admin');
    adminDB.dropAllUsers();

    // 通过db连接判断mongodb部署模式
    var isSharded = adminDB.isMaster().msg == 'isdbgrid';

    if (isSharded) {
        // sharding
        var dbpath = getDBPath();
        runProgram("truncate", "-s 0", dbpath + '/auditLog-s0.json');
        runProgram("truncate", "-s 0", dbpath + '/auditLog-d0.json');
    }
    else {
        // standalone/ replica set
        var auditOptions = adminDB.runCommand('auditGetOptions');
        var auditPath = auditOptions.path;
        runProgram("truncate", "-s 0", auditPath);
    }
}