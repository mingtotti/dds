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
    var coll = assertDropAndRecreateCollection(db, "test_random_large");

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

    db.runCommand({
        createIndexes:"test_random_large",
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

    for(var k=50;k<100;k++) {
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

    for(var k=0;k<10000;k++) {
        var type = Math.floor(Math.random()*3)
        if (type == 0) {
            var idx = Math.floor(Math.random()*idSet.size)
            var itr = idSet.keys()
            while(idx>0) {
                itr.next()
                --idx
            }
            var id = itr.next()["value"]
            idSet.delete(id)
            var data=[]
            var vec=[]
            for(var j=0;j<128;j++) {
                vec.push(Math.random())
            }
            var res = coll.insert({_id:NumberInt(id), a:vec});
            assert.eq(res.nInserted, 1, "insert failed " + id)
        } else if (type == 1) {
            var id = 0
            while(true) {
                id = Math.floor(Math.random()*100000)
                if (idSet.has(id)) {
                    continue
                }
                break
            }
            var vec=[]
            for(var j=0;j<128;j++) {
                vec.push(Math.random())
            }
            var res = coll.update({_id:NumberInt(id)},{$set:{a:vec}})
            assert.eq(res.nMatched, 1, "update failed " + id)
        } else if (type == 2) {
            var id = 0
            while(true) {
                id = Math.floor(Math.random()*100000)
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

    randomSearch(coll, 10)
}

testResize(db, "HNSW")
testResize(db, "HNSW_SQ8")
testResize(db, "HNSW_PQ8")

}());
