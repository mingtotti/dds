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
