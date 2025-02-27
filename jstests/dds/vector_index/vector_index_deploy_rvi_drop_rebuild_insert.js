// test for rebuildVectorIndex
(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');
load('jstests/libs/fail_point_util.js')

const testName = "test_hnsw_rvi_drop_rebuild_insert";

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
    configureFailPoint: "hangAfterRebuildInserts",
    mode: "alwaysOn"
});
var fpEntered = res.count;
var awaitShell = startParallelShell(function() {
    db.getSiblingDB("test_hnsw_rvi_drop_rebuild_insert").runCommand({
        rebuildVectorIndex:"test_hnsw",
        index:"a",
        force:true
    });
}, primary.port);
assert.commandWorked(primaryDB.adminCommand({
    waitForFailPoint: "hangAfterRebuildInserts",
    timesEntered: fpEntered + 1,
    maxTimeMS: kDefaultWaitForFailPointTimeout
}));
var res = coll.aggregate([
    {
        $indexStats: {}
    }
]).toArray();
assert.eq(res.length, 3);
var indexName = "";
for (var i=0;i<res.length;i++) {
    if (res[i].name.includes("rebuild")) {
        indexName = res[i].name;
        break;
    }
}
coll.dropIndex(indexName);
assert.commandWorked(primaryDB.adminCommand({
    configureFailPoint: "hangAfterRebuildInserts",
    mode: "off"
}));
awaitShell({checkExitSuccess: false});
testIndexNames(coll, ["_id_", "a"]);
rst.stopSet();
}());