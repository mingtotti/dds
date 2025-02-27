(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

var coll = assertDropAndRecreateCollection(db, "test_resize");
db.runCommand({
    createIndexes:"test_resize",
    indexes:[{
        key:{a:"vector"},
        name:"a",
        vectorSearchDefinition:{
            numDimensions:NumberInt(128),
            similarity:"cosine"
        }
    }]
});
var data=[]
for(var i=0;i<1000;i++) {
    var vec=[]
    for(var j=0;j<128;j++) {
        vec.push(Math.random())
    }
    data.push({_id:i,a:vec})
}
coll.insert(data);
for(var k=0;k<2;k++) {
    for(var i=0;i<1000;i++) {
        var vec=[]
        for(var j=0;j<128;j++) {
            vec.push(Math.random())
        }
        coll.update({_id:i},{$set:{a:vec}})
    }
}
coll.remove({})
}());