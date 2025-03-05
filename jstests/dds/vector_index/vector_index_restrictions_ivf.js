(function() {
    "use strict";
    load('jstests/dds/vector_index/libs/common.js');

function createVectorIndex(collName) {
    return db.runCommand({
                createIndexes: collName,
                indexes:[{
                    key: { embeddings: "vector"},
                    name: "vector_index",
                    vectorSearchDefinition: {
                        numDimensions: NumberInt(3),
                        similarity: "cosine",
                        type: "IVF"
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
    {_id: 1, embeddings: [0.01, 0.02, 0.03]},
    {_id: 2, embeddings: [0.01, 0.04, 0.03]},
    {_id: 3, embeddings: [0.02, 0.02, 0.03]},
    {_id: 4, embeddings: [0.06, 0.02, 0.03]},
]);
var res = createVectorIndex(collName);
assert.eq(res.ok, 1);
// After insert 5th record, the first record will be removed
coll.insertOne({_id: 5, embeddings: [0.01, 0.02, 0.03]});
var searchVec = [1.01, 2.01, 3.01];
testSearchKnnWithOutSortedID(coll, searchVec, "embeddings", "vector_index", expectedData);


// Create vector index on clustered collection is not allowed
collName = "clustered_coll";
assertDropCollection(db, "clustered_coll");
db.runCommand( {
    create: "clustered_coll",
    clusteredIndex: { "key": { _id: 1 }, "unique": true, "name": "clustered_coll clustered key" }
});
/// create vector index on empty collection is not allowed
res = createVectorIndex(collName);
assert.eq(res.code, ErrorCodes.CannotCreateIndex);
/// create vector index on non-empty collection is not allowed
db.clustered_coll.insertMany([
    {_id: 1, embeddings: [0.01, 0.02, 0.03]},
    {_id: 2, embeddings: [0.01, 0.04, 0.03]},
    {_id: 3, embeddings: [0.02, 0.02, 0.03]},
    {_id: 4, embeddings: [0.06, 0.02, 0.03]}
]);
res = createVectorIndex(collName);
assert.eq(res.code, ErrorCodes.CannotCreateIndex);


// Create vector index on timeries collection is not allowed
collName = "timeseries_coll";
collOpts = {
    timeseries: { timeField: "ts", metaField: "metadata_field", granularity: "seconds" },
    expireAfterSeconds: 10
};
coll = assertDropAndRecreateCollection(db, collName, collOpts);
res = createVectorIndex(collName);
assert.eq(res.code, ErrorCodes.CannotCreateIndex);
coll.insertMany([
    {_id: 1, embeddings: [0.01, 0.02, 0.03], ts: new Date()},
    {_id: 2, embeddings: [0.01, 0.04, 0.03], ts: new Date()},
    {_id: 3, embeddings: [0.02, 0.02, 0.03], ts: new Date()},
    {_id: 4, embeddings: [0.06, 0.02, 0.03], ts: new Date()},
    {_id: 5, embeddings: [0.02, 0.02, 0.03], ts: new Date()}
]);
res = createVectorIndex(collName);
assert.eq(res.code, ErrorCodes.CannotCreateIndex);


// CRUD on vecor index field test
collName = "normal_coll";
coll = assertDropAndRecreateCollection(db, collName);
coll.insertMany([
    {_id: 1, abc: [0.01, 0.02, 0.03]}
]);
// create vector index on records with no vector index field is allowed
res = createVectorIndex(collName);
assert.eq(res.ok, 1);

coll.deleteMany({});
coll.insertMany([
    {_id: 1, embeddings: [0.01, 0.02, 0.03]},
    {_id: 2, embeddings: [0.01, 0.04, 0.03]},
    {_id: 3, embeddings: [0.02, 0.02, 0.03]},
    {_id: 4, embeddings: [0.06, 0.02, 0.03]},
    {_id: 5, embeddings: [0.06, "abc", 0.03]}
]);
// vector index field maybe be not an array of float
res = createVectorIndex(collName);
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

coll.deleteOne({_id:5});
res = createVectorIndex(collName);
assert.eq(res.ok, 1);

expectedData = [{_id: 1}, {_id: 3}, {_id: 2}, {_id: 4}];
testSearchKnnWithOutSortedID(coll, searchVec, "embeddings", "vector_index", expectedData);

assert.commandFailedWithCode(
    coll.runCommand("aggregate", {pipeline: [{
        $vectorSearch: {
            queryVector: [[NumberInt(1), 0.1], [NumberInt(3), 0.2], [NumberInt(15), 0.3]],
            path: "embeddings",
            index: "vector_index",
            limit: 100,
        }
    }], cursor:{}}),
    14
);

// check nprobe
assert.commandFailedWithCode(
coll.runCommand(
    "aggregate",
    {pipeline: [
        {
            $vectorSearch: {
                queryVector: searchVec,
                path: "embeddings",
                index: "vector_index",
                limit: 100,
                nprobe: NumberInt(-1)
            }
        },
        {
             $project: {_id:1}
        }
    ],
    cursor:{}}
), 7912705);

// invalid nlist
res = db.runCommand({
    createIndexes: collName,
    indexes:[{
        key: { embeddings: "vector"},
        name: "vector_index",
        vectorSearchDefinition: {
            numDimensions: NumberInt(3),
            similarity: "cosine",
            m: NumberInt(16),
            type: "IVF",
            ivfOptions: {nlist: NumberInt(0)}
        }
    }]
});
assert.eq(res.code, 51024);

res = db.runCommand({
    createIndexes: collName,
    indexes:[{
        key: { embeddings: "vector"},
        name: "vector_index",
        vectorSearchDefinition: {
            numDimensions: NumberInt(3),
            similarity: "cosine",
            m: NumberInt(16),
            type: "IVF",
            ivfOptions: {nlist: NumberInt(65537)}
        }
    }]
});
assert.eq(res.code, 51024);

// invalid trainSize
res = db.runCommand({
    createIndexes: collName,
    indexes:[{
        key: { embeddings: "vector"},
        name: "vector_index",
        vectorSearchDefinition: {
            numDimensions: NumberInt(3),
            similarity: "cosine",
            m: NumberInt(16),
            type: "IVF",
            ivfOptions: {trainSize: NumberInt(-1)}
        }
    }]
});
assert.eq(res.code, 51024);

res = db.runCommand({
    createIndexes: collName,
    indexes:[{
        key: { embeddings: "vector"},
        name: "vector_index",
        vectorSearchDefinition: {
            numDimensions: NumberInt(3),
            similarity: "cosine",
            m: NumberInt(16),
            type: "IVF",
            ivfOptions: {trainSize: NumberInt(1000001)}
        }
    }]
});
assert.eq(res.code, 51024);

// invalid pqOptions
res = db.runCommand({
    createIndexes: collName,
    indexes:[{
        key: { embeddings: "vector"},
        name: "vector_index",
        vectorSearchDefinition: {
            numDimensions: NumberInt(3),
            similarity: "cosine",
            m: NumberInt(16),
            type: "IVF_SQ8",
            pqOptions: {segments: NumberInt(4)}
        }
    }]
});
assert.eq(res.code, 67);

// pq invalid segments
res = db.runCommand({
    createIndexes: collName,
    indexes:[{
        key: { embeddings: "vector"},
        name: "vector_index",
        vectorSearchDefinition: {
            numDimensions: NumberInt(3),
            similarity: "cosine",
            m: NumberInt(16),
            type: "IVF_PQ8",
            pqOptions: {segments: NumberInt(0)}
        }
    }]
});
assert.eq(res.code, 51024);

res = db.runCommand({
    createIndexes: collName,
    indexes:[{
        key: { embeddings: "vector"},
        name: "vector_index",
        vectorSearchDefinition: {
            numDimensions: NumberInt(3),
            similarity: "cosine",
            m: NumberInt(16),
            type: "IVF_PQ8",
            pqOptions: {segments: NumberInt(4)}
        }
    }]
});
assert.eq(res.code, 67);

}());
