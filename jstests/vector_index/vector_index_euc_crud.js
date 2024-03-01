(function() {
"use strict";
load('jstests/vector_index/libs/common.js');

var coll = assertDropAndRecreateCollection(db, "test_euc");
coll.insert({_id:1, a:[1,2,3,4,5]});
coll.insert({_id:2, a:[5,4,3,2,1]});
db.runCommand({
    createIndexes:"test_euc",
    indexes:[{
        key:{a:"vector"},
        name:"a",
        vectorSearchDefinition:{
            numDimensions:NumberInt(5),
            similarity:"euclidean"
        }
    }]
});
coll.insert({_id:3, a:[2,3,4,5,6]});
testSearchKnn(coll, [1,2,3,4,5], "a", "a", [{_id:1}])
coll.remove({_id:1})
testSearchKnn(coll, [1,2,3,4,5], "a", "a", [{_id:3}])
coll.update({_id:2}, {$set:{a:[1,2,3,4,5]}})
testSearchKnn(coll, [1,2,3,4,5], "a", "a", [{_id:2}])
}());