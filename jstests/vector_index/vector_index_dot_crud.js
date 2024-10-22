(function() {
"use strict";
load('jstests/vector_index/libs/common.js');

var testdata = {
    insert_before: [{_id:1, a:[1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2]},
                    {_id:2, a:[5,4,3,2,1,5,4,3,2,1,5,4,3,2,1,5,4,3,2,1,5,4,3,2,1,5,4,3,2,1,5,4,3,2,1,5,4]},],
    insert_after: [{_id:3, a:[2,3,4,5,6,2,3,4,5,6,2,3,4,5,6,2,3,4,5,6,2,3,4,5,6,2,3,4,5,6,2,3,4,5,6,2,3]},],
    query_after_insert: [{_id:1, a:[1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2]},],
    remove_after: [{_id:1}],
    query_after_remove: [{_id:3, a:[1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2]}],
    update_after: [{_id:2, a:[1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2]}],
    query_after_update: [{_id:2, a:[1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2,3,4,5,1,2]}],
}

test_curd(db, testdata, 3, "dotProduct", true)
test_curd(db, testdata, 5, "dotProduct", true)
test_curd(db, testdata, 8, "dotProduct", true)
test_curd(db, testdata, 10, "dotProduct", true)
test_curd(db, testdata, 12, "dotProduct", true)
test_curd(db, testdata, 15, "dotProduct", true)
test_curd(db, testdata, 16, "dotProduct", true)
test_curd(db, testdata, 20, "dotProduct", true)
test_curd(db, testdata, 24, "dotProduct", true)
test_curd(db, testdata, 25, "dotProduct", true)
test_curd(db, testdata, 31, "dotProduct", true)
test_curd(db, testdata, 32, "dotProduct", true)
test_curd(db, testdata, 33, "dotProduct", true)
test_curd(db, testdata, 36, "dotProduct", true)

}());