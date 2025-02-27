(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

const testName = "vector_index_compability";
const vecTypes = ["HNSW", "HNSW_SQ8", "HNSW_PQ8", "IVF", "IVF_SQ8", "IVF_PQ8"];

const rst = new ReplSetTest({
    name: testName,
    nodes: 1
});
rst.startSet()
rst.initiate()
rst.awaitSecondaryNodes()

var primaryDB = rst.getPrimary().getDB(testName)
primaryDB.adminCommand({
    configureFailPoint: "useHNSWStorageFormat0",
    mode: "alwaysOn"
});
var coll = []
for (let vecType of vecTypes) {
    var collName = "test_" + vecType.toLowerCase();
    coll.push(assertDropAndRecreateCollection(primaryDB, collName));
}
for(var k=0;k<5;k++) {
    var data=[]
    for(var i=0;i<1000;i++) {
        var vec=[]
        for(var j=0;j<128;j++) {
            vec.push(Math.random())
        }
        data.push({_id:k*1000+i,a:vec})
    }
    for (let c of coll) {
        c.insert(data);
    }
}
for (let vecType of vecTypes) {
    var collName = "test_" + vecType.toLowerCase();
    var cmdRes = primaryDB.runCommand({
        createIndexes: collName,
        indexes: [{
            key: {a:"vector"},
            name: "a",
            vectorSearchDefinition:{
                numDimensions: NumberInt(128),
                similarity: "cosine",
                type: vecType,
            }
        }]
    });
    assert(cmdRes.ok === 1, tojson(cmdRes));
}
testForNode(rst.getPrimary(), testName, vecTypes, 5000, 128, 8, 256, null, 0);
rst.awaitReplication();
rst.awaitSecondaryNodes();
var primary = rst.getPrimary();
rst.restart(primary);
rst.awaitReplication();
rst.awaitSecondaryNodes();
testForNode(rst.getPrimary(), testName, vecTypes, 5000, 128, 8, 256, null, 0);
var primaryDB = rst.getPrimary().getDB(testName);
for (let vecType of vecTypes) {
    assert.commandWorked(
        primaryDB.runCommand({
            rebuildVectorIndex:"test_" + vecType.toLowerCase(),
            index:"a",
            force: true,
            retrain: false
        }),
    );
}
testForNode(rst.getPrimary(), testName, vecTypes, 5000, 128, 8, 256, null, 1);
rst.stopSet();
}());