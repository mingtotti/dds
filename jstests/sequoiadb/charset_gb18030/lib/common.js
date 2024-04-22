load('jstests/aggregation/extras/utils.js');       // For assertErrorCode.
load("jstests/libs/collection_drop_recreate.js");  // For assert[Drop|Create]Collection.
load("jstests/sequoiadb/charset_gb18030/lib/nation_data.js");

// prepare data
function prepareData(left_coll, inserted_data) {
    assert.commandWorked(left_coll.insert(inserted_data));
}

// clear data
function clearData(left_coll) {
    left_coll.deleteMany({})
}

// simple find without sort
function simpleFindTest(left_coll, expected_data, cond, selector) {
    var res_left = left_coll.find(cond, selector).toArray();
    assert(arrayEq(res_left, expected_data));
}

// simple find with sort
function findWithSortTest(left_coll, expected_data, cond, selector, sort) {
    var res_left = left_coll.find(cond, selector).sort(sort).toArray();
    assert(arrayEq(res_left, expected_data));
}

// simple find with collation
function findWithCollationTest(left_coll, expected_data, cond, selector, sort, collation) {
    var res_left = left_coll.find(cond, selector).sort(sort).collation(collation).toArray();
    assert(arrayEq(res_left, expected_data));
}

// aggregate find
function aggregateFindTest(left_coll, expected_data, cond, sort) {
    var res_left = left_coll.aggregate([{ $match: cond }, { $sort: sort }]).toArray();
    assert(arrayEq(res_left, expected_data));
}

// aggregate find
function aggregateTest(left_coll, expected_data, stages) {
    var res_left = left_coll.aggregate(stages).toArray();
    assert(arrayEq(res_left, expected_data));
}
