load('jstests/aggregation/extras/utils.js');
load("jstests/libs/collection_drop_recreate.js");

function testSearchKnn(coll, vec, path, index, expected_data) {
    var res = coll.aggregate([
        {
            $vectorSearch: {
                queryVector: vec,
                path: path,
                numCandidates: expected_data.length*10,
                index: index,
                limit: expected_data.length
            }
        },
        {
            $project: {_id:1}
        },
        {
            $sort: {_id:1}
        }]).toArray();
    var found = arrayEq(res, expected_data);
    var exactres;
    if (!found && coll.getName().includes("PQ8")) {
        exactres = coll.aggregate([
            {
                $vectorSearch: {
                    queryVector: vec,
                    path: path,
                    index: index,
                    limit: 10,
                    exact: true
                }
            },
            {
                $project: {
                    _id:1,
                    score: {$meta: "vectorSearchScore"}
                }
            }]).toArray();
        for (let i = 0; i < exactres.length; i++) {
            assert(
                exactres[i].score > 0.5 && exactres[i].score <1.5,
                coll.getName() + " score " + exactres[i].score
            );
            if (exactres[i]._id == expected_data[0]._id) {
                found = true;
                break;
            }
        }
    }
    assert(found,
        "collection: " + coll.getName() + " expected: " + tojson(expected_data) + " got: " + tojson(res) + " exact: " + tojson(exactres)
    );
}

function testSearchKnnWithOutSortedID(coll, vec, path, index, expected_data) {
    var res = coll.aggregate([
        {
            $vectorSearch: {
                queryVector: vec,
                path: path,
                numCandidates: expected_data.length*10,
                index: index,
                limit: expected_data.length
            }
        },
        {
            $project: {_id:1}
        }
    ]).toArray();
    assert(
        orderedArrayEq(res, expected_data),
        "collection: " + coll.getName() + " expected: " + tojson(expected_data) + " got: " + tojson(res)
    );
}

function listVectorIndexStats(coll, vectorIndexName) {
    return coll.aggregate([
        {
            $indexStats:
            {
            }
        },
        {
            $match:
            {
                "name": vectorIndexName
            }
        }
    ]).toArray();
}

function createVectorSearchIndex(db, coll, dimension, similarity, type = "HNSW") {
    var res = db.runCommand({
        createIndexes:coll.getName(),
        indexes:[{
            key:{a:"vector"},
            name:"a",
            vectorSearchDefinition:{
                numDimensions:dimension,
                similarity:similarity,
                type: type
            }
        }]
    })
    assert(res.ok === 1, tojson(res));
}

function testSearchKnnBF(coll, vec, path, index, expected_data) {
    var res = coll.aggregate([
        {
            $vectorSearch: {
                queryVector: vec,
                path: path,
                numCandidates: expected_data.length,
                index: index,
                limit: expected_data.length,
                bruteForce: true
            }
        },
        {
            $project: {_id:1}
        }]).toArray();
    assert(orderedArrayEq(res, expected_data));
}

function testSearchKnnExact(coll, vec, path, index, expected_data) {
    var res = coll.aggregate([
        {
            $vectorSearch: {
                queryVector: vec,
                path: path,
                numCandidates: expected_data.length,
                index: index,
                limit: expected_data.length,
                exact: true
            }
        },
        {
            $project: {_id:1}
        }]).toArray();
    assert(orderedArrayEq(res, expected_data));
}

function _testSearchKnnFilter(
    coll,
    vec,
    path,
    index,
    filter,
    limit,
    numCandidates,
    exact,
    expected_data
) {
    if (limit == null) {
        limit = expected_data.length;
    }
    if (numCandidates == null) {
        numCandidates = expected_data.length;
    }
    var res = coll.aggregate([
        {
            $vectorSearch: {
                queryVector: vec,
                path: path,
                numCandidates: numCandidates,
                index: index,
                limit: limit,
                filter: filter,
                exact: exact
            }
        },
        {
            $sort: {_id:1}
        },
        {
            $project: {_id:1}
        },
    ]).toArray();
    assert(orderedArrayEq(res, expected_data), "collection: " + coll.getName() + " expected: " + tojson(expected_data) + " got: " + tojson(res));
}

function testSearchKnnFilter(
    coll,
    vec,
    path,
    index,
    filter,
    expected_data
) {
    _testSearchKnnFilter(coll, vec, path, index, filter, null, null, false, expected_data);
    _testSearchKnnFilter(coll, vec, path, index, filter, null, null, true, expected_data);
    if (expected_data.length < 16) {
        _testSearchKnnFilter(coll, vec, path, index, filter, 16, 32, false, expected_data);
        _testSearchKnnFilter(coll, vec, path, index, filter, 16, 32, true, expected_data);
    }
}

function _test_curd(
    db,
    type,
    normalize,
    quantize,
    dataset,
    dim,
    sim,
    embedded
) {
    var collname = "test_" + sim + "_" + type + "_" + dim;
    if (normalize) {
        collname += "_norm";
    }
    if (quantize != null) {
        collname += "_" + quantize;
    }
    var coll = assertDropAndRecreateCollection(db, collname);
    for (let insert of dataset.insert_before) {
        if (embedded) {
            var data = {_id: insert._id, a: {b: insert.a.slice(0, dim)}};
            coll.insert(data);
        } else {
            var data = {_id: insert._id, a: insert.a.slice(0, dim)};
            coll.insert(data);
        }
    }
    var def = {}
    if (embedded) {
        def = {
            key:{"a.b":"vector"},
            name:"a",
            vectorSearchDefinition:{
                numDimensions:NumberInt(dim),
                similarity:sim,
            }
        };
    } else {
        def = {
            key:{a:"vector"},
            name:"a",
            vectorSearchDefinition:{
                numDimensions:NumberInt(dim),
                similarity:sim,
            }
        };
    }
    if (normalize) {
        def.vectorSearchDefinition.normalize = normalize;
    }
    if (quantize != null) {
        def.vectorSearchDefinition.type = type + "_" + quantize;
    } else {
        def.vectorSearchDefinition.type = type;
    }
    var cmdRes = db.runCommand({
        createIndexes:collname,
        indexes:[def]
    });
    assert(cmdRes.ok === 1, tojson(cmdRes));
    for (let insert of dataset.insert_after) {
        if (embedded) {
            var data = {_id: insert._id, a: {b: insert.a.slice(0, dim)}};
            coll.insert(data);
        } else {
            var data = {_id: insert._id, a: insert.a.slice(0, dim)};
            coll.insert(data);
        }
    }
    for (let query of dataset.query_after_insert) {
        var vec = query.a.slice(0, dim);
        testSearchKnn(coll, vec, "a", "a", [{_id:query._id}]);
    }
    for (let remove of dataset.remove_after) {
        coll.remove({_id:remove._id});
    }
    for (let query of dataset.query_after_remove) {
        var vec = query.a.slice(0, dim);
        testSearchKnn(coll, vec, "a", "a", [{_id:query._id}]);
    }
    for (let update of dataset.update_after) {
        var vec = update.a.slice(0, dim);
        if (embedded) {
            coll.update({_id:update._id}, {$set:{a:{b:vec}}});
        } else {
            coll.update({_id:update._id}, {$set:{a:vec}});
        }
    }
    for (let query of dataset.query_after_update) {
        var vec = query.a.slice(0, dim);
        testSearchKnn(coll, vec, "a", "a", [{_id:query._id}]);
    }
}

function _normalize(vec, dim) {
    var res = []
    var norm = 0;
    for (let i = 0; i < dim; i++) {
        norm += vec[i] * vec[i];
    }
    norm = Math.sqrt(norm);
    for (let i = 0; i < dim; i++) {
        res[i] = vec[i] / norm;
    }
    return res;
}

function test_curd(
    db,
    dataset,
    type,
    dim,
    sim,
    mustNormalize,
    quantizers,
) {
    if (!mustNormalize) {
        _test_curd(db, type, false, null, dataset, dim, sim, false);
        _test_curd(db, type, false, null, dataset, dim, sim, true);
    }
    _test_curd(db, type, true, null, dataset, dim, sim, false);
    _test_curd(db, type, true, null, dataset, dim, sim, true);
    for (let quantizer of quantizers) {
        _test_curd(db, type, true, quantizer, dataset, dim, sim, false);
        _test_curd(db, type, true, quantizer, dataset, dim, sim, true);
    }

    var norm_dataset = {
        insert_before: [],
        insert_after: [],
        query_after_insert: [],
        remove_after: [],
        query_after_remove: [],
        update_after: [],
        query_after_update: [],
    }
    for (let insert of dataset.insert_before) {
        norm_dataset.insert_before.push({_id:insert._id, a:_normalize(insert.a, dim)});
    }
    for (let insert of dataset.insert_after) {
        norm_dataset.insert_after.push({_id:insert._id, a:_normalize(insert.a, dim)});
    }
    for (let query of dataset.query_after_insert) {
        norm_dataset.query_after_insert.push({_id:query._id, a:query.a});
    }
    for (let remove of dataset.remove_after) {
        norm_dataset.remove_after.push({_id:remove._id});
    }
    for (let query of dataset.query_after_remove) {
        norm_dataset.query_after_remove.push({_id:query._id, a:query.a});
    }
    for (let update of dataset.update_after) {
        norm_dataset.update_after.push({_id:update._id, a:_normalize(update.a, dim)});
    }
    for (let query of dataset.query_after_update) {
        norm_dataset.query_after_update.push({_id:query._id, a:query.a});
    }
    _test_curd(db, type, false, null, norm_dataset, dim, sim, false);
    _test_curd(db, type, false, null, norm_dataset, dim, sim, true);
    _test_curd(db, type, true, null, norm_dataset, dim, sim, false);
    _test_curd(db, type, true, null, norm_dataset, dim, sim, true);
    for (let quantizer of quantizers) {
        _test_curd(db, type, true, quantizer, norm_dataset, dim, sim, false);
        _test_curd(db, type, true, quantizer, norm_dataset, dim, sim, true);
    }
}

function waitBuildDone(coll, indexName, timeout) {
    var waitTime = timeout;
    while (waitTime > 0 || timeout < 0) {
        var res = coll.aggregate([
            {
                $indexStats: {}
            },
            {
                $match: {
                    name: indexName
                }
            }
        ]).toArray();
        assert.eq(res.length, 1);
        if (res[0].building) {
            print(tojson(res));
            print("Index building in progress, waiting for 1s");
            sleep(1000);
            if (timeout > 0) {
                waitTime -= 1;
                assert(waitTime > 0, "Index building timeout");
            }
            continue;
        }
        break;
    }
}

function waitHNSWBuildStart(coll, indexName, expectedRecords, timeout) {
    var waitTime = timeout;
    while (waitTime > 0 || timeout < 0) {
        var res = coll.aggregate([
            {
                $indexStats: {}
            },
            {
                $match: {
                    name: indexName
                }
            }
        ]).toArray();
        if (res.length == 0) {
            sleep(1000);
            if (timeout > 0) {
                waitTime -= 1;
                assert(waitTime > 0, "Index build starting timeout");
            }
            continue;
        }
        if (res[0]["hnswStats"]["totalRecords"] < expectedRecords) {
            sleep(1000);
            if (timeout > 0) {
                waitTime -= 1;
                assert(waitTime > 0, "Index build started with expected records timeout");
            }
            continue;
        }
        break;
    }
}

function testIVFStats(coll, indexName, expectedRecords, expectedNlist) {
    var res = coll.aggregate([
        {
            $indexStats: {}
        },
        {
            $match: {
                name: indexName
            }
        }
    ]).toArray();
    assert(
        res.length == 1,
        "collection: " + coll.getName() + " index: " + indexName + " not found"
    );
    assert(
        res[0]["ivfStats"]["totalRecords"] == expectedRecords,
        "collection: " + coll.getName() + " index: " + indexName + " totalRecords: " + res[0]["ivfStats"]["totalRecords"] + " result: " + tojson(res)
    );
    assert(
        res[0]["ivfStats"]["nlist"] == expectedNlist,
        "collection: " + coll.getName() + " index: " + indexName + " nlist: " + res[0]["ivfStats"]["nlist"] + " result: " + tojson(res)
    );
}

function testHNSWStats(coll, indexName, expectedRecords, ohterExepected, storageFormat) {
    var res = coll.aggregate([
        {
            $indexStats: {}
        },
        {
            $match: {
                name: indexName
            }
        }
    ]).toArray();
    assert(
        res.length == 1,
        "collection: " + coll.getName() + " index: " + indexName + " not found"
    );
    assert(
        res[0]["hnswStats"]["totalRecords"] == expectedRecords,
        "collection: " + coll.getName() + " index: " + indexName + " totalRecords: " + res[0]["hnswStats"]["totalRecords"] + " result: " + tojson(res)
    );
    if (ohterExepected != null) {
        // for each key in otherExpected, check if the value is equal to the value in the stats
        for (var key in ohterExepected) {
            assert(
                res[0]["hnswStats"][key] == ohterExepected[key],
                "collection: " + coll.getName() + " index: " + indexName + " " + key + ": " + res[0]["hnswStats"][key] + " result: " + tojson(res)
            );
        }
    }
    if (storageFormat != null) {
        assert(
            res[0]["hnswStats"]["storageInfo"]["storageFormat"] == storageFormat,
            "collection: " + coll.getName() + " index: " + indexName + " storageFormat: " + res[0]["hnswStats"]["storageInfo"]["storageFormat"] + " result: " + tojson(res)
        );
    }
}

function testHNSWResizeStats(coll, indexName, expectedRecords, expectedCapacity, expectedDeleted) {
    var res = coll.aggregate([
        {
            $indexStats: {}
        },
        {
            $match: {
                name: indexName
            }
        }
    ]).toArray();
    assert(
        res.length == 1,
        "collection: " + coll.getName() + " index: " + indexName + " not found"
    );
    assert(
        res[0]["hnswStats"]["totalRecords"] == expectedRecords,
        "collection: " + coll.getName() + " index: " + indexName + " totalRecords: " + res[0]["hnswStats"]["totalRecords"] + " result: " + tojson(res)
    );
    assert(
        res[0]["hnswStats"]["capacity"] == expectedCapacity,
        "collection: " + coll.getName() + " index: " + indexName + " capacity: " + res[0]["hnswStats"]["capacity"] + " result: " + tojson(res)
    );
    assert(
        res[0]["hnswStats"]["markedDeletedRecords"] == expectedDeleted,
        "collection: " + coll.getName() + " index: " + indexName + " markedDeletedRecords: " + res[0]["hnswStats"]["markedDeletedRecords"] + " result: " + tojson(res)
    );
}

function testHNSWLevelsStats(coll, indexName, maxLevel, levelLengths, level0Records) {
    var res = coll.aggregate([
        {
            $indexStats: {}
        },
        {
            $match: {
                name: indexName
            }
        }
    ]).toArray();
    assert(
        res.length == 1,
        "collection: " + coll.getName() + " index: " + indexName + " not found"
    );
    assert(
        res[0]["hnswStats"]["maxLevel"] == maxLevel,
        "collection: " + coll.getName() + " index: " + indexName + " maxLevel mismatched result: " + tojson(res)
    );
    assert(
        res[0]["hnswStats"]["levels"].length == levelLengths,
        "collection: " + coll.getName() + " index: " + indexName + " levels mismatched result: " + tojson(res)
    );
    assert(
        res[0]["hnswStats"]["levels"][0]["level"] == 0,
        "collection: " + coll.getName() + " index: " + indexName + " level 0 mismatched result: " + tojson(res)
    );
    assert(
        res[0]["hnswStats"]["levels"][0]["records"] == level0Records,
        "collection: " + coll.getName() + " index: " + indexName + " level 0 mismatched result: " + tojson(res)
    );
}

function testPQStats(coll, indexName, segments, clusters) {
    var res = coll.aggregate([
        {
            $indexStats: {}
        },
        {
            $match: {
                name: indexName
            }
        }
    ]).toArray();
    assert(
        res.length == 1,
        "collection: " + coll.getName() + " index: " + indexName + " not found"
    );
    assert(
        res[0]["pqStats"]["segments"] == segments,
        "collection: " + coll.getName() + " index: " + indexName + " segments: " + res[0]["pqStats"]["segments"] + " result: " + tojson(res)
    );
    assert(
        res[0]["pqStats"]["nlist"] == clusters,
        "collection: " + coll.getName() + " index: " + indexName + " nlist: " + res[0]["pqStats"]["nlist"] + " result: " + tojson(res)
    );
}

function testIndexNames(coll, indexNames) {
    var res = coll.aggregate([
        {
            $indexStats: {}
        }
    ]).toArray();
    assert.eq(res.length, indexNames.length);
    for (let indexName of indexNames) {
        assert(res.some((e) => e.name == indexName));
    }
    var res = coll.stats()
    for (let indexName of indexNames) {
        assert(indexName in res.indexSizes, "index: " + indexName + " not found");
    }
}

function testIndexCRUD(coll, indexName) {
    var vec = [];
    for (var i = 0; i < 128; ++i) {
        vec.push(0.5);
    }
    coll.insert({_id:5000, a:vec});
    var res = coll.aggregate([
        {
            $vectorSearch: {
                queryVector: vec,
                limit: 100,
                path: "a",
                index: indexName
            }
        },
        {
            $project: {_id:1}
        },
        {
            $limit:1
        }
    ]).toArray();
    assert.eq(res.length, 1);
    assert.eq(res[0]._id, 5000);
    var vec = [];
    for (var i = 0; i < 128; ++i) {
        vec.push(0.9);
    }
    coll.update({_id:5000}, {$set:{a:vec}});
    var res = coll.aggregate([
        {
            $vectorSearch: {
                queryVector: vec,
                limit: 100,
                path: "a",
                index: indexName
            }
        },
        {
            $project: {_id:1}
        },
        {
            $limit:1
        }
    ]).toArray();
    assert.eq(res.length, 1);
    assert.eq(res[0]._id, 5000);
    coll.remove({_id:5000});
    var res = coll.aggregate([
        {
            $vectorSearch: {
                queryVector: vec,
                limit: 100,
                path: "a",
                index: indexName
            }
        },
        {
            $project: {_id:1}
        },
        {
            $limit:1
        }
    ]).toArray();
    assert.eq(res.length, 1);
    assert.neq(res[0]._id, 5000);
}

function testForNode(
    node, testName, vecTypes, records, clusters, pqSegments, pqClusters,
    hnswOtherExpected, hnswStorageFormat
) {
    var db = node.getDB(testName)
    var coll = []
    for (let vecType of vecTypes) {
        var collName = "test_" + vecType.toLowerCase();
        coll.push(db.getCollection(collName));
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
        assert(res.toArray().length == 10, c.getName() + " length " + res.toArray().length);
        // test stats
        if (c.getName().includes("hnsw")) {
            testHNSWStats(c, "a", records, hnswOtherExpected, hnswStorageFormat);
        }
        if (c.getName().includes("ivf")) {
            testIVFStats(c, "a", records, clusters);
        }
        if (c.getName().includes("pq")) {
            testPQStats(c, "a", pqSegments, pqClusters);
        }
    }
}

function _test_score(
    db,
    type,
    normalize,
    quantize,
    dim,
    sim,
) {
    var collname = "test_score_" + sim + "_" + type;
    if (normalize) {
        collname += "_norm";
    }
    if (quantize != null) {
        collname += "_" + quantize;
    }
    var coll = assertDropAndRecreateCollection(db, collname);
    for(var k=0;k<5;k++) {
        var data=[]
        for(var i=0;i<1000;i++) {
            var vec=[]
            for(var j=0;j<dim;j++) {
                vec.push(Math.random())
            }
            data.push({_id:k*1000+i,a:vec})
        }
        coll.insert(data);
    }
    var vec=[]
    for(var j=0;j<dim;j++) {
        vec.push(0.5)
    }
    coll.insert({_id:5000,a:vec})
    var def = {
        key:{a:"vector"},
        name:"a",
        vectorSearchDefinition:{
            numDimensions:NumberInt(dim),
            similarity:sim,
        }
    }
    if (normalize) {
        def.vectorSearchDefinition.normalize = normalize;
    }
    if (quantize != null) {
        def.vectorSearchDefinition.type = type + "_" + quantize;
    } else {
        def.vectorSearchDefinition.type = type;
    }
    var cmdRes = db.runCommand({
        createIndexes:collname,
        indexes:[def]
    });
    assert(cmdRes.ok === 1, tojson(cmdRes));

    var res = coll.aggregate([
        {
            $vectorSearch: {
                queryVector: vec,
                path: "a",
                index: "a",
                exact: true,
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
    assert(arr.length == 10, collname + " length " + arr.length);
    var found = false;
    var lowBound = 0.95;
    var upBound = 1.05;
    if (quantize == "PQ8") {
        lowBound = 0.5;
        upBound = 1.5;
    }
    for (let i = 0; i < arr.length; i++) {
        assert(
            arr[i].score > lowBound && arr[i].score < upBound,
            collname + " score " + arr[i].score
        );
        if (arr[i]._id == 5000) {
            found = true;
            break;
        }
    }
    if (!found) {
        var res = coll.aggregate([
            {
                $vectorSearch: {
                    queryVector: vec,
                    path: "a",
                    index: "a",
                    exact: true,
                    limit: 10,
                    filter: {_id: 5000}
                }
            },
            {
                $project: {
                    _id: 1,
                    score: {$meta: "vectorSearchScore"}
                }
            }
        ])
        var arr = res.toArray()
        assert(arr.length == 1, collname + " length " + arr.length);
        assert(found, collname + " not found record with {_id: 5000} in search result, score: " + arr[0].score);
    }
}

function test_score(
    db,
    type,
    dim,
    sim,
    quantizers,
    mustNormalize
) {
    if (!mustNormalize) {
        _test_score(db, type, false, null, dim, sim)
    }
    _test_score(db, type, true, null, dim, sim)
    for (let quantizer of quantizers) {
        _test_score(db, type, true, quantizer, dim, sim)
    }
}

function test_initial_sync(
    case_name,
    parameters,
) {
    const testName = "vector_index_" + case_name;
    const vecTypes = ["HNSW", "HNSW_SQ8", "HNSW_PQ8", "IVF", "IVF_SQ8", "IVF_PQ8"];

    const rst = new ReplSetTest({
        name: testName,
        nodes: [
            {
                setParameter: parameters
            },
            {
                rsConfig: {priority: 0},
                setParameter: parameters
            }
        ]
    });
    rst.startSet()
    rst.initiate()
    rst.awaitSecondaryNodes()

    var primary = rst.getPrimary();
    var secondary = rst.getSecondary();
    var primaryDB = primary.getDB(testName)
    var coll = []
    for (let vecType of vecTypes) {
        var collName = "test_" + vecType.toLowerCase();
        coll.push(assertDropAndRecreateCollection(primaryDB, collName));
    }
    for(var k=0;k<5;k++) {
        var data=[]
        for(var i=0;i<1000;i++) {
            var vec=[]
            for(var j=0;j<128;j++) {
                vec.push(Math.random())
            }
            data.push({_id:k*1000+i,a:vec})
        }
        for (let c of coll) {
            c.insert(data);
        }
    }
    for (let vecType of vecTypes) {
        var collName = "test_" + vecType.toLowerCase();
        var cmdRes = primaryDB.runCommand({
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
    rst.awaitReplication();
    rst.awaitSecondaryNodes();

    var secondarySync = rst.add({
        rsConfig: { priority: 0 },
        setParameter: parameters
    });
    rst.reInitiate();
    rst.awaitReplication();
    rst.awaitSecondaryNodes();

    testForNode(primary, testName, vecTypes, 5000, 128, 8, 256);
    testForNode(secondary, testName, vecTypes, 5000, 128, 8, 256);
    testForNode(secondarySync, testName, vecTypes, 5000, 128, 8, 256);

    rst.stopSet();
}

function testRandomSearchForLargeCase(db, coll, indexName, expectedCount) {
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
        if (arr.length != expectedCount) {
            var statRes = db.aggregate([
                {
                    $listVectorIndexes: {
                        ns: {db: coll.getDB().getName(), coll: coll.getName()},
                        index: indexName,
                        diagnostic: true
                    }
                }
            ]).toArray();
            assert(false, coll.getName() + " length " + arr.length +
                " expected " + expectedCount + " query " + tojson(queryVec) +
                " result " + tojson(arr));
        }
    }
}

function createSparseVector(
    maxDimensions, maxNonZeroCount,
    needReorder = false, useNumberLong = false
) {
    const vector = new Array(maxDimensions).fill(0);
    const nonZeroPositions = new Set();
    while (nonZeroPositions.size < maxNonZeroCount) {
        nonZeroPositions.add(Math.floor(Math.random() * maxDimensions));
    }
    const sparseVector = [];
    if (!needReorder) {
        nonZeroPositions.forEach(pos => {
            if (Math.random() > 0.5) {
                vector[pos] = Math.random();
            }
        });
        for (let j = 0; j < maxDimensions; j++) {
            if (vector[j] !== 0) {
                if (useNumberLong) {
                    sparseVector.push([NumberLong(j), vector[j]]);
                } else {
                    sparseVector.push([NumberInt(j), vector[j]]);
                }
            }
        }
    } else {
        nonZeroPositions.forEach(pos => {
            if (Math.random() > 0.5) {
                if (useNumberLong) {
                    sparseVector.push([NumberLong(pos), Math.random()]);
                } else {
                    sparseVector.push([NumberInt(pos), Math.random()]);
                }
            }
        });
    }
    return sparseVector;
}

function createSparseVectorData(
    count, startIndex, maxDimensions, maxNonZeroCount,
    needReorder = false, useNumberLong = false
) {
    const data = [];
    for (let i = 0; i < count; i++) {
        data.push({
            _id: i + startIndex,
            a: createSparseVector(maxDimensions, maxNonZeroCount, needReorder, useNumberLong)
        });
    }
    return data;
}

function testSparseSearch(
    coll, indexName, expectedRecords, expectedResults,
    needReorder = false, queryVec = null, queryID = null, useNumberLong = false
) {
    res = assert.commandWorked(coll.validate());
    assert(res.valid, "collection: " + coll.getName() + " is invalid: " + tojson(res));
    res = coll.aggregate([
        {
            $indexStats: {}
        },
        {
            $match: {
                name: indexName
            }
        }
    ]).toArray();
    assert(
        res.length == 1,
        "collection: " + coll.getName() + " index: " + indexName + " not found"
    );
    assert(
        res[0]["hnswStats"]["totalRecords"] == expectedRecords,
        "collection: " + coll.getName() + " index: " + indexName + " totalRecords: " + res[0]["hnswStats"]["totalRecords"] + " result: " + tojson(res)
    );
    var vec = createSparseVector(1000, 32, needReorder, useNumberLong);
    var res = coll.aggregate([{
        $vectorSearch: {
            queryVector: vec,
            path: "a",
            numCandidates: 10,
            index: indexName,
            limit: 10
        }
    }]);
    assert(res.toArray().length == expectedResults, coll.getName() + " length " + res.toArray().length);
    var res = coll.aggregate([{
        $vectorSearch: {
            queryVector: vec,
            path: "a",
            numCandidates: 10,
            index: indexName,
            limit: 10,
            exact: true
        }
    }]);
    assert(res.toArray().length == expectedResults, coll.getName() + " length " + res.toArray().length);
    var res = coll.aggregate([{
        $vectorSearch: {
            queryVector: [],
            path: "a",
            numCandidates: 10,
            index: indexName,
            limit: 10
        }
    }]);
    assert(res.toArray().length == expectedResults, coll.getName() + " length " + res.toArray().length);
    var res = coll.aggregate([{
        $vectorSearch: {
            queryVector: [],
            path: "a",
            numCandidates: 10,
            index: indexName,
            limit: 10,
            exact: true
        }
    }]);
    assert(res.toArray().length == expectedResults, coll.getName() + " length " + res.toArray().length);
    if (queryVec != null) {
        var res = coll.aggregate([
            {
                $vectorSearch: {
                    queryVector: queryVec,
                    path: "a",
                    numCandidates: 100,
                    index: indexName,
                    limit: 10
                },
            },
            {
                $project: {
                    _id: 1,
                    score: {$meta: "vectorSearchScore"}
                }
            }
        ]);
        assert(res.toArray().length == expectedResults, coll.getName() + " length " + res.toArray().length);
        if (expectedResults > 0) {
            assert(res.toArray()[0]._id == queryID, coll.getName() + " expected query ID " + queryID + " got " + tojson(res.toArray()));
        }
        var res = coll.aggregate([
            {
                $vectorSearch: {
                    queryVector: queryVec,
                    path: "a",
                    numCandidates: 100,
                    index: indexName,
                    limit: 10,
                    exact: true
                }
            },
            {
                $project: {
                    _id: 1,
                    score: {$meta: "vectorSearchScore"}
                }
            }
        ]);
        assert(res.toArray().length == expectedResults, coll.getName() + " length " + res.toArray().length);
        if (expectedResults > 0) {
            assert(res.toArray()[0]._id == queryID, coll.getName() + " expected query ID " + queryID + " got " + tojson(res.toArray()));
        }
    }
}
