(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

var dbPath = MongoRunner.dataPath + 'original';
var mongod = MongoRunner.runMongod({
    dbpath: dbPath,
});
var port = mongod.port;
var testDB = mongod.getDB('test');
var baseName = "test_restart_sparse";

var collection = assertDropAndRecreateCollection(testDB, baseName);
for (var i = 0; i < 5; i++) {
    var data = createSparseVectorData(10000, i * 10000, 1000, 32);
    assert.commandWorked(collection.insert(data));
}
collection.insert({_id: 50000, a: []});

var cmdRes = testDB.runCommand({
    createIndexes: baseName,
    indexes: [{
        key: {a: "sparseVector"},
        name: "a",
        vectorSearchDefinition:{
            similarity: "cosine",
            type: "HNSW"
        }
    }]
});
assert(cmdRes.ok === 1, tojson(cmdRes));

for (var i = 0; i < 100; ++i) {
    var updateID = Math.floor(Math.random() * 10000);
    var updateData = createSparseVector(1000, 32);
    assert.commandWorked(collection.update({_id: updateID}, {$set: {a: updateData}}));
}

for (var i = 0; i < 100; ++i) {
    var deleteID = Math.floor(Math.random() * 10000) + 10000;
    assert.commandWorked(collection.deleteOne({_id: deleteID}));
}

testSparseSearch(collection, "a", 50101, 10);

var exitCode = MongoRunner.stopMongod(mongod);
assert.eq(0, exitCode, "got unexpected exitCode");

mongod = MongoRunner.runMongod(
    {port: port, restart: true, cleanData: false, dbpath: dbPath});
testDB = mongod.getDB("test");
collection = testDB.getCollection(baseName);
testSparseSearch(collection, "a", 50101, 10);

MongoRunner.stopMongod(mongod);
}());