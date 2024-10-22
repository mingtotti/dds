(function() {
"use strict";
load('jstests/vector_index/libs/common.js');

const testName = "vector_index_hnswfp01";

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
    configureFailPoint: "crashAfterPrepareRebuildHNSW",
    mode: "alwaysOn"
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
var res = coll.getIndexes();
assert.eq(res.length, 1);

rst.stopSet();
}());