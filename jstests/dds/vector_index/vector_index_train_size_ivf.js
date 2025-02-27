(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

var coll = assertDropAndRecreateCollection(db, "test_train_size_pq");
for(var k=0;k<50;k++) {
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
    createIndexes:"test_train_size_pq",
    indexes:[{
        key:{a:"vector"},
        name:"a",
        vectorSearchDefinition:{
            numDimensions:NumberInt(128),
            similarity:"cosine",
            type: "IVF_PQ8",
            ivfOptions: {
                trainSize: NumberInt(0),
            },
            pqOptions: {
                segments: NumberInt(8),
                trainSize: NumberInt(0),
            }
        }
    }]
});
assert(cmdRes.ok === 1, tojson(cmdRes));
testPQStats(coll, "a", 8, 256);
cmdRes = db.runCommand({dropIndexes: "test_train_size_pq", index: "a"});
assert(cmdRes.ok === 1, tojson(cmdRes));

var cmdRes = db.runCommand({
    createIndexes:"test_train_size_pq",
    indexes:[{
        key:{a:"vector"},
        name:"a",
        vectorSearchDefinition:{
            numDimensions:NumberInt(128),
            similarity:"cosine",
            type: "IVF_PQ8",
            ivfOptions: {
                trainSize: NumberInt(1000),
            },
            pqOptions: {
                segments: NumberInt(8),
                trainSize: NumberInt(1000),
            }
        }
    }]
});
assert(cmdRes.ok === 1, tojson(cmdRes));
testPQStats(coll, "a", 8, 256);
cmdRes = db.runCommand({dropIndexes: "test_train_size_pq", index: "a"});
assert(cmdRes.ok === 1, tojson(cmdRes));

var cmdRes = db.runCommand({
    createIndexes:"test_train_size_pq",
    indexes:[{
        key:{a:"vector"},
        name:"a",
        vectorSearchDefinition:{
            numDimensions:NumberInt(128),
            similarity:"cosine",
            type: "IVF_PQ8",
            ivfOptions: {
                trainSize: NumberInt(0),
            },
            pqOptions: {
                segments: NumberInt(8),
                trainSize: NumberInt(1000),
            }
        }
    }]
});
assert(cmdRes.ok === 1, tojson(cmdRes));
testPQStats(coll, "a", 8, 256);
cmdRes = db.runCommand({dropIndexes: "test_train_size_pq", index: "a"});
assert(cmdRes.ok === 1, tojson(cmdRes));

}());
