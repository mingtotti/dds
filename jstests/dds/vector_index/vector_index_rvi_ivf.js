// test for rebuildVectorIndex
(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

function testStats(coll, indexName, indexType, expectedRecords, expectedClusters, expectedPQSegments, expectedPQClusters) {
    res = assert.commandWorked(coll.validate());
    assert(res.valid, "collection: " + coll.getName() + " is invalid: " + tojson(res));
    var vec=[]
    for(var j=0;j<128;j++) {
        vec.push(Math.random())
    }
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
    assert(res.toArray().length == 10, coll.getName() + " length " + res.toArray().length);
    testIVFStats(coll, indexName, expectedRecords, expectedClusters);
    if (indexType.includes("PQ")) {
        testPQStats(coll, indexName, expectedPQSegments, expectedPQClusters);
    }
}

function testRebuild(indexType) {
    var coll = assertDropAndRecreateCollection(db, "test_rvi_ivf");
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
    var cmdRes = db.runCommand({
        createIndexes:"test_rvi_ivf",
        indexes:[{
            key:{a:"vector"},
            name:"a",
            vectorSearchDefinition:{
                numDimensions:NumberInt(128),
                similarity:"cosine",
                type:indexType
            }
        }]
    });
    assert(cmdRes.ok === 1, tojson(cmdRes));
    testStats(coll, "a", indexType, 5000, 128, 8, 256);
    coll.deleteMany({_id:{$lt:2500}});
    testStats(coll, "a", indexType, 2500, 128, 8, 256);
    var cmdRes = db.runCommand({
        rebuildVectorIndex:"test_rvi_ivf",
        index:"a",
        force:true,
        retrain:false
    });
    assert(cmdRes.ok === 1, tojson(cmdRes));
    testStats(coll, "a", indexType, 2500, 128, 8, 256);
    var cmdRes = db.runCommand({
        rebuildVectorIndex:"test_rvi_ivf",
        index:"a",
        force:true
    });
    assert(cmdRes.ok === 1, tojson(cmdRes));
    testStats(coll, "a", indexType, 2500, 128, 8, 256);
    coll.deleteMany({_id:{$lt:4900}});
    testStats(coll, "a", indexType, 100, 128, 8, 256);
    var cmdRes = db.runCommand({
        rebuildVectorIndex:"test_rvi_ivf",
        index:"a",
        force:true,
        retrain:false
    });
    testStats(coll, "a", indexType, 100, 128, 8, 256);
    var cmdRes = db.runCommand({
        rebuildVectorIndex:"test_rvi_ivf",
        index:"a",
        force:true
    });
    testStats(coll, "a", indexType, 100, 100, 8, 100);
}

testRebuild("IVF");
testRebuild("IVF_SQ8");
testRebuild("IVF_PQ8");

}());