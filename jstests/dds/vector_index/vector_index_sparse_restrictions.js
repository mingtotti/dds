(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

function createSparseVectorIndex(collName) {
    return db.runCommand({
        createIndexes: collName,
        indexes:[{
            key: { embeddings: "sparseVector"},
            name: "vector_index",
            vectorSearchDefinition: {
                similarity: "cosine"
            }
        }]
    });
}


// Create vector index on capped collection is permitted
var expectedData = [{_id: 5}, {_id: 3}, {_id: 2}, {_id: 4}];
var collOpts = { capped: true, size: 10000000, max: 4 };
var collName = "capped_coll";
var coll = assertDropAndRecreateCollection(db, collName, collOpts);
coll.insertMany([
    {_id: 1, embeddings: [[NumberInt(0), 0.01], [NumberInt(1), 0.02], [NumberInt(2), 0.03]]},
    {_id: 2, embeddings: [[NumberInt(0), 0.01], [NumberInt(1), 0.04], [NumberInt(2), 0.03]]},
    {_id: 3, embeddings: [[NumberInt(0), 0.02], [NumberInt(1), 0.02], [NumberInt(2), 0.03]]},
    {_id: 4, embeddings: [[NumberInt(0), 0.06], [NumberInt(1), 0.02], [NumberInt(2), 0.03]]},
]);
var res = createSparseVectorIndex(collName);
assert.eq(res.ok, 1);
// After insert 5th record, the first record will be removed
coll.insertOne({_id: 5, embeddings: [[NumberInt(0), 0.01], [NumberInt(1), 0.02], [NumberInt(2), 0.03]]});
var searchVec = [[NumberInt(0), 1.01], [NumberInt(1), 2.01], [NumberInt(2), 3.01]];
testSearchKnnWithOutSortedID(coll, searchVec, "embeddings", "vector_index", expectedData);


// Create vector index on clustered collection is not allowed
collName = "clustered_coll";
assertDropCollection(db, "clustered_coll");
db.runCommand( {
    create: "clustered_coll",
    clusteredIndex: { "key": { _id: 1 }, "unique": true, "name": "clustered_coll clustered key" }
});
/// create vector index on empty collection is not allowed
res = createSparseVectorIndex(collName);
assert.eq(res.code, ErrorCodes.CannotCreateIndex);
/// create vector index on non-empty collection is not allowed
db.clustered_coll.insertMany([
    {_id: 1, embeddings: [[NumberInt(0), 0.01], [NumberInt(1), 0.02], [NumberInt(2), 0.03]]},
    {_id: 2, embeddings: [[NumberInt(0), 0.01], [NumberInt(1), 0.04], [NumberInt(2), 0.03]]},
    {_id: 3, embeddings: [[NumberInt(0), 0.02], [NumberInt(1), 0.02], [NumberInt(2), 0.03]]},
    {_id: 4, embeddings: [[NumberInt(0), 0.06], [NumberInt(1), 0.02], [NumberInt(2), 0.03]]},
]);
res = createSparseVectorIndex(collName);
assert.eq(res.code, ErrorCodes.CannotCreateIndex);


// Create vector index on timeries collection is not allowed
collName = "timeseries_coll";
collOpts = {
    timeseries: { timeField: "ts", metaField: "metadata_field", granularity: "seconds" },
    expireAfterSeconds: 10
};
coll = assertDropAndRecreateCollection(db, collName, collOpts);
res = createSparseVectorIndex(collName);
assert.eq(res.code, ErrorCodes.CannotCreateIndex);
coll.insertMany([
    {_id: 1, embeddings: [[NumberInt(0), 0.01], [NumberInt(1), 0.02], [NumberInt(2), 0.03]], ts: new Date()},
    {_id: 2, embeddings: [[NumberInt(0), 0.01], [NumberInt(1), 0.04], [NumberInt(2), 0.03]], ts: new Date()},
    {_id: 3, embeddings: [[NumberInt(0), 0.02], [NumberInt(1), 0.02], [NumberInt(2), 0.03]], ts: new Date()},
    {_id: 4, embeddings: [[NumberInt(0), 0.06], [NumberInt(1), 0.02], [NumberInt(2), 0.03]], ts: new Date()},
    {_id: 5, embeddings: [[NumberInt(0), 0.02], [NumberInt(1), 0.02], [NumberInt(2), 0.03]], ts: new Date()}
]);
res = createSparseVectorIndex(collName);
assert.eq(res.code, ErrorCodes.CannotCreateIndex);


// CRUD on vecor index field test
collName = "normal_coll";
coll = assertDropAndRecreateCollection(db, collName);
coll.insertMany([
    {_id: 1, abc: [[NumberInt(0), 0.02], [NumberInt(1), 0.02], [NumberInt(2), 0.03]]}
]);
// create vector index on records with no vector index field is allowed
res = createSparseVectorIndex(collName);
assert.eq(res.ok, 1);

// $_vectorIndexMetadata
assert.commandFailedWithCode(
coll.runCommand(
    "aggregate",
    {
        pipeline: [{$_vectorIndexMetadata: {}}],
        cursor:{}
    }
),
5491300);

coll.deleteMany({});
coll.insertMany([
    {_id: 1, embeddings: [[NumberInt(0), 0.01], [NumberInt(1), 0.02], [NumberInt(2), 0.03]]},
    {_id: 2, embeddings: [[NumberInt(0), 0.01], [NumberInt(1), 0.04], [NumberInt(2), 0.03]]},
    {_id: 3, embeddings: [[NumberInt(0), 0.02], [NumberInt(1), 0.02], [NumberInt(2), 0.03]]},
    {_id: 4, embeddings: [[NumberInt(0), 0.06], [NumberInt(1), 0.02], [NumberInt(2), 0.03]]},
    {_id: 5, embeddings: [[NumberInt(0), 0.06], [NumberInt(1), "abc"], [NumberInt(2), 0.03]]}
]);
// vector index field maybe be not an array of float
res = createSparseVectorIndex(collName);
assert.eq(res.ok, 1);

coll.deleteOne({_id:5});
res = createSparseVectorIndex(collName);
assert.eq(res.ok, 1);

expectedData = [{_id: 1}, {_id: 3}, {_id: 2}, {_id: 4}];
testSearchKnnWithOutSortedID(coll, searchVec, "embeddings", "vector_index", expectedData);

coll.dropIndex("vector_index");

/// Create vector index without 'vectorSearchDefinition' field is not allowed
res = db.runCommand({
    createIndexes: collName,
    indexes:[{
        key: { embeddings: "sparseVector"},
        name: "vector_index"
    }]
});
assert.eq(res.code, ErrorCodes.CannotCreateIndex);

// with dimension
res = db.runCommand({
    createIndexes: collName,
    indexes:[{
        key: { embeddings: "sparseVector"},
        name: "vector_index",
        vectorSearchDefinition: {
            numDimensions: NumberInt(3),
            similarity: "cosine"
        }
    }]
});
assert.eq(res.code, 67);

var invalidType = ["HNSW_SQ8", "HNSW_PQ8", "IVF", "IVF_SQ8", "IVF_PQ8"];
for (var i = 0; i < invalidType.length; i++) {
    // with dimension
    res = db.runCommand({
        createIndexes: collName,
        indexes:[{
            key: { embeddings: "sparseVector"},
            name: "vector_index",
            vectorSearchDefinition: {
                type: invalidType[i],
                similarity: "cosine"
            }
        }]
    });
    assert.eq(res.code, 67);
}

coll.deleteMany({});

coll.insert({_id: 1, embeddings: [[NumberInt(-1), 0.1]]})
coll.insert({_id: 2, embeddings: [[NumberLong(4294967296), 0.1]]})
coll.insert({_id: 3, embeddings: [[4294967296.9, 0.1]]})
coll.insert({_id: 4, embeddings: [[-1.1, 0.1]]})
assert.commandWorked(
    db.runCommand({
        createIndexes: collName,
        indexes:[{
            key: { embeddings: "sparseVector"},
            name: "vector_index",
            vectorSearchDefinition: {
                similarity: "cosine"
            }
        }]
    })
);
testSparseSearch(coll, "vector_index", 0, 0);

coll.insert({_id: 5, embeddings: [[NumberInt(0), 0.1]]});
coll.insert({_id: 6, embeddings: [[NumberLong(0), 0.1]]});
coll.insert({_id: 7, embeddings: [[NumberLong(4294967295), 0.1]]});
testSparseSearch(coll, "vector_index", 3, 3);

assert.commandFailedWithCode(
    coll.runCommand("aggregate", {pipeline: [{
        $vectorSearch: {
            queryVector: [0.1, 0.2, 0.3],
            path: "embeddings",
            index: "vector_index",
            limit: 100,
        }
    }], cursor:{}}),
    14
);

coll.dropIndex("vector_index");

assert.commandWorked(
    db.runCommand({
        createIndexes: collName,
        indexes:[{
            key: { embeddings: "vector"},
            name: "vector_index",
            vectorSearchDefinition: {
                similarity: "cosine",
                numDimensions: NumberInt(3),
            }
        }]
    })
);
res = coll.aggregate([
    {
        $indexStats: {}
    },
    {
        $match: {
            name: "vector_index"
        }
    }
]).toArray();
assert(
    res.length == 1,
    "collection: " + coll.getName() + " index: " + "vector_index" + " not found"
);
assert(
    res[0]["hnswStats"]["totalRecords"] == 0,
    "collection: " + coll.getName() + " index: " + "vector_index" + " totalRecords: " + res[0]["hnswStats"]["totalRecords"] + " result: " + tojson(res)
);

}());
