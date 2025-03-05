(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

var coll = assertDropAndRecreateCollection(db, "test_trans_sparse_abort");
coll.insert({_id:1, a:[
    [NumberInt(11), 1],
    [NumberInt(22), 2],
    [NumberInt(33), 3],
    [NumberInt(44), 4],
    [NumberInt(55), 5]
]});
coll.insert({_id:2, a:[
    [NumberInt(11), 5],
    [NumberInt(22), 4],
    [NumberInt(33), 3],
    [NumberInt(44), 2],
    [NumberInt(55), 1]
]});
db.runCommand({
    createIndexes:"test_trans_sparse_abort",
    indexes:[{
        key:{a:"sparseVector"},
        name:"a",
        vectorSearchDefinition:{
            similarity:"cosine",
            normalize: true
        }
    }]
});
coll.insert({_id:3, a:[
    [NumberInt(11), 2],
    [NumberInt(22), 3],
    [NumberInt(33), 4],
    [NumberInt(44), 5],
    [NumberInt(55), 6]
]});
var queryVec = [
    [NumberInt(11), 1],
    [NumberInt(22), 2],
    [NumberInt(33), 3],
    [NumberInt(44), 4],
    [NumberInt(55), 5]
];
testSearchKnn(coll, queryVec, "a", "a", [{_id:1},{_id:3}])

var sess = db.getMongo().startSession()

sess.startTransaction()
var transColl = sess.getDatabase(db.getName()).getCollection("test_trans_sparse_abort")
transColl.insert({_id:4, a:[
    [NumberInt(11), 1],
    [NumberInt(22), 2],
    [NumberInt(33), 3],
    [NumberInt(44), 4],
    [NumberInt(55), 5]
]})
testSearchKnn(coll, queryVec, "a", "a", [{_id:1},{_id:3}])
sess.abortTransaction()
testSearchKnn(coll, queryVec, "a", "a", [{_id:1},{_id:3}])

sess.startTransaction()
transColl.update({_id:3}, {$set:{a:[
    [NumberInt(11), 999],
    [NumberInt(22), 4],
    [NumberInt(33), 3],
    [NumberInt(44), 2],
    [NumberInt(55), 1]
]}})
testSearchKnn(coll, queryVec, "a", "a", [{_id:1},{_id:3}])
sess.abortTransaction()
testSearchKnn(coll, queryVec, "a", "a", [{_id:1},{_id:3}])

sess.startTransaction()
transColl.insert({_id:5, a:[
    [NumberInt(11), 5],
    [NumberInt(22), 4],
    [NumberInt(33), 3],
    [NumberInt(44), 2],
    [NumberInt(55), 1]
]})
testSearchKnn(coll, queryVec, "a", "a", [{_id:1},{_id:3}])
transColl.update({_id:5}, {$set:{a:[
    [NumberInt(11), 1],
    [NumberInt(22), 2],
    [NumberInt(33), 3],
    [NumberInt(44), 4],
    [NumberInt(55), 5]
]}})
testSearchKnn(coll, queryVec, "a", "a", [{_id:1},{_id:3}])
sess.abortTransaction()
testSearchKnn(coll, queryVec, "a", "a", [{_id:1},{_id:3}])

sess.startTransaction()
transColl.remove({_id:3})
testSearchKnn(coll, queryVec, "a", "a", [{_id:1},{_id:3}])
sess.abortTransaction()
testSearchKnn(coll, queryVec, "a", "a", [{_id:1},{_id:3}])
}());