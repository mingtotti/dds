(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

var coll = assertDropAndRecreateCollection(db, "test_create_ivf");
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
    createIndexes:"test_rebuild_ivf",
    indexes:[{
        key:{a:"vector"},
        name:"a",
        vectorSearchDefinition:{
            numDimensions:NumberInt(128),
            similarity:"cosine",
            type: "IVF",
            ivfOptions: {
                nlist: NumberInt(64),
            }
        }
    }]
});
assert(cmdRes.ok === 1, tojson(cmdRes));
cmdRes = db.runCommand({dropIndexes: "test_rebuild_ivf", index: "a"});
assert(cmdRes.ok === 1, tojson(cmdRes));

var cmdRes = db.runCommand({
    createIndexes:"test_rebuild_ivf",
    indexes:[{
        key:{a:"vector"},
        name:"a",
        vectorSearchDefinition:{
            numDimensions:NumberInt(128),
            similarity:"cosine",
            type: "IVF",
            ivfOptions: {
                nlist: NumberInt(64),
                trainSize: NumberInt(0),
            }
        }
    }]
});
assert(cmdRes.ok === 1, tojson(cmdRes));
cmdRes = db.runCommand({dropIndexes: "test_rebuild_ivf", index: "a"});
assert(cmdRes.ok === 1, tojson(cmdRes));

cmdRes = db.runCommand({
    createIndexes:"test_rebuild_ivf",
    indexes:[{
        key:{a:"vector"},
        name:"a",
        vectorSearchDefinition:{
            numDimensions:NumberInt(128),
            similarity:"cosine",
            type: "IVF",
            ivfOptions: {
                nlist: NumberInt(64),
                trainSize: NumberInt(1000),
            }
        }
    }]
});
assert(cmdRes.ok === 1, tojson(cmdRes));
cmdRes = db.runCommand({dropIndexes: "test_rebuild_ivf", index: "a"});
assert(cmdRes.ok === 1, tojson(cmdRes));

cmdRes = db.runCommand({
    createIndexes:"test_rebuild_ivf",
    indexes:[{
        key:{a:"vector"},
        name:"a",
        vectorSearchDefinition:{
            numDimensions:NumberInt(128),
            similarity:"cosine",
            type: "IVF",
            ivfOptions: {
                nlist: NumberInt(64),
                trainSize: NumberInt(10),
            }
        }
    }]
});
assert(cmdRes.ok === 1, tojson(cmdRes));
cmdRes = db.runCommand({dropIndexes: "test_rebuild_ivf", index: "a"});
assert(cmdRes.ok === 1, tojson(cmdRes));

}());
