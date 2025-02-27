(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

var coll = assertDropAndRecreateCollection(db, "test_trans_commit_ivf");
coll.insert({_id:1, a:[1,2,3,4,5]});
coll.insert({_id:2, a:[5,4,3,2,1]});
db.runCommand({
    createIndexes:"test_trans_commit_ivf",
    indexes:[{
        key:{a:"vector"},
        name:"a",
        vectorSearchDefinition:{
            numDimensions:NumberInt(5),
            similarity:"cosine",
            type: "IVF"
        }
    }]
});
coll.insert({_id:3, a:[2,3,4,5,6]});
testSearchKnn(coll, [1,2,3,4,5], "a", "a", [{_id:1},{_id:3}])
testIVFStats(coll, "a", 3, 2)

var sess = db.getMongo().startSession()

sess.startTransaction()
var transColl = sess.getDatabase(db.getName()).getCollection("test_trans_commit_ivf")
transColl.insert({_id:4, a:[1,2,3,4,5]})
testSearchKnn(coll, [1,2,3,4,5], "a", "a", [{_id:1},{_id:3}])
testIVFStats(coll, "a", 4, 2)
sess.commitTransaction()
testSearchKnn(coll, [1,2,3,4,5], "a", "a", [{_id:1},{_id:4}])
testIVFStats(coll, "a", 4, 2)

sess.startTransaction()
transColl.update({_id:4}, {$set:{a:[5,4,3,2,1]}})
testSearchKnn(coll, [1,2,3,4,5], "a", "a", [{_id:1},{_id:4}])
testIVFStats(coll, "a", 4, 2)
sess.commitTransaction()
testSearchKnn(coll, [1,2,3,4,5], "a", "a", [{_id:1},{_id:3}])
testIVFStats(coll, "a", 4, 2)

sess.startTransaction()
transColl.insert({_id:5, a:[5,4,3,2,1]})
testSearchKnn(coll, [1,2,3,4,5], "a", "a", [{_id:1},{_id:3}])
testIVFStats(coll, "a", 5, 2)
transColl.update({_id:5}, {$set:{a:[1,2,3,4,5]}})
testIVFStats(coll, "a", 5, 2)
testSearchKnn(coll, [1,2,3,4,5], "a", "a", [{_id:1},{_id:3}])
sess.commitTransaction()
testSearchKnn(coll, [1,2,3,4,5], "a", "a", [{_id:1},{_id:5}])
testIVFStats(coll, "a", 5, 2)

sess.startTransaction()
transColl.remove({_id:5})
testSearchKnn(coll, [1,2,3,4,5], "a", "a", [{_id:1},{_id:5}])
testIVFStats(coll, "a", 4, 2)
sess.commitTransaction()
testSearchKnn(coll, [1,2,3,4,5], "a", "a", [{_id:1},{_id:3}])
testIVFStats(coll, "a", 4, 2)
}());