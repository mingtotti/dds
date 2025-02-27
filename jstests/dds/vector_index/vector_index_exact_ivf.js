(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

var coll = assertDropAndRecreateCollection(db, "test_exact_ivf");
var expRes = [];
for (var i = 1; i <= 5; ++i) {
    coll.insert({_id:i, a:[i*0.1,0.2,0.3,0.4,0.5]});
    expRes.push({_id:i});
}

var queryVector = [0.1, 0.2, 0.3, 0.4, 0.5];

createVectorSearchIndex(db, coll, NumberInt(5), "cosine", "IVF");
testSearchKnnExact(coll, queryVector, "a", "a", expRes);
testSearchKnnExact(coll, queryVector, "a", "a", [{_id:1}]);
coll.dropIndex("a");

createVectorSearchIndex(db, coll, NumberInt(5), "dotProduct", "IVF");
testSearchKnnExact(coll, queryVector, "a", "a", expRes.slice().reverse());
testSearchKnnExact(coll, queryVector, "a", "a", [{_id:5}]);
coll.dropIndex("a");

createVectorSearchIndex(db, coll, NumberInt(5), "euclidean", "IVF");
testSearchKnnExact(coll, [0,2,3,4,5], "a", "a", expRes);
testSearchKnnExact(coll, [0,2,3,4,5], "a", "a", [{_id:1}]);
coll.dropIndex("a");

}());