(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

const testName = "test_hnsw_trans_abort_failpoint";

const rst = new ReplSetTest({
    name: testName,
    nodes: 1,
    nodeOptions: {
        syncdelay: "5",
        setParameter: "logComponentVerbosity={index:{vectorIndex:5}}"
    }
});
rst.startSet()
rst.initiate()
rst.awaitSecondaryNodes()

var primary = rst.getPrimary();
var primaryDB = primary.getDB(testName)
var collName = "test_hnsw";
var coll = assertDropAndRecreateCollection(primaryDB, collName);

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

try{
    primaryDB.runCommand({
        createIndexes: collName,
        indexes: [{
            key: {a:"vector"},
            name: "a",
            vectorSearchDefinition:{
                numDimensions: NumberInt(128),
                similarity: "cosine",
                type: "HNSW",
            }
        }]
    });
} catch (e) {
}

primaryDB.adminCommand({
    configureFailPoint: "hangVectorIndexMonitorBetweenPasses",
    mode: "alwaysOn"
});

var sess = primaryDB.getMongo().startSession()
sess.startTransaction()
var transColl = sess.getDatabase(testName).getCollection(collName)
for (var i = 0; i < 1000; i++) {
    transColl.remove({_id: i});
}
for (i = 0; i < 100; i++) {
    var vec=[]
    for(var j=0;j<128;j++) {
        vec.push(Math.random())
    }
    transColl.insert({_id: i + 5000, a: vec});
}
sess.abortTransaction()

for (i = 0; i < 100; i++) {
    var vec=[]
    for(var j=0;j<128;j++) {
        vec.push(Math.random())
    }
    coll.insert({_id: i + 6000, a: vec});
}

testHNSWStats(coll, "a", 5200, {markedDeletedRecords:0}, 1);

sleep(10000);
rst.stop(0, 9, {skipValidatingExitCode: true, skipValidation: true, forRestart: true});
rst.start(0, {restart: true, startClean: false});
rst.awaitReplication();
rst.awaitSecondaryNodes();

var primary = rst.getPrimary();
var primaryDB = primary.getDB(testName);
var coll = primaryDB.getCollection(collName);
testHNSWStats(coll, "a", 5200, {markedDeletedRecords:0}, 1);

rst.stopSet();
}());