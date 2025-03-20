(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

const st = new ShardingTest(
    {config: 1, shards: 2}
);

var db = st.getDB('test_shard_fusion')
var coll = db.getCollection('test_shard_fusion');
st.shardColl(
    coll,
    {_id:1},
    {_id:500},
    {_id:500}
);
for(var k=0;k<1;k++) {
    var data=[]
    for(var i=0;i<1000;i++) {
        var vec=[]
        for(var j=0;j<128;j++) {
            vec.push(Math.random())
        }
        var svec = createSparseVector(1000, 32);
        data.push({_id:k*1000+i,a:vec,b:svec});
    }
    coll.insert(data);
}
assert.commandWorked(
    db.runCommand({
        createIndexes:"test_shard_fusion",
        indexes:[
            {
                key:{a:"vector"},
                name:"a",
                vectorSearchDefinition:{
                    numDimensions:NumberInt(128),
                    similarity:"cosine",
                    type:"HNSW"
                }
            },
            {
                key:{b:"sparseVector"},
                name:"b",
                vectorSearchDefinition:{
                    similarity:"cosine"
                }
            }
        ]
    })
);

var vec=[]
for(var j=0;j<128;j++) {
    vec.push(Math.random())
}
var svec = createSparseVector(1000, 32);

var res = coll.aggregate([
    {
        $scoreFusion: {inputs: [
            {
                pipeline: [
                    {
                        $vectorSearch: {
                            queryVector: vec,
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
        $rankFusion: {input: {pipelines:{
            dense: [
                {
                    $vectorSearch: {
                        queryVector: vec,
                        numCandidates: 100,
                        index: "a",
                        limit: 10
                    }
                }
            ],
            sparse: [
                {
                    $vectorSearch: {
                        queryVector: svec,
                        numCandidates: 100,
                        index: "b",
                        limit: 10
                    }
                }
            ]
        }}}
    },
    {
        $limit: 10
    }
])
assert(res.toArray().length == 10, coll.getName() + " length " + res.toArray().length);

st.stop();

}());