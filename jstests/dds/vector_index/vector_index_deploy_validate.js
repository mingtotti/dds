(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');
load('jstests/libs/fail_point_util.js');

// Run Mongo in auth mode
var dbPath = MongoRunner.dataPath + 'original';
var conn = MongoRunner.runMongod({
    dbpath: dbPath,
    setParameter: {logComponentVerbosity:"{index:{vectorIndex:5}}", vectorIndexMonitorSleepSecs:5}
});

var testDB = conn.getDB('test_deploy_validate');
var coll = assertDropAndRecreateCollection(testDB, "test_deploy_validate");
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
        createIndexes:"test_deploy_validate",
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

testDB.adminCommand({setParameter: 1, vectorIndexMonitorEnabled: false});

sleep(10000);

testDB.
        getCollection("test_deploy_validate").
        validate({full: true});

testDB.adminCommand({setParameter: 1, vectorIndexMonitorEnabled: true});

var res = testDB.adminCommand({
    configureFailPoint: "hangFullValidateVectorIndex",
    mode: "alwaysOn"
});
var fpValidate = res.count;

var res = testDB.adminCommand({
    configureFailPoint: "hangMonitorFlushCache",
    mode: "alwaysOn"
});
var fpMonitor = res.count;

assert.commandWorked(testDB.adminCommand({
    waitForFailPoint: "hangMonitorFlushCache",
    timesEntered: fpMonitor + 1,
    maxTimeMS: kDefaultWaitForFailPointTimeout
}));

var vec=[]
for(var j=0;j<128;j++) {
    vec.push(Math.random())
}
coll.insert({_id:1000,a:vec});

var awaitShell = startParallelShell(function() {
    db.getSiblingDB("test_deploy_validate").
        getCollection("test_deploy_validate").
        validate({full: true});
}, conn.port);

assert.commandWorked(testDB.adminCommand({
    waitForFailPoint: "hangFullValidateVectorIndex",
    timesEntered: fpValidate + 1,
    maxTimeMS: kDefaultWaitForFailPointTimeout
}));

assert.commandWorked(testDB.adminCommand({
    configureFailPoint: "hangFullValidateVectorIndex",
    mode: "off"
}));

assert.commandWorked(testDB.adminCommand({
    configureFailPoint: "hangMonitorFlushCache",
    mode: "off"
}));

awaitShell();
MongoRunner.stopMongod(conn);
}());