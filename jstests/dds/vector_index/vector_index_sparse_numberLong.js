(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

function testSparseBase(simType) {
    var baseName = "test_sparse_numberLong";
    var collection = assertDropAndRecreateCollection(db, baseName);
    for (var i = 0; i < 5; i++) {
        var data = createSparseVectorData(10000, i * 10000, 1000, 32, false, true);
        assert.commandWorked(collection.insert(data));
    }
    collection.insert({_id: 50000, a: []});
    var queryVec = createSparseVector(1000, 32, false, true);
    collection.insert({_id: 50001, a: queryVec});

    var cmdRes = db.runCommand({
        createIndexes: baseName,
        indexes: [{
            key: {a: "sparseVector"},
            name: "a",
            vectorSearchDefinition:{
                similarity: simType,
                type: "HNSW",
                normalize: true
            }
        }]
    });
    assert(cmdRes.ok === 1, tojson(cmdRes));

    for (var i = 0; i < 100; ++i) {
        var updateID = Math.floor(Math.random() * 10000);
        var updateData = createSparseVector(1000, 32, false, true);
        assert.commandWorked(collection.update({_id: updateID}, {$set: {a: updateData}}));
    }

    for (var i = 0; i < 100; ++i) {
        var deleteID = Math.floor(Math.random() * 10000) + 10000;
        assert.commandWorked(collection.deleteOne({_id: deleteID}));
    }

    testSparseSearch(collection, "a", 50102, 10, false, queryVec, 50001, true);
    var sparseVec = [];
    for (var i = 0; i < queryVec.length; ++i) {
        sparseVec.push([NumberInt(queryVec[i][0]), queryVec[i][1]]);
    }
    testSparseSearch(collection, "a", 50102, 10, false, sparseVec, 50001, true);
}

testSparseBase("cosine");
testSparseBase("dotProduct");
testSparseBase("euclidean");

}());
