(function() {
"use strict";
load('jstests/vector_index/libs/common.js');

const testName = "vector_index_restart";
const vecTypes = ["HNSW", "HNSW_SQ8", "IVF", "IVF_SQ8"];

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

primaryDB = rst.getPrimary().getDB(testName)
coll = []
for (let vecType of vecTypes) {
    var collName = "test_" + vecType.toLowerCase();
    coll.push(primaryDB.getCollection(collName));
}
for (let c of coll) {
    waitBuildDone(c, "a", 30);
    var res = assert.commandWorked(c.validate());
    assert(res.valid);
    var res = c.aggregate([
    {
        $vectorSearch: {
            queryVector: vec,
            path: "a",
            numCandidates: 10,
            index: "a",
            limit: 10
        }
    }])
    assert(res.toArray().length == 10);
}

var secondaryDB = rst.getSecondary().getDB(testName)
coll = []
for (let vecType of vecTypes) {
    var collName = "test_" + vecType.toLowerCase();
    coll.push(secondaryDB.getCollection(collName));
}

for (let c of coll) {
    waitBuildDone(c, "a", 30);
    var res = assert.commandWorked(c.validate());
    assert(res.valid);
    var res = c.aggregate([
    {
        $vectorSearch: {
            queryVector: vec,
            path: "a",
            numCandidates: 10,
            index: "a",
            limit: 10
        }
    }])
    assert(res.toArray().length == 10);
}

rst.stopSet();
}());