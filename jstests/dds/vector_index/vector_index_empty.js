(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

const testName = "vector_index_empty";
const vecTypes = ["HNSW", "HNSW_SQ8", "HNSW_PQ8", "IVF", "IVF_SQ8", "IVF_PQ8"];

var coll = []
for (let vecType of vecTypes) {
    var collName = testName + vecType.toLowerCase();
    coll.push(assertDropAndRecreateCollection(db, collName));
    var cmdRes = db.runCommand({
        createIndexes: collName,
        indexes: [{
            key: {a:"vector"},
            name: "a",
            vectorSearchDefinition:{
                numDimensions: NumberInt(128),
                similarity: "cosine",
                type: vecType,
            }
        }]
    });
    assert(cmdRes.ok === 1, tojson(cmdRes));
}

var vec=[]
for(var j=0;j<128;j++) {
    vec.push(Math.random())
}
for (let c of coll) {
    // wait index build
    waitBuildDone(c, "a", 30);
    // validate
    res = assert.commandWorked(c.validate());
    assert(res.valid, "collection: " + c.getName() + " is invalid: " + tojson(res));
    // search
    var res = c.aggregate([
    {
        $vectorSearch: {
            queryVector: vec,
            path: "a",
            numCandidates: 10,
            index: "a",
            limit: 10
        }
    }])
    assert(res.toArray().length == 0);
    // test stats
    if (c.getName().includes("hnsw")) {
        testHNSWStats(c, "a", 0);
    }
    if (c.getName().includes("ivf")) {
        testIVFStats(c, "a", 0, 1);
    }
    if (c.getName().includes("pq")) {
        testPQStats(c, "a", 8, 1);
    }
    if (c.getName().includes("hnsw")) {
        testHNSWLevelsStats(c, "a", 0, 1, 0);
        c.insert({a:vec});
        testHNSWLevelsStats(c, "a", 0, 1, 1);
    }
}

}());