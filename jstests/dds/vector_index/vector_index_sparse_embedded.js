(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

function testSparseBase(simType) {
    var baseName = "test_sparse_embedded";
    var collection = assertDropAndRecreateCollection(db, baseName);
    for (var i = 0; i < 5; i++) {
        var data = []
        for (var j = 0; j < 100; j++) {
            var sparseVector = createSparseVector(1000, 32);
            data.push({_id: j + i * 100, a: {b: sparseVector}});
        }
        assert.commandWorked(collection.insert(data));
    }
    for (var i = 5; i < 10; i++) {
        var data = []
        for (var j = 0; j < 100; j++) {
            var sparseVector = createSparseVector(1000, 32);
            data.push({_id: j + i * 100, a: [{b: sparseVector}]});
        }
        assert.commandWorked(collection.insert(data));
    }
    var cmdRes = db.runCommand({
        createIndexes: baseName,
        indexes: [{
            key: {"a.b": "sparseVector"},
            name: "a",
            vectorSearchDefinition:{
                similarity: simType,
                type: "HNSW",
                normalize: true,
            }
        }]
    });
    assert(cmdRes.ok === 1, tojson(cmdRes));

    for (var i = 0; i < 100; ++i) {
        var updateID = Math.floor(Math.random() * 100);
        var updateData = createSparseVector(1000, 32);
        assert.commandWorked(collection.update({_id: updateID}, {$set: {"a.b": updateData}}));
    }

    for (var i = 0; i < 100; ++i) {
        var deleteID = Math.floor(Math.random() * 100) + 100;
        assert.commandWorked(collection.deleteOne({_id: deleteID}));
    }

    testSparseSearch(collection, "a", 600, 10);
}

testSparseBase("cosine");
testSparseBase("dotProduct");
testSparseBase("euclidean");

}());