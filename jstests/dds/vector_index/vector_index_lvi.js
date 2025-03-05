(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

const testName = "vector_lvi";
const vecTypes = ["HNSW", "HNSW_SQ8", "HNSW_PQ8", "IVF", "IVF_SQ8", "IVF_PQ8"];

var testDB = db.getSiblingDB(testName);
var collections = []
for (let vecType of vecTypes) {
    var collName = testName + "_" + vecType.toLowerCase();
    var c = assertDropAndRecreateCollection(testDB, collName);
    collections.push(c);
    for(var k=0;k<5;k++) {
        var data=[]
        for(var i=0;i<1000;i++) {
            var vec=[]
            for(var j=0;j<128;j++) {
                vec.push(Math.random())
            }
            data.push({_id:k*1000+i,a:vec})
        }
        c.insert(data);
    }
    var cmdRes = testDB.runCommand({
        createIndexes: collName,
        indexes: [{
            key: {a:"vector"},
            name: "a",
            vectorSearchDefinition:{
                numDimensions: NumberInt(128),
                similarity: "cosine",
                type: vecType,
            }
        }]
    });
    assert(cmdRes.ok === 1, tojson(cmdRes));
}

var c = assertDropAndRecreateCollection(testDB, testName + "_sparse");
collections.push(c);
for(var i=0;i<5;i++) {
    var data = createSparseVectorData(1000, i * 1000, 1000, 32);
    assert.commandWorked(c.insert(data));
}
var cmdRes = testDB.runCommand({
    createIndexes: testName + "_sparse",
    indexes: [{
        key: {a:"sparseVector"},
        name: "a",
        vectorSearchDefinition:{
            similarity:"cosine",
            type:"HNSW"
        }
    }]
});
assert(cmdRes.ok === 1, tojson(cmdRes));

var c = assertDropAndRecreateCollection(testDB, testName + "_sparse_normalize");
collections.push(c);
for(var i=0;i<5;i++) {
    var data = createSparseVectorData(1000, i * 1000, 1000, 32);
    assert.commandWorked(c.insert(data));
}
var cmdRes = testDB.runCommand({
    createIndexes: testName + "_sparse_normalize",
    indexes: [{
        key: {a:"sparseVector"},
        name: "a",
        vectorSearchDefinition:{
            similarity:"cosine",
            type:"HNSW",
            normalize: true
        }
    }]
});
assert(cmdRes.ok === 1, tojson(cmdRes));

var res = testDB.aggregate([
    {$listVectorIndexes:1},
    {$match:{ns: {$regex:"^"+testName+"."+testName+"_"}}}
]).toArray();
assert.eq(res.length, collections.length);

}());