(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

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

function testResize(db, indexType) {
    var coll = assertDropAndRecreateCollection(db, "test_insert_large");

    db.runCommand({
        createIndexes:"test_insert_large",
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

    testHNSWResizeStats(coll, "a", 50*1000, 32*1024*2, 0)

    for(var k=0;k<50;k++) {
        var data=[]
        for(var i=0;i<1000;i++) {
            var vec=[]
            for(var j=0;j<128;j++) {
                vec.push(Math.random())
            }
            data.push({_id:k*1000+i+50000,a:vec})
        }
        coll.insert(data);
    }

    testHNSWResizeStats(coll, "a", 100*1000, 32*1024*4, 0)

    randomSearch(coll, 10)

    // continue update
    for(var k=0;k<16;k++) {
        for(var i=0;i<1000;i++) {
            var vec=[]
            for(var j=0;j<128;j++) {
                vec.push(Math.random())
            }
            coll.update({_id:i},{$set:{a:vec}})
        }
    }

    testHNSWResizeStats(coll, "a", 116*1000, 32*1024*4, 16*1000)

    for (var k=50;k<66;k++) {
        var vec=[]
        for(var j=0;j<128;j++) {
            vec.push(Math.random())
        }
        coll.updateMany({_id:{$gte:k*1000, $lt:k*1000+1000}},{$set:{a:vec}})
    }

    testHNSWResizeStats(coll, "a", 132*1000, 32*1024*5, 32*1000)

    // random update
    for(var k=0;k<32;k++) {
        for(var i=0;i<1000;i++) {
            var vec=[]
            for(var j=0;j<128;j++) {
                vec.push(Math.random())
            }
            var id = NumberInt(Math.round(Math.random()*50000))
            coll.update({_id:id},{$set:{a:vec}})
        }
    }

    testHNSWResizeStats(coll, "a", 164*1000, 32*1024*6, 64*1000)

    randomSearch(coll, 10)

    // random remove
    var idSet = new Set()
    for(var k=0;k<16;k++) {
        for(var i=0;i<1000;i++) {
            var id = 0
            while(true) {
                id = Math.round(Math.random()*50000)
                if (idSet.has(id)) {
                    continue
                }
                idSet.add(id)
                break
            }
            var res = coll.remove({_id:NumberInt(id)})
            assert.eq(res.nRemoved, 1, "remove failed " + id)
        }
    }

    testHNSWResizeStats(coll, "a", 164*1000, 32*1024*6, 80*1000)

    // continue remove
    for(var k=80;k<96;k++) {
        for(var i=0;i<1000;i++) {
            coll.remove({_id:k*1000+i})
        }
    }

    for(var k=60;k<76;k++) {
        coll.deleteMany({_id:{$gte:k*1000, $lt:k*1000+1000}})
    }

    testHNSWResizeStats(coll, "a", 164*1000, 32*1024*6, 112*1000)

    randomSearch(coll, 10)

    coll.remove({})
    testHNSWResizeStats(coll, "a", 164*1000, 32*1024*6, 164*1000)

    randomSearch(coll, 0)

    // for(var k=0;k<50;k++) {
    //     var data=[]
    //     for(var i=0;i<1000;i++) {
    //         var vec=[]
    //         for(var j=0;j<128;j++) {
    //             vec.push(Math.random())
    //         }
    //         data.push({_id:k*1000+i,a:vec})
    //     }
    //     coll.insert(data);
    // }

    // testHNSWResizeStats(coll, "a", 214*1000, 32*1024*7, 164*1000)
}

testResize(db, "HNSW")
testResize(db, "HNSW_SQ8")

}());
