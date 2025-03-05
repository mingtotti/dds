(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

function testRebuild(indexType) {
    var coll = assertDropAndRecreateCollection(db, "test_rvi_sparse");
    for(var i=0;i<5;i++) {
        var data = createSparseVectorData(1000, i * 1000, 1000, 32);
        assert.commandWorked(coll.insert(data));
    }
    var cmdRes = db.runCommand({
        createIndexes:"test_rvi_sparse",
        indexes:[{
            key:{a:"sparseVector"},
            name:"a",
            vectorSearchDefinition:{
                similarity:"cosine",
                type:indexType
            }
        }]
    });
    assert(cmdRes.ok === 1, tojson(cmdRes));
    testSparseSearch(coll, "a", 5000, 10);
    for(var i=5;i<10;i++) {
        var data = createSparseVectorData(1000, i * 1000, 1000, 32);
        assert.commandWorked(coll.insert(data));
    }
    testSparseSearch(coll, "a", 10000, 10);
    for (var i = 0; i < 100; ++i) {
        var updateID = Math.floor(Math.random() * 10000);
        var updateData = createSparseVector(1000, 32);
        assert.commandWorked(coll.update({_id: updateID}, {$set: {a: updateData}}));
    }
    testSparseSearch(coll, "a", 10100, 10);
    var cmdRes = db.runCommand({
        rebuildVectorIndex:"test_rvi_sparse",
        index:"a",
        force:true
    });
    assert(cmdRes.ok === 1, tojson(cmdRes));
    testSparseSearch(coll, "a", 10000, 10);
    coll.deleteMany({_id:{$lt:2500}});
    testSparseSearch(coll, "a", 10000, 10);
    var cmdRes = db.runCommand({
        rebuildVectorIndex:"test_rvi_sparse",
        index:"a",
        force:true
    });
    assert(cmdRes.ok === 1, tojson(cmdRes));
    testSparseSearch(coll, "a", 7500, 10);
    var cmdRes = db.runCommand({
        rebuildVectorIndex:"test_rvi_sparse",
        index:"a",
        force:true
    });
    assert(cmdRes.ok === 1, tojson(cmdRes));
    testSparseSearch(coll, "a", 7500, 10);
    coll.deleteMany({_id:{$lt:4900}});
    testSparseSearch(coll, "a", 7500, 10);
    var cmdRes = db.runCommand({
        rebuildVectorIndex:"test_rvi_sparse",
        index:"a",
        force:true,
        retrain:false
    });
    testSparseSearch(coll, "a", 5100, 10);
    var cmdRes = db.runCommand({
        rebuildVectorIndex:"test_rvi_sparse",
        index:"a",
        force:true,
    });
    testSparseSearch(coll, "a", 5100, 10);
    coll.deleteMany({});
    testSparseSearch(coll, "a", 5100, 0);
    var cmdRes = db.runCommand({
        rebuildVectorIndex:"test_rvi_sparse",
        index:"a",
        force:true,
    });
    assert(cmdRes.ok === 1, tojson(cmdRes));
    testSparseSearch(coll, "a", 0, 0);
}

testRebuild("HNSW");

}());