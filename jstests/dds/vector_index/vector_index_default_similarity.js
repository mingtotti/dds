(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

var collName = "default_similarity_coll";
var coll = assertDropAndRecreateCollection(db, collName);

assert.commandFailedWithCode(
    db.runCommand({
        createIndexes: collName,
        indexes:[{
            key: {a: "vector"},
            name: "dense_vector_index"
        }]
    }),
    ErrorCodes.CannotCreateIndex
);

assert.commandWorked(
    db.runCommand({
        createIndexes: collName,
        indexes:[{
            key: {a: "vector"},
            name: "dense_vector_index",
            vectorSearchDefinition: {
                numDimensions: NumberInt(3),
            }
        }]
    })
);

assert.commandWorked(
    db.runCommand({
        createIndexes: collName,
        indexes:[{
            key: {b: "sparseVector"},
            name: "sparse_vector_index",
            vectorSearchDefinition: {
                type: "HNSW"
            }
        }]
    })
);

assert.commandWorked(
    db.runCommand({
        createIndexes: collName,
        indexes:[{
            key: {c: "sparseVector"},
            name: "sparse_vector_index2"
        }]
    })
);

var checkedDenseIndex = false;
var checkedSparseIndex = false;
var checkedSparseIndex2 = false;
var indexes = coll.getIndexes();
for (var i = 0; i < indexes.length; i++) {
    var index = indexes[i];
    if (index.name == "dense_vector_index") {
        assert.eq(index.vectorSearchDefinition.similarity, "euclidean", "Expected default similarity to be euclidean");
        checkedDenseIndex = true;
    } else if (index.name == "sparse_vector_index") {
        assert.eq(index.vectorSearchDefinition.similarity, "dotProduct", "Expected default similarity to be dotProduct");
        checkedSparseIndex = true;
    } else if (index.name == "sparse_vector_index2") {
        assert.eq(index.vectorSearchDefinition.similarity, "dotProduct", "Expected default similarity to be dotProduct");
        checkedSparseIndex2 = true;
    }
}
assert(checkedDenseIndex, "dense_vector_index not found");
assert(checkedSparseIndex, "sparse_vector_index not found");
assert(checkedSparseIndex2, "sparse_vector_index2 not found");

var checkedDenseIndex = false;
var checkedSparseIndex = false;
var checkedSparseIndex2 = false;
var indexStats = coll.aggregate([{$indexStats:{}}]).toArray();
for (var i = 0; i < indexStats.length; i++) {
    var index = indexStats[i];
    if (index.name == "dense_vector_index") {
        assert.eq(index.spec.vectorSearchDefinition.similarity, "euclidean", "Expected default similarity to be euclidean");
        checkedDenseIndex = true;
    } else if (index.name == "sparse_vector_index") {
        assert.eq(index.spec.vectorSearchDefinition.similarity, "dotProduct", "Expected default similarity to be dotProduct");
        checkedSparseIndex = true;
    } else if (index.name == "sparse_vector_index2") {
        assert.eq(index.spec.vectorSearchDefinition.similarity, "dotProduct", "Expected default similarity to be dotProduct");
        checkedSparseIndex2 = true;
    }
}
assert(checkedDenseIndex, "dense_vector_index not found");
assert(checkedSparseIndex, "sparse_vector_index not found");
assert(checkedSparseIndex2, "sparse_vector_index2 not found");

}());
