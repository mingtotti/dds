(function() {
"use strict";
load('jstests/vector_index/libs/common.js');

function randomSearch(coll, expectedCount) {
    for (var i = 0; i < 10; i++) {
        var queryVec=[]
        for(var j=0;j<128;j++) {
            queryVec.push(Math.random())
        }
        var res = coll.aggregate([
            {
                $vectorSearch: {
                    queryVector: queryVec,
                    path: "a",
                    index: "a",
                    limit: 10,
                }
            },
            {
                $project: {
                    _id: 1,
                    score: {$meta: "vectorSearchScore"}
                }
            }
        ])
        var arr = res.toArray();
        assert(arr.length == expectedCount, coll.getName() + " length " + arr.length + " expected " + expectedCount);
    }
}

function testMemory(db, indexType) {
    db.adminCommand({
        configureFailPoint: "vectorIndexMemoryReserveFailed",
        mode: 'off'
    });

    var coll = assertDropAndRecreateCollection(db, "test_hnsw_memory");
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

    db.adminCommand({
        configureFailPoint: "vectorIndexMemoryReserveFailed",
        mode: 'alwaysOn'
    });

    var res = db.runCommand({
        createIndexes:"test_hnsw_memory",
        indexes:[{
            key:{a:"vector"},
            name:"a",
            vectorSearchDefinition:{
                numDimensions:NumberInt(128),
                similarity:"cosine",
                type: indexType,
            }
        }]
    });
    assert.eq(res.ok, 0);
    assert.eq(res.code, ErrorCodes.ExceededMemoryLimit);

    db.adminCommand({
        configureFailPoint: "vectorIndexMemoryReserveFailed",
        mode: {skip: 100}
    });

    var res = db.runCommand({
        createIndexes:"test_hnsw_memory",
        indexes:[{
            key:{a:"vector"},
            name:"a",
            vectorSearchDefinition:{
                numDimensions:NumberInt(128),
                similarity:"cosine",
                type: indexType,
            }
        }]
    });
    assert.eq(res.ok, 0);
    assert.eq(res.code, ErrorCodes.CannotCreateIndex);

    db.adminCommand({
        configureFailPoint: "vectorIndexMemoryReserveFailed",
        mode: 'off'
    });

    var res = db.runCommand({
        createIndexes:"test_hnsw_memory",
        indexes:[{
            key:{a:"vector"},
            name:"a",
            vectorSearchDefinition:{
                numDimensions:NumberInt(128),
                similarity:"cosine",
                type: indexType,
            }
        }]
    });
    assert.eq(res.ok, 1);

    db.adminCommand({
        configureFailPoint: "vectorIndexMemoryReserveFailed",
        mode: 'alwaysOn'
    });

    try {
        var data=[]
        for(var i=0;i<1000;i++) {
            var vec=[]
            for(var j=0;j<128;j++) {
                vec.push(Math.random())
            }
            data.push({_id:k*1000+i,a:vec})
        }
        var res = coll.insertMany(data);
    } catch (ex) {
        assert.eq(true, ex instanceof BulkWriteError);
        assert.writeErrorWithCode(ex, ErrorCodes.ExceededMemoryLimit);
    }

    var res = coll.deleteMany({_id: 0});
    assert.commandWorked(res);

    db.adminCommand({
        configureFailPoint: "vectorIndexMemoryReserveFailed",
        mode: 'off'
    });
}

db.adminCommand({setParameter:1, vectorIndexMaxCacheSizeGB: 1});
assert(
    db.serverStatus()["metrics"]["vectorIndex"]["cache"]["maxSizeGB"] == 1,
    "maxSizeGB should be unlimited"
);

db.adminCommand({setParameter:1, vectorIndexMaxCacheSizeGB: 0});
assert(
    db.serverStatus()["metrics"]["vectorIndex"]["cache"]["maxSizeGB"] == "unlimited",
    "maxSizeGB should be unlimited"
);

testMemory(db, "HNSW")
testMemory(db, "HNSW_SQ8")
testMemory(db, "HNSW_PQ8")

}());
