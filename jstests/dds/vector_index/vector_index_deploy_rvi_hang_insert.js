// test for rebuildVectorIndex
(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');
load('jstests/libs/fail_point_util.js')

const testName = "test_ivf_rvi_hang_insert";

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
var collName = "test_ivf";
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
    createIndexes: "test_ivf",
    indexes: [{
        key: {a:"vector"},
        name: "a",
        vectorSearchDefinition:{
            numDimensions: NumberInt(128),
            similarity: "cosine",
            type: "IVF",
        }
    }]
}));
var res = primaryDB.adminCommand({
    configureFailPoint: "hangAfterRebuildInserts",
    mode: "alwaysOn"
});
var fpEntered = res.count;
var awaitShell = startParallelShell(function() {
    db.getSiblingDB("test_ivf_rvi_hang_insert").runCommand({
        rebuildVectorIndex:"test_ivf",
        index:"a",
        force:true
    });
}, primary.port);
assert.commandWorked(primaryDB.adminCommand({
    waitForFailPoint: "hangAfterRebuildInserts",
    timesEntered: fpEntered + 1,
    maxTimeMS: kDefaultWaitForFailPointTimeout
}));
var vec = [];
for(var j=0;j<128;j++) {
    vec.push(0.9);
}
coll.insert({_id:5000, a:vec});
assert.commandWorked(primaryDB.adminCommand({
    configureFailPoint: "hangAfterRebuildInserts",
    mode: "off"
}));
awaitShell();
testIndexNames(coll, ["_id_", "a"]);
var res = coll.aggregate([
    {
        $vectorSearch: {
            queryVector: vec,
            limit: 100,
            path: "a",
            index: "a"
        }
    },
    {
        $project: {_id:1}
    },
    {
        $limit:1
    }
]).toArray();
assert.eq(res.length, 1);
assert.eq(res[0]._id, 5000);
rst.stopSet();
}());