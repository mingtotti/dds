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
adminDB.createUser({user: 'root', pwd: 'pass', roles: ['root']} );
assert(adminDB.auth('root', 'pass'), 'root auth failed');
adminDB.createRole({
    role:"listVectorIndexRole",
    privileges:[{resource:{db:'',collection:''},actions:["indexStats"]}],
    roles:[]
});
adminDB.createUser({
    user: 'test1',
    pwd: 'pass',
    roles: ['listVectorIndexRole', 'readWrite']
});
adminDB.createUser({
    user: 'test2',
    pwd: 'pass',
    roles: [{db: 'test_lvi_auth', role: 'readWrite'}]
});
var testDB = conn.getDB('test_lvi_auth');
var coll = assertDropAndRecreateCollection(testDB, "test_lvi_hnsw");
for(var k=0;k<1;k++) {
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
        createIndexes:"test_lvi_hnsw",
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
    adminDB.runCommand({aggregate:1,pipeline:[{$listVectorIndexes:1}],cursor:{}})
);
assert.commandWorked(
    testDB.runCommand({aggregate:1,pipeline:[{$listVectorIndexes:1}],cursor:{}})
);
adminDB.logout();
adminDB.auth('test1', 'pass');
testDB = conn.getDB('test_lvi_auth');
assert.commandWorked(
    adminDB.runCommand({aggregate:1,pipeline:[{$listVectorIndexes:1}],cursor:{}})
);
assert.commandWorked(
    testDB.runCommand({aggregate:1,pipeline:[{$listVectorIndexes:1}],cursor:{}})
);
adminDB.logout();
adminDB.auth('test2', 'pass');
testDB = conn.getDB('test_lvi_auth');
assert.commandFailedWithCode(
    adminDB.runCommand({aggregate:1,pipeline:[{$listVectorIndexes:1}],cursor:{}}),
    ErrorCodes.Unauthorized
);
assert.commandFailedWithCode(
    testDB.runCommand({aggregate:1,pipeline:[{$listVectorIndexes:1}],cursor:{}}),
    ErrorCodes.Unauthorized
);
MongoRunner.stopMongod(conn);
}());