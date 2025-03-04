// test for rebuildVectorIndex
(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');
load('jstests/libs/fail_point_util.js')

const testName = "test_ivf_rvi_parallel";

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
    db.getSiblingDB("test_ivf_rvi_parallel").runCommand({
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
assert.commandFailedWithCode(
    primaryDB.runCommand({
        rebuildVectorIndex:"test_ivf",
        index:"a",
        force:true
    }),
    ErrorCodes.IndexBuildAlreadyInProgress
);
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
assert.commandFailedWithCode(
    primaryDB.runCommand({
        rebuildVectorIndex:"test_ivf",
        index:indexName,
        force:true
    }),
    ErrorCodes.IndexNotFound
);
var res = primaryDB.adminCommand({
    configureFailPoint: "hangAfterRebuildCommit",
    mode: "alwaysOn"
});
var fpEntered = res.count;
assert.commandWorked(primaryDB.adminCommand({
    configureFailPoint: "hangAfterRebuildInserts",
    mode: "off"
}));
assert.commandWorked(primaryDB.adminCommand({
    waitForFailPoint: "hangAfterRebuildCommit",
    timesEntered: fpEntered + 1,
    maxTimeMS: kDefaultWaitForFailPointTimeout
}));
assert.commandFailedWithCode(
    primaryDB.runCommand({
        rebuildVectorIndex:"test_ivf",
        index:indexName,
        force:true
    }),
    ErrorCodes.IndexBuildAlreadyInProgress
);
assert.commandWorked(primaryDB.adminCommand({
    configureFailPoint: "hangAfterRebuildCommit",
    mode: "off"
}));
awaitShell();
testIndexNames(coll, ["_id_", "a"]);
assert.commandWorked(
    primaryDB.runCommand({
        rebuildVectorIndex:"test_ivf",
        index:"a",
        force:true
    })
);
testIndexNames(coll, ["_id_", "a"]);
rst.stopSet();
}());