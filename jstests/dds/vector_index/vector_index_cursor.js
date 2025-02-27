(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

var coll = assertDropAndRecreateCollection(db, "test_cursor");
for(var k=0;k<5;k++) {
    var data=[]
    for(var i=0;i<1000;i++) {
        var vec=[]
        for(var j=0;j<128;j++) {
            vec.push(Math.random())
        }
        data.push({_id:k*1000+i,a:vec})
    }
    coll.insert(data);
}
var cmdRes = db.runCommand({
    createIndexes:"test_cursor",
    indexes:[{
        key:{a:"vector"},
        name:"a",
        vectorSearchDefinition:{
            numDimensions:NumberInt(128),
            similarity:"cosine"
        }
    }]
});
assert(cmdRes.ok === 1, tojson(cmdRes));

var res = coll.aggregate([
{
    $vectorSearch: {
        queryVector: vec,
        path: "a",
        index: "a",
        limit: 200
    }
}])
assert(res.toArray().length == 200);

res = coll.aggregate([
{
    $vectorSearch: {
        queryVector: vec,
        path: "a",
        index: "a",
        limit: 200
    }
}], {cursor: {batchSize: 1}})
assert(res.toArray().length == 200);

res = coll.aggregate([
{
    $vectorSearch: {
        queryVector: vec,
        path: "a",
        index: "a",
        limit: 200
    }
}], {cursor: {batchSize: 200}})
assert(res.toArray().length == 200);

res = coll.aggregate([
{
    $vectorSearch: {
        queryVector: vec,
        path: "a",
        index: "a",
        limit: 200
    }
}], {cursor: {batchSize: 300}})
assert(res.toArray().length == 200);

}());