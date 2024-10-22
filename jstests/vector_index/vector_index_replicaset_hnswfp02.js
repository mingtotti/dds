(function() {
"use strict";
load('jstests/vector_index/libs/common.js');

const testName = "vector_index_hnswfp02";

const rst = new ReplSetTest({
    name: testName,
    nodes: 1
});
rst.startSet()
rst.initiate()
rst.awaitSecondaryNodes()

var primary = rst.getPrimary();
var primaryDB = primary.getDB(testName)
var collName = testName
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

primaryDB.adminCommand({
    configureFailPoint: "crashDuringRebuildHNSW",
    mode: {skip: 10}
});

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

rst.stop(0, 9, {skipValidatingExitCode: true, skipValidation: true, forRestart: true});
rst.start(0, {restart: true, startClean: false});
rst.awaitReplication();
rst.awaitSecondaryNodes();

primary = rst.getPrimary();
primaryDB = primary.getDB(testName)
coll = primaryDB.getCollection(collName);

waitBuildDone(coll, "a", 30);

var res = assert.commandWorked(coll.validate());
assert(res.valid);
testHNSWStats(coll, "a", 5000);

var res = coll.getIndexes();
assert.eq(res.length, 2);

var res = coll.aggregate([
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

rst.stopSet();
}());