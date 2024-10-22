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
    assert(arrayEq(res, expected_data));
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
    assert(orderedArrayEq(res, expected_data));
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

function createVectorSearchIndex(db, coll, dimension, similarity) {
    db.runCommand({
        createIndexes:coll.getName(),
        indexes:[{
            key:{a:"vector"},
            name:"a",
            vectorSearchDefinition:{
                numDimensions:dimension,
                similarity:similarity
            }
        }]
    })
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
    assert(orderedArrayEq(res, expected_data));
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
    normalize,
    quantize,
    dataset,
    dim,
    sim,
) {
    var collname = "test_" + sim;
    var coll = assertDropAndRecreateCollection(db, collname);
    for (let insert of dataset.insert_before) {
        var data = {_id: insert._id, a: insert.a.slice(0, dim)};
        coll.insert(data);
    }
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
        def.vectorSearchDefinition.type = "HNSW_" + quantize;
    } else {
        def.vectorSearchDefinition.type = "HNSW";
    }
    var cmdRes = db.runCommand({
        createIndexes:collname,
        indexes:[def]
    });
    assert(cmdRes.ok === 1, tojson(cmdRes));
    for (let insert of dataset.insert_after) {
        var data = {_id: insert._id, a: insert.a.slice(0, dim)};
        coll.insert(data);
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
        coll.update({_id:update._id}, {$set:{a:vec}});
    }
    for (let query of dataset.query_after_update) {
        var vec = query.a.slice(0, dim);
        testSearchKnn(coll, vec, "a", "a", [{_id:query._id}]);
    }
    coll.dropIndex("a")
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
    dim,
    sim,
    mustNormalize,
) {
    if (!mustNormalize) {
        _test_curd(db, false, null, dataset, dim, sim)
    }
    _test_curd(db, true, null, dataset, dim, sim)
    _test_curd(db, true, "SQ8", dataset, dim, sim)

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
    _test_curd(db, false, null, norm_dataset, dim, sim)
    _test_curd(db, true, null, norm_dataset, dim, sim)
    _test_curd(db, true, "SQ8", norm_dataset, dim, sim)
}