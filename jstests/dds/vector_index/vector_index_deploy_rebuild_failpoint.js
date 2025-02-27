(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

const testName = "test_hnsw_rebuild_failpoint";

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

primaryDB.adminCommand({
    configureFailPoint: "hangVectorIndexMonitorBetweenPasses",
    mode: "alwaysOn"
});
primaryDB.adminCommand({
    configureFailPoint: "hangDuringRebuildVectorIndex",
    mode: {skip: 1000}
});

var awaitShell = startParallelShell(function() {
    db.getSiblingDB("test_hnsw_rebuild_failpoint").runCommand({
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
    });
}, primary.port);

waitHNSWBuildStart(coll, "a", 1000, 30);

sleep(10000);
rst.stop(0, 9, {skipValidatingExitCode: true, skipValidation: true, forRestart: true});
awaitShell({checkExitSuccess: false});
rst.start(0, {restart: true, startClean: false});
rst.awaitReplication();
rst.awaitSecondaryNodes();

testForNode(rst.getPrimary(), testName, ["HNSW"], 5000, 0, 0, 0, null, 1);

rst.stopSet();
}());