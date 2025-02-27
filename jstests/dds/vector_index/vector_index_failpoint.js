(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');
var searchVec = [1.01, 2.01, 3.01];
var expectedData = [{_id: 1}, {_id: 2}, {_id: 3}, {_id: 4}];
var coll = assertDropAndRecreateCollection(db, "test_failpoint");
coll.insertMany([
    {_id: 1, embeddings: [0.01, 0.02, 0.03]},
    {_id: 2, embeddings: [0.01, 0.04, 0.03]},
    {_id: 3, embeddings: [0.02, 0.02, 0.03]},
    {_id: 4, embeddings: [0.06, 0.02, 0.03]}
]);


// Create index reliability test
db.adminCommand({
    configureFailPoint: "buildingVectorIndex",
    mode: { times: 1 }
});
// Should be failed when buildingVectorIndex is set
var res = db.runCommand({
    createIndexes:"test_failpoint",
    indexes:[{
        key:{embeddings:"vector"},
        name:"vector_index",
        vectorSearchDefinition:{
            numDimensions:NumberInt(3),
            similarity:"cosine"
        }
    }]
});
assert.eq(ErrorCodes.CannotCreateIndex, res.code);
// Should success
db.runCommand({
    createIndexes: "test_failpoint",
    indexes:[{
        key:{embeddings:"vector"},
        name:"vector_index",
        vectorSearchDefinition:{
            numDimensions:NumberInt(3),
            similarity:"cosine"
        }
    }]
});


// Insert reliability test
var expectedErrmsg = "FailPoint on afterInsertHNSWVectorIndex";
var errmsg = "";
db.adminCommand({
    configureFailPoint: "afterInsertHNSWVectorIndex",
    mode: { times: 1 }
});
try {
    var res = coll.insert({_id: 5, embeddings: [0.01, 0.04, 0.03]});
    errmsg = res.getWriteError().errmsg;
} catch(e) {
    print(e);
}
assert.eq(errmsg, expectedErrmsg);
testSearchKnn(coll, searchVec, "embeddings", "vector_index", expectedData);


// Remove reliability test
expectedErrmsg = "FailPoint on afterRemoveHNSWVectorIndex";
db.adminCommand({
    configureFailPoint: "afterRemoveHNSWVectorIndex",
    mode: { times: 1 }
});
try {
    coll.deleteOne({_id:2});
} catch (e) {
    errmsg = e.errmsg;
}
assert.eq(errmsg, expectedErrmsg);
var expectedData = [ {_id:1}, {_id:2}, {_id: 3}, {_id: 4}];
testSearchKnn(coll, searchVec, "embeddings", "vector_index", expectedData);


// Update reliability test
expectedErrmsg = "FailPoint on afterUpdateHNSWVectorIndex";
db.adminCommand({
    configureFailPoint: "afterUpdateHNSWVectorIndex",
    mode: { times: 1 }
});
try {
    coll.updateOne({_id: 2}, {$set: { embeddings: [ 0.06, 0.02, 0.05 ]}});
} catch (e) {
    errmsg = e.errmsg;
}
assert.eq(errmsg, expectedErrmsg);
var expectedData = [ {_id:1}, {_id:2}, {_id: 3}, {_id: 4}];
testSearchKnn(coll, searchVec, "embeddings", "vector_index", expectedData);
}());