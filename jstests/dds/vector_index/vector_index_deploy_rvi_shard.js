// test for rebuildVectorIndex
(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

const st = new ShardingTest(
    {config: 1, shards: 1}
);

var db = st.getDB('test_rvi_shard');
var coll = assertDropAndRecreateCollection(db, "test_rvi_hnsw");
for(var k=0;k<1;k++) {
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
assert.commandWorked(
    db.runCommand({
        createIndexes:"test_rvi_hnsw",
        indexes:[{
            key:{a:"vector"},
            name:"a",
            vectorSearchDefinition:{
                numDimensions:NumberInt(128),
                similarity:"cosine",
                type:"HNSW"
            }
        }]
    })
);
assert.commandFailedWithCode(
    db.runCommand({
        rebuildVectorIndex:"test_rvi_hnsw",
        index:"a"
    }),
    ErrorCodes.CommandNotFound
);

st.stop();

}());