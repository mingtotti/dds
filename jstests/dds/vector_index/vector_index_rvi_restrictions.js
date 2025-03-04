// test for rebuildVectorIndex
(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

var testDB = db.getSiblingDB("test_rvi_restrictions");
testDB.test_rvi.restrictions.drop();
assert.commandFailedWithCode(
    testDB.runCommand({
        rebuildVectorIndex:"test_rvi_restrictions",
        index:"a",
        force:true
    }),
    ErrorCodes.NamespaceNotFound
);
var coll = assertDropAndRecreateCollection(testDB, "test_rvi_restrictions");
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
        testDB.runCommand({
        createIndexes:"test_rvi_restrictions",
        indexes:[{
            key:{a:"vector"},
            name:"a",
            vectorSearchDefinition:{
                numDimensions:NumberInt(128),
                similarity:"cosine",
                type: "HNSW"
            }
        }]
    })
);
assert.commandFailedWithCode(
    testDB.runCommand({
        rebuildVectorIndex:"test_rvi_restrictions",
        index:"b",
        force:true
    }),
    ErrorCodes.IndexNotFound
);
assert.commandFailedWithCode(
    testDB.runCommand({
        rebuildVectorIndex:"test_rvi_restrictions",
    }),
    ErrorCodes.InvalidOptions
);
assert.commandFailedWithCode(
    testDB.runCommand({
        rebuildVectorIndex:"test_rvi_restrictions",
        index:777,
        force:true
    }),
    ErrorCodes.InvalidOptions
);
assert.commandWorked(
    testDB.runCommand({
        rebuildVectorIndex:"test_rvi_restrictions",
        index:"a",
        force:1
    })
);
assert.commandWorked(
    testDB.runCommand({
        rebuildVectorIndex:"test_rvi_restrictions",
        index:"a",
        force:true,
        retrain:1
    })
);

}());