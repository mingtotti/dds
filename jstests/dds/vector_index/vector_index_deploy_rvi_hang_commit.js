// test for rebuildVectorIndex
(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');
load('jstests/libs/fail_point_util.js')

const testName = "test_hnsw_rvi_hang_commit";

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

assert.commandWorked(primaryDB.runCommand({
    createIndexes: "test_hnsw",
    indexes: [{
        key: {a:"vector"},
        name: "a",
        vectorSearchDefinition:{
            numDimensions: NumberInt(128),
            similarity: "cosine",
            type: "HNSW",
        }
    }]
}));
var res = primaryDB.adminCommand({
    configureFailPoint: "hangAfterRebuildCommit",
    mode: "alwaysOn"
});
var fpEntered = res.count;
var awaitShell = startParallelShell(function() {
    db.getSiblingDB("test_hnsw_rvi_hang_commit").runCommand({
        rebuildVectorIndex:"test_hnsw",
        index:"a",
        force:true
    });
}, primary.port);
assert.commandWorked(primaryDB.adminCommand({
    waitForFailPoint: "hangAfterRebuildCommit",
    timesEntered: fpEntered + 1,
    maxTimeMS: kDefaultWaitForFailPointTimeout
}));
sleep(10000);
rst.stop(0, 9, {skipValidatingExitCode: true, skipValidation: true, forRestart: true});
awaitShell({checkExitSuccess: false});
rst.start(0, {restart: true, startClean: false});
rst.awaitReplication();
rst.awaitSecondaryNodes();

var primary = rst.getPrimary();
var primaryDB = primary.getDB(testName)
var coll = primaryDB.getCollection(collName);
testIndexNames(coll, ["_id_", "a"]);
testForNode(primary, testName, ["HNSW"], 5000, 0, 0, 0, null, 1);
testIndexCRUD(coll, "a");
testForNode(primary, testName, ["HNSW"], 5002, 0, 0, 0, null, 1);
rst.restart(primary, {startClean: false});
var primary = rst.getPrimary();
var primaryDB = primary.getDB(testName)
var coll = primaryDB.getCollection(collName);
testIndexNames(coll, ["_id_", "a"]);
testForNode(primary, testName, ["HNSW"], 5002, 0, 0, 0, null, 1);
testIndexCRUD(coll, "a");
testForNode(primary, testName, ["HNSW"], 5004, 0, 0, 0, null, 1);
assert.commandWorked(
    primaryDB.runCommand({
        rebuildVectorIndex:"test_hnsw",
        index:"a",
        force:true
    })
);
testIndexNames(coll, ["_id_", "a"]);
testForNode(primary, testName, ["HNSW"], 5000, 0, 0, 0, null, 1);
testIndexCRUD(coll, "a");
testForNode(primary, testName, ["HNSW"], 5002, 0, 0, 0, null, 1);
rst.restart(primary, {startClean: false});
var primary = rst.getPrimary();
var primaryDB = primary.getDB(testName)
var coll = primaryDB.getCollection(collName);
testIndexNames(coll, ["_id_", "a"]);
testForNode(primary, testName, ["HNSW"], 5002, 0, 0, 0, null, 1);
testIndexCRUD(coll, "a");
testForNode(primary, testName, ["HNSW"], 5004, 0, 0, 0, null, 1);
rst.stopSet();
}());