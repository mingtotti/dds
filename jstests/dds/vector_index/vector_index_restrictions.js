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
    {_id: 1, embeddings: [0.01, 0.02, 0.03]},
    {_id: 2, embeddings: [0.01, 0.04, 0.03]},
    {_id: 3, embeddings: [0.02, 0.02, 0.03]},
    {_id: 4, embeddings: [0.06, 0.02, 0.03]},
    {_id: 5, embeddings: [0.06, "abc", 0.03]}
]);
// vector index field maybe be not an array of float
res = createVectorIndex(collName);
assert.eq(res.ok, 1);

coll.deleteOne({_id:5});
res = createVectorIndex(collName);
assert.eq(res.ok, 1);

expectedData = [{_id: 1}, {_id: 3}, {_id: 2}, {_id: 4}];
testSearchKnnWithOutSortedID(coll, searchVec, "embeddings", "vector_index", expectedData);

// check limit
assert.commandFailedWithCode(
coll.runCommand(
    "aggregate",
    {pipeline: [
        {
            $vectorSearch: {
                queryVector: searchVec,
                path: "embeddings",
                index: "vector_index",
                limit: 1000001
        }
        },
        {
             $project: {_id:1}
        }
    ],
    cursor:{}}
), 7912703);

assert.commandFailedWithCode(
coll.runCommand(
    "aggregate",
    {pipeline: [
        {
            $vectorSearch: {
                queryVector: searchVec,
                path: "embeddings",
                index: "vector_index",
                limit: 0
            }
        },
        {
            $project: {_id:1}
        }
    ],
    cursor:{}}
), 7912700);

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
                numCandidates: 0
            }
        },
        {
            $project: {_id:1}
        }
    ],
    cursor:{}}
), 7912701);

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
                numCandidates: 1000001
             }
        },
        {
            $project: {_id:1}
        }
    ],
    cursor:{}}
), 7912704);

assert.commandFailedWithCode(
coll.runCommand(
    "aggregate",
    {pipeline:[
        {
            $vectorSearch: {
                queryVector: searchVec,
                path: "embeddings",
                index: "vector_index",
                limit: 100,
                numCandidates: 10
            }
        },
        {
            $project: {_id:1}
        }
    ],
    cursor:{}}
), 7912702);

// SDBDDS-221 $vectorSearch without numCandidates
expectedData = [{_id: 1}, {_id: 3}, {_id: 2}, {_id: 4}];
var res = coll.aggregate([
    {
        $vectorSearch: {
            queryVector: searchVec,
            path: "embeddings",
            index: "vector_index",
            limit: 4
        }
    },
    {
        $project: {_id:1}
    }
]).toArray();
assert(orderedArrayEq(res, expectedData));

// Insert records with no vector index field is allowed
coll.insertOne({_id: 10, abc: [0.06, "abc", 0.03]});
coll.insertOne({_id: 11, embeddings: [0.06, "abc", 0.03]});

/// Create vector index without 'vector' index plugin is not allowed
res = db.runCommand({
    createIndexes: collName,
    indexes:[{
        key: { embeddings: 1},
        name: "vector_index",
        vectorSearchDefinition: {
            numDimensions: NumberInt(3),
            similarity: "cosine"
        }
    }]
});
assert.eq(res.code, ErrorCodes.CannotCreateIndex);

/// Create vector index without 'vectorSearchDefinition' field is not allowed
res = db.runCommand({
    createIndexes: collName,
    indexes:[{
        key: { embeddings: "vector"},
        name: "vector_index"
    }]
});
assert.eq(res.code, ErrorCodes.CannotCreateIndex);

// negative dimension
res = db.runCommand({
    createIndexes: collName,
    indexes:[{
        key: { embeddings: "vector"},
        name: "vector_index",
        vectorSearchDefinition: {
            numDimensions: NumberInt(-1),
            similarity: "cosine"
        }
    }]
});
assert.eq(res.code, 51024);

// no dimension
res = db.runCommand({
    createIndexes: collName,
    indexes:[{
        key: { embeddings: "vector"},
        name: "vector_index",
        vectorSearchDefinition: {
            similarity: "cosine"
        }
    }]
});
assert.eq(res.code, 67);

// invalid m
res = db.runCommand({
    createIndexes: collName,
    indexes:[{
        key: { embeddings: "vector"},
        name: "vector_index",
        vectorSearchDefinition: {
            numDimensions: NumberInt(3),
            similarity: "cosine",
            m: NumberInt(-10)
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
            hnswOptions: {m: NumberInt(-10)}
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
            m: NumberInt(1024000)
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
            hnswOptions: {m: NumberInt(1024000)}
        }
    }]
});
assert.eq(res.code, 51024);

// invalid efConstruction
res = db.runCommand({
    createIndexes: collName,
    indexes:[{
        key: { embeddings: "vector"},
        name: "vector_index",
        vectorSearchDefinition: {
            numDimensions: NumberInt(3),
            similarity: "cosine",
            m: NumberInt(16),
            efConstruction: NumberInt(0)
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
            hnswOptions: {efConstruction: NumberInt(0)}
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
            type: "HNSW_SQ8",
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
            type: "HNSW_PQ8",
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
            type: "HNSW_PQ8",
            pqOptions: {segments: NumberInt(4)}
        }
    }]
});
assert.eq(res.code, 67);

coll.insertOne({_id: 100, embeddings: [0.06, 0.02, 0.03]});
coll.insertOne({_id: 101, embeddings: [0.06, 0.02, 0.03, 0.07]});

/// 'key' should have only one field for vector index
collName = "coll_bug_222";
res = db.runCommand({
    createIndexes: collName,
    indexes:[{
        key: { embeddings: "vector", invalidField: 1},
        name: "vector_index",
        vectorSearchDefinition: {
            numDimensions: NumberInt(3),
            similarity: "cosine"
        }
    }]
});
assert.eq(res.code, ErrorCodes.CannotCreateIndex);

/// 'hnswStats' tests
collName = "vector_index_update_test_cl";
coll = assertDropAndRecreateCollection(db, collName);
res = createVectorIndex(collName);
assert.eq(res.ok, 1);

coll = db.getCollection(collName);
coll.insertMany([
    {_id: 1, embeddings: [0.01, 0.02, 0.03]},
    {_id: 2, embeddings: [0.01, 0.04, 0.03]},
    {_id: 3, embeddings: [0.02, 0.02, 0.03]},
    {_id: 4, embeddings: [0.06, 0.02, 0.03]}
]);
var listRes = listVectorIndexStats(coll, "vector_index");
assert.eq(listRes.length, 1);
assert.hasFields(listRes[0], ['hnswStats']);
var hnswStats = listRes[0]['hnswStats'];
assert.hasFields(hnswStats, ['totalRecords', 'markedDeletedRecords']);
assert.eq(hnswStats['totalRecords'], 4);

// Insert and delete record tests
coll.insertMany([
    {_id: 5, embeddings: [0.06, 0.02, 0.03]},
    {_id: 6, embeddings: [0.07, 0.01, 0.03]},
    {_id: 7, embeddings: [0.06, 0.05, 0.03]},
    {_id: 8, embeddings: "not vector field"},
    {_id: 9, embeddings: [0.06, "abcde", 0.03]},
    {_id: 10, embeddings: [0.06, 0.01, 0.03, 0.05]},
    {_id: 11, embeddings: "not vector field"},
    {_id: 12, embeddings: [0.06, "abcde", 0.03]},
    {_id: 13, embeddings: [0.06, 0.01, 0.03, 0.05]},
]);
coll.deleteMany({_id: 5});
coll.deleteMany({_id: {$gte: 11}});
print(tojson(coll.find().toArray()));
listRes = listVectorIndexStats(coll, "vector_index");
hnswStats = listRes[0]['hnswStats'];
assert.eq(hnswStats['totalRecords'], 7);
assert.eq(hnswStats['markedDeletedRecords'], 1);

// Update record tests
coll.update( {_id: 7 }, {$set: {embeddings: [0.08, 0.01, 0.03]}});
listRes = listVectorIndexStats(coll, "vector_index");
hnswStats = listRes[0]['hnswStats'];
assert.eq(hnswStats['totalRecords'], 8);
assert.eq(hnswStats['markedDeletedRecords'], 2);

coll.update( {_id: 8 }, {$set: {embeddings: [0.08, 0.02, 0.03]}});
listRes = listVectorIndexStats(coll, "vector_index");
hnswStats = listRes[0]['hnswStats'];
assert.eq(hnswStats['totalRecords'], 9);
assert.eq(hnswStats['markedDeletedRecords'], 2);

coll.update( {_id: 9 }, {$set: {embeddings: [0.08, 0.02, 0.03]}});
listRes = listVectorIndexStats(coll, "vector_index");
hnswStats = listRes[0]['hnswStats'];
assert.eq(hnswStats['totalRecords'], 10);
assert.eq(hnswStats['markedDeletedRecords'], 2);

coll.update( {_id: 10 }, {$set: {embeddings: [0.08, 0.02, 0.03]}});
listRes = listVectorIndexStats(coll, "vector_index");
hnswStats = listRes[0]['hnswStats'];
assert.eq(hnswStats['totalRecords'], 11);
assert.eq(hnswStats['markedDeletedRecords'], 2);

coll.update( {_id: 8 }, {$set: {embeddings: "not vector field"}});
listRes = listVectorIndexStats(coll, "vector_index");
hnswStats = listRes[0]['hnswStats'];
assert.eq(hnswStats['totalRecords'], 11);
assert.eq(hnswStats['markedDeletedRecords'], 3);

coll.update( {_id: 9 }, {$set: {embeddings: [0.06, "abcde", 0.03]}});
listRes = listVectorIndexStats(coll, "vector_index");
hnswStats = listRes[0]['hnswStats'];
assert.eq(hnswStats['totalRecords'], 11);
assert.eq(hnswStats['markedDeletedRecords'], 4);

coll.update( {_id: 10 }, {$set: {embeddings: [0.06, 0.01, 0.03, 0.05]}});
listRes = listVectorIndexStats(coll, "vector_index");
hnswStats = listRes[0]['hnswStats'];
assert.eq(hnswStats['totalRecords'], 11);
assert.eq(hnswStats['markedDeletedRecords'], 5);

coll.update( {_id: 8 }, {$set: {embeddings: "still not vector field"}});
coll.update( {_id: 9 }, {$set: {embeddings: [0.06, "abcdefgh", 0.03]}});
coll.update( {_id: 9 }, {$set: {embeddings: [0.06, 0.01, 0.03, 0.06]}});
listRes = listVectorIndexStats(coll, "vector_index");
hnswStats = listRes[0]['hnswStats'];
assert.eq(hnswStats['totalRecords'], 11);
assert.eq(hnswStats['markedDeletedRecords'], 5);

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

}());
