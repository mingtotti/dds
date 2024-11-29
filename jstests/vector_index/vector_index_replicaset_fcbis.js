(function() {
"use strict";
load('jstests/vector_index/libs/common.js');

const testName = "vector_index_fcbis";
const vecTypes = ["HNSW", "HNSW_SQ8", "HNSW_PQ8", "IVF", "IVF_SQ8", "IVF_PQ8"];

const rst = new ReplSetTest({
    name: testName,
    nodes: 2
});
rst.startSet()
rst.initiate()
rst.awaitSecondaryNodes()

var primary = rst.getPrimary();
var secondary = rst.getSecondary();
var primaryDB = primary.getDB(testName)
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
rst.awaitReplication();
rst.awaitSecondaryNodes();

var secondarySync = rst.add({
    rsConfig: { priority: 0 },
    setParameter: {
        initialSyncMethod: "fileCopyBased",
    }
});
rst.reInitiate();
rst.awaitReplication();
rst.awaitSecondaryNodes();

testForNode(primary, testName, vecTypes, 5000, 128, 8, 256);
testForNode(secondary, testName, vecTypes, 5000, 128, 8, 256);
testForNode(secondarySync, testName, vecTypes, 5000, 128, 8, 256);

rst.stopSet();
}());