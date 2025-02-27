// test for rebuildVectorIndex
(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');
load('jstests/libs/fail_point_util.js')

const testName = "test_hnsw_rvi_hang";

const rst = new ReplSetTest({
    name: testName,
    nodes: 2,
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
var primaryColl = assertDropAndRecreateCollection(primaryDB, collName);

for(var k=0;k<5;k++) {
    var data=[]
    for(var i=0;i<1000;i++) {
        var vec=[]
        for(var j=0;j<128;j++) {
            vec.push(Math.random())
        }
        data.push({_id:k*1000+i,a:vec})
    }
    primaryColl.insert(data);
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
assert.commandFailedWithCode(
    primaryDB.runCommand({
        rebuildVectorIndex:"test_hnsw",
        index:"a",
    }),
    ErrorCodes.NotSecondary
);
assert.commandWorked(
    primaryDB.runCommand({
        rebuildVectorIndex:"test_hnsw",
        index:"a",
        force: true
    }),
);
testIndexNames(primaryColl, ["_id_", "a"]);
testForNode(primary, testName, ["HNSW"], 5000, 0, 0, 0, null, 1);
var secondary = rst.getSecondary();
var secondaryDB = secondary.getDB(testName);
assert.commandWorked(
    secondaryDB.runCommand({
        rebuildVectorIndex:"test_hnsw",
        index:"a"
    }),
);
var seconaryColl = secondaryDB.getCollection(collName);
testIndexNames(seconaryColl, ["_id_", "a"]);
testForNode(secondary, testName, ["HNSW"], 5000, 0, 0, 0, null, 1);
testIndexCRUD(primaryColl, "a");
rst.awaitReplication();
rst.awaitSecondaryNodes();
testForNode(primary, testName, ["HNSW"], 5002, 0, 0, 0, null, 1);
testForNode(secondary, testName, ["HNSW"], 5002, 0, 0, 0, null, 1);
assert.commandWorked(
    primaryDB.runCommand({
        rebuildVectorIndex:"test_hnsw",
        index:"a",
        force: true
    }),
);
testIndexNames(primaryColl, ["_id_", "a"]);
testForNode(primary, testName, ["HNSW"], 5000, 0, 0, 0, null, 1);
assert.commandWorked(
    secondaryDB.runCommand({
        rebuildVectorIndex:"test_hnsw",
        index:"a"
    }),
);
testIndexNames(seconaryColl, ["_id_", "a"]);
testForNode(secondary, testName, ["HNSW"], 5000, 0, 0, 0, null, 1);
rst.stopSet();
}());