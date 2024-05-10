(function() {
    "use strict";
    load('jstests/vector_index/libs/common.js');
    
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
// create vector index on records with no vector index field is not allowed
res = createVectorIndex(collName);
assert.eq(res.code, ErrorCodes.CannotCreateIndex);

coll.deleteMany({});
coll.insertMany([
    {_id: 1, embeddings: [0.01, 0.02, 0.03]},
    {_id: 2, embeddings: [0.01, 0.04, 0.03]},
    {_id: 3, embeddings: [0.02, 0.02, 0.03]},
    {_id: 4, embeddings: [0.06, 0.02, 0.03]},
    {_id: 5, embeddings: [0.06, "abc", 0.03]}
]);
// vector index field must be an array of float
res = createVectorIndex(collName);
assert.eq(res.code, ErrorCodes.CannotCreateIndex);

coll.deleteOne({_id:5});
res = createVectorIndex(collName);
assert.eq(res.ok, 1);

expectedData = [{_id: 1}, {_id: 3}, {_id: 2}, {_id: 4}];
testSearchKnnWithOutSortedID(coll, searchVec, "embeddings", "vector_index", expectedData);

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

var expectedErrmsg = "Field embeddings not found in record";
// Insert records with no vector index field is not allowed
try {
    coll.insertOne({_id: 10, abc: [0.06, "abc", 0.03]});
} catch (e) {
    res = e;
}
assert.eq(res.errmsg, expectedErrmsg);

expectedErrmsg="1: \"abc\" is not a number"
try {
    coll.insertOne({_id: 10, embeddings: [0.06, "abc", 0.03]});
} catch (e) {
    res = e;
}
assert.eq(res.errmsg, expectedErrmsg);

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

coll.insertOne({_id: 10, embeddings: [0.06, 0.02, 0.03]});
coll.insertOne({_id: 11, embeddings: [0.06, 0.02, 0.03, 0.07]});

/// 'key' should have only one field for vector index
collName = "coll_bug_222";
res = db.runCommand({
    createIndexes: collName,
    indexes:[{
        key: { embeddings: 1, invalidField: 1},
        name: "vector_index",
        vectorSearchDefinition: {
            numDimensions: NumberInt(3),
            similarity: "cosine"
        }
    }]
});
assert.eq(res.code, ErrorCodes.CannotCreateIndex);
}());