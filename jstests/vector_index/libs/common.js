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
