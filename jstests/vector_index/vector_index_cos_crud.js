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

test_curd(db, testdata, 3, "cosine", false)
test_curd(db, testdata, 5, "cosine", false)
test_curd(db, testdata, 8, "cosine", false)
test_curd(db, testdata, 10, "cosine", false)
test_curd(db, testdata, 12, "cosine", false)
test_curd(db, testdata, 15, "cosine", false)
test_curd(db, testdata, 16, "cosine", false)
test_curd(db, testdata, 20, "cosine", false)
test_curd(db, testdata, 24, "cosine", false)
test_curd(db, testdata, 25, "cosine", false)
test_curd(db, testdata, 31, "cosine", false)
test_curd(db, testdata, 32, "cosine", false)
test_curd(db, testdata, 33, "cosine", false)
test_curd(db, testdata, 36, "cosine", false)

}());