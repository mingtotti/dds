// test for rebuildVectorIndex
(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

const st = new ShardingTest(
    {config: 1, shards: 2}
);

var db = st.getDB('test_lvi_shard')
var coll = db.getCollection('test_lvi_hnsw');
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
        data.push({_id:k*1000+i,a:vec})
    }
    coll.insert(data);
}
assert.commandWorked(
    db.runCommand({
        createIndexes:"test_lvi_hnsw",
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

var res = db.aggregate([{$listVectorIndexes:1}]).toArray();
assert.eq(res.length, 2);

st.stop();

}());