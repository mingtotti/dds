(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

const testName = "vector_index_restart";
const vecTypes = ["HNSW", "HNSW_SQ8", "HNSW_PQ8", "IVF", "IVF_SQ8", "IVF_PQ8"];

const rst = new ReplSetTest({
    name: testName,
    nodes: 2
});
rst.startSet()
rst.initiate()
rst.awaitSecondaryNodes()

var primaryDB = rst.getPrimary().getDB(testName)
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
var primary = rst.getPrimary();
var secondary = rst.getSecondary();
rst.restart(primary);
rst.restart(secondary);
rst.awaitReplication();
rst.awaitSecondaryNodes();

testForNode(rst.getPrimary(), testName, vecTypes, 5000, 128, 8, 256, null, 1);
testForNode(rst.getSecondary(), testName, vecTypes, 5000, 128, 8, 256, null, 1);

rst.stopSet();
}());