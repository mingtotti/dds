(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

const testName = "vector_score_fusion";
var testDB = db.getSiblingDB(testName);
var collName = "vector_score_fusion";
var coll = assertDropAndRecreateCollection(testDB, collName);
for(var k=0;k<5;k++) {
    var data=[]
    for(var i=0;i<1000;i++) {
        var vec1=[]
        for(var j=0;j<128;j++) {
            vec1.push(Math.random())
        }
        var vec2=[]
        for(var j=0;j<128;j++) {
            vec2.push(Math.random())
        }
        var svec = createSparseVector(1000, 32);
        data.push({_id:k*1000+i,a:vec1,b:svec,c:vec2});
    }
    coll.insert(data);
}
var cmdRes = testDB.runCommand({
    createIndexes: collName,
    indexes: [
    {
        key: {a:"vector"},
        name: "a",
        vectorSearchDefinition:{
            numDimensions: NumberInt(128),
            similarity: "cosine",
        }
    },
    {
        key: {b:"sparseVector"},
        name: "b",
        vectorSearchDefinition:{
            similarity: "cosine"
        }
    },
    {
        key: {c:"vector"},
        name: "c",
        vectorSearchDefinition:{
            numDimensions: NumberInt(128),
            similarity: "euclidean",
        }
    },
    ]
});
assert(cmdRes.ok === 1, tojson(cmdRes));

var vec1=[]
for(var j=0;j<128;j++) {
    vec1.push(Math.random())
}
var vec2=[]
for(var j=0;j<128;j++) {
    vec2.push(Math.random())
}
var svec = createSparseVector(1000, 32);

var res = coll.aggregate([
    {
        $scoreFusion: {inputs: [
            {
                pipeline: [
                    {
                        $vectorSearch: {
                            queryVector: vec1,
                            numCandidates: 100,
                            index: "a",
                            limit: 10
                        }
                    }
                ]
            },
            {
                pipeline: [
                    {
                        $vectorSearch: {
                            queryVector: svec,
                            numCandidates: 100,
                            index: "b",
                            limit: 10
                        }
                    }
                ]
            }
        ]}
    },
    {
        $limit: 10
    }
])
assert(res.toArray().length == 10, coll.getName() + " length " + res.toArray().length);

var res = coll.aggregate([
    {
        $scoreFusion: {inputs: [
            {
                pipeline: [
                    {
                        $vectorSearch: {
                            queryVector: vec1,
                            numCandidates: 100,
                            index: "a",
                            limit: 10
                        }
                    }
                ]
            },
            {
                pipeline: [
                    {
                        $vectorSearch: {
                            queryVector: svec,
                            numCandidates: 100,
                            index: "b",
                            limit: 10
                        }
                    }
                ]
            },
            {
                pipeline: [
                    {
                        $setMetadata: {
                            score: { $cosineDistance: ["$c", vec2] }
                        }
                    },
                    {
                        $sort: {
                            score: 1
                        }
                    },
                    {
                        $limit: 10
                    }
                ]
            }
        ]}
    },
    {
        $limit: 10
    }
])
assert(res.toArray().length == 10, coll.getName() + " length " + res.toArray().length);

}());