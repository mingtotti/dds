// test for rebuildVectorIndex
(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

// Run Mongo in auth mode
var dbPath = MongoRunner.dataPath + 'original';
var conn = MongoRunner.runMongod({
    auth: '',
    dbpath: dbPath,
});
var adminDB = conn.getDB('admin');

// Create root user first
adminDB.createUser({user: 'root', pwd: 'pass', roles: ['root']});
assert(adminDB.auth('root', 'pass'), 'root auth failed');
adminDB.createRole({
    role:"reIndexRole",
    privileges:[{resource:{db:"test_rvi_auth",collection:""},actions:["reIndex"]}],
    roles:[]
});
adminDB.createUser({
    user: 'test1',
    pwd: 'pass',
    roles: ['reIndexRole', 'readWrite']
});
adminDB.createUser({
    user: 'test2',
    pwd: 'pass',
    roles: ['readWrite']
});
var testDB = conn.getDB('test_rvi_auth');
var coll = assertDropAndRecreateCollection(testDB, "test_rvi_hnsw");
for(var k=0;k<5;k++) {
    var data=[]
    for(var i=0;i<1000;i++) {
        var vec=[]
        for(var j=0;j<128;j++) {
            vec.push(Math.random())
        }
        data.push({_id:k*1000+i,a:vec})
    }
    coll.insert(data);
}
assert.commandWorked(
    testDB.runCommand({
        createIndexes:"test_rvi_hnsw",
        indexes:[{
            key:{a:"vector"},
            name:"a",
            vectorSearchDefinition:{
                numDimensions:NumberInt(128),
                similarity:"cosine",
                type:"HNSW"
            }
        }]
    })
);
assert.commandWorked(
    testDB.runCommand({
        rebuildVectorIndex:"test_rvi_hnsw",
        index:"a"
    })
);
adminDB.logout();
adminDB.auth('test1', 'pass');
testDB = conn.getDB('test_rvi_auth');
assert.commandWorked(
    testDB.runCommand({
        rebuildVectorIndex:"test_rvi_hnsw",
        index:"a"
    })
);
adminDB.logout();
adminDB.auth('test2', 'pass');
testDB = conn.getDB('test_rvi_auth');
assert.commandFailedWithCode(
    testDB.runCommand({
        rebuildVectorIndex:"test_rvi_hnsw",
        index:"a"
    }),
    ErrorCodes.Unauthorized
);
MongoRunner.stopMongod(conn);
}());