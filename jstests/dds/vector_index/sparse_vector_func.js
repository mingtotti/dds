(function() {
"use strict";
load("jstests/aggregation/extras/utils.js");
load("jstests/libs/sbe_assert_error_override.js");
const coll = db.jstests_aggregation_cosineDistance;
coll.drop();

const cosineDistanceTestCases= [
   {
     document:{
        "vec1": [[0,2]],
        "vec2": [[0,-2]]
      },
        "cosexpected": 2
    },
    {
      document:{
        "vec1": [[0,1],[1,1]],
        "vec2": [[0,-1],[1,-1]]
      },
        "cosexpected": 2
    },
    {
      document:{
        "vec1": [[0,3],[1,4]],
        "vec2": [[0,-3], [1,-4]]
      },
        "cosexpected": 2
    },
    {
      document:{
        "vec1": [[0,1],[1,0]],
        "vec2": [[0,-1],[3,0]]
      },
        "cosexpected": 2
    },
    {
      document:{
        "vec1": [[0,5], [3,0]],
        "vec2": [[0,-5]]
      },
        "cosexpected": 2
    },
    {
      document:{
        "vec1": [[1,2],[2,2]],
        "vec2": [[1,-2], [2,-2]]
      },
        "cosexpected": 2
    },
    {
      document:{
        "vec1": [[0,6], [1,8]],
        "vec2": [[0,-6], [1,-8]]
      },
        "cosexpected": 2
    },
    {
      document:{
        "vec1": [[0,4], [2,3]],
        "vec2": [[0,-4],[2,-3]]
      },
        "cosexpected": 2
    },
    {
      document:{
        "vec1": [[0,4], [2,3]],
        "vec2": []
      },
        "cosexpected": 1.0
    },
];

cosineDistanceTestCases.forEach(function(testCase) {
    assert.commandWorked(coll.insert(testCase.document));
    const result = coll.aggregate({$project: {computed: {$cosineDistanceSparseVec: ["$vec1", "$vec2"]}}}).toArray();
    assert.eq(result.length, 1);
    assert.eq(result[0].computed, testCase.cosexpected);

    assert(coll.drop());
});

// Test error codes on incorrect use of $multiply.
const errorTestCases = [
  {document: {left: [[0,1],[1,2],[2,3],[3,4]], right: "not a number"}, errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [[0,1],[1,2],[2,3],[3,4]], right: 1}, errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [[0,1],[1,2],[2,3],[3,4]], right:[2,3]},errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [[0,1],[1,2],[2,3],[3,4]], right:null},errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [[0,1],[1,2],[2,3],[3,4]], right:[[0,1],[1,2],[2,3],null]},errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [1,2,3,4], right:[[3,null]]},errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [1,2,3,4], right:[[-3,2]]},errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [1,2,3,4], right:[[null,2]]},errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [1,2,3,4], right:[[2]]},errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [1,2,3,4], right:[[1,"a"]]},errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [1,2,3,4], right:[[NumberLong(4294967296),2]]},errorCodes: [ErrorCodes.BadValue]},
];

errorTestCases.forEach(function(testCase) {
    assert.commandWorked(coll.insert(testCase.document));
    assertErrorCode(
        coll, {$project: {computed: {$cosineDistanceSparseVec: ["$left", "$right"]}}}, testCase.errorCodes);
    assert(coll.drop());
});
var coll_1 = db.jstests_aggregation_euclideanDistance;
coll_1.drop();
const euclideanDistanceTestCases =[
    {
      document:{
        "vec1": [[0,0], [1,0]],
        "vec2": [[0,3], [1,4]]
      },
        "euclideanExpected": 5
    },
    {
      document:{
        "vec1": [[0,1], [1,1]],
        "vec2": [[0,4], [1,5]]
      },
        "euclideanExpected": 5
    },
    {
      document:{
        "vec1": [[0,0],[1,0],[2,0]],
        "vec2": [[0,6],[1,8]]
      },
        "euclideanExpected": 10
    },
    {
      document:{
        "vec1": [[0,3]],
        "vec2": [[1,4]]
      },
        "euclideanExpected": 5
    },
    {
      document:{
        "vec1": [[0,0]],
        "vec2": [[0,9], [1,12]]
      },
        "euclideanExpected": 15
    },
    {
      document:{
        "vec1": [[0,0]],
        "vec2": [[0,3],[1,4],[2,12]]
      },
        "euclideanExpected": 13
    },
    {
      document:{
        "vec1": [[0,0]],
        "vec2": []
      },
        "euclideanExpected": 0
    }
];

euclideanDistanceTestCases.forEach(function(testCase) {
    assert.commandWorked(coll_1.insert(testCase.document));
    const result = coll_1.aggregate({$project: {computed: {$euclideanDistanceSparseVec: ["$vec1", "$vec2"]}}}).toArray();
    assert.eq(result[0].computed, testCase.euclideanExpected);

    assert(coll_1.drop());
});

// Test error codes on incorrect use of $multiply.
const euclideanerrorTestCases = [
  {document: {left: [[0,1],[1,2],[2,3],[3,4]], right: "not a number"}, errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [[0,1],[1,2],[2,3],[3,4]], right: 1}, errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [[0,1],[1,2],[2,3],[3,4]], right:[2,3]},errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [[0,1],[1,2],[2,3],[3,4]], right:null},errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [[0,1],[1,2],[2,3],[3,4]], right:[[0,1],[1,2],[2,3],null]},errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [1,2,3,4], right:[[3,null]]},errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [1,2,3,4], right:[[-3,2]]},errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [1,2,3,4], right:[[null,2]]},errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [1,2,3,4], right:[[2]]},errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [1,2,3,4], right:[[1,"a"]]},errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [1,2,3,4], right:[[NumberLong(4294967296),2]]},errorCodes: [ErrorCodes.BadValue]},
];

euclideanerrorTestCases.forEach(function(testCase) {
    assert.commandWorked(coll_1.insert(testCase.document));

    assertErrorCode(
        coll_1, {$project: {computed: {$euclideanDistanceSparseVec: ["$left", "$right"]}}}, testCase.errorCodes);
    assert(coll_1.drop());
});

var coll_2 = db.jstests_aggregation_innerProduct;
coll_2.drop();
const innerProductTestCases = [
    {
      document:{
        "vec1": [[0,7],[1, 8]],
        "vec2": [[0,2], [1,3]]
      },
        "innerProductDistanceExpected": -37
    },
    {
      document:{
        "vec1": [[0,4], [1,3]],
        "vec2": [[0,2], [1,5]]
      },
        "innerProductDistanceExpected": -22
    },
    {
      document:{
        "vec1": [[0,1], [1,1]],
        "vec2": [[0,3], [1,4]]
      },
        "innerProductDistanceExpected": -6
    },
    {
      document:{
        "vec1": [[0,9], [1,0]],
        "vec2": [[0,0], [1,3]]
      },
        "innerProductDistanceExpected": 1
    },
    {
      document:{
        "vec1": [[0,6], [1,6]],
        "vec2": [[0,4], [1,5]]
      },
        "innerProductDistanceExpected": -53
    },
    {
      document:{
        "vec1": [[0,6], [1,6]],
        "vec2": []
      },
        "innerProductDistanceExpected": 1.0
    }
];

innerProductTestCases.forEach(function(testCase) {
    assert.commandWorked(coll_2.insert(testCase.document));
    const result = coll_2.aggregate({$project: {computed: {$innerProductDistanceSparseVec: ["$vec1", "$vec2"]}}}).toArray();
    assert.eq(result[0].computed, testCase.innerProductDistanceExpected);

    assert(coll_2.drop());
});

const innerProducterrorTestCases = [
  {document: {left: [[0,1],[1,2],[2,3],[3,4]], right: "not a number"}, errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [[0,1],[1,2],[2,3],[3,4]], right: 1}, errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [[0,1],[1,2],[2,3],[3,4]], right:[2,3]},errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [[0,1],[1,2],[2,3],[3,4]], right:null},errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [[0,1],[1,2],[2,3],[3,4]], right:[[0,1],[1,2],[2,3],null]},errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [1,2,3,4], right:[[3,null]]},errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [1,2,3,4], right:[[-3,2]]},errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [1,2,3,4], right:[[null,2]]},errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [1,2,3,4], right:[[2]]},errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [1,2,3,4], right:[[1,"a"]]},errorCodes: [ErrorCodes.BadValue]},
  {document: {left: [1,2,3,4], right:[[NumberLong(4294967296),2]]},errorCodes: [ErrorCodes.BadValue]},
];

innerProducterrorTestCases.forEach(function(testCase) {
    assert.commandWorked(coll_2.insert(testCase.document));

    assertErrorCode(
        coll_2, {$project: {computed: {$innerProductDistanceSparseVec: ["$left", "$right"]}}}, testCase.errorCodes);
    assert(coll_2.drop());
});

var coll_3=db.jstests_aggregation_normalize;
coll_3.drop();

let object_to_normalizeVector_expr = {$project: {computed: {$normalizeSparseVector:"$vec"}}};

function checkNormalizeResult(result, expected) {
  assert.eq(result.length, expected.length);
  for (let i = 0; i < expected.length; i++) {
      assert.eq(result[i]._id, expected[i]._id);
      assert.eq(result[i].computed.length, expected[i].computed.length);
      for (let j = 0; j < expected[i].computed.length; j++) {
          assert.eq(result[i].computed[j][0], expected[i].computed[j][0]);
          var eps = 0.00001;
          assert.gte(result[i].computed[j][1], expected[i].computed[j][1] - eps);
          assert.lte(result[i].computed[j][1], expected[i].computed[j][1] + eps);
      }
  }
}

assert.commandWorked(coll_3.insert({_id:0, "vec": [[1,3],[3,4]]}));
let result = coll_3.aggregate([{$match: {_id: 0}},object_to_normalizeVector_expr]).toArray();
checkNormalizeResult(result,[{_id: 0, computed:[[1, 0.6], [3, 0.8]]}]);

assert.commandWorked(coll_3.insert({_id:1, "vec": [[4,6],[15,8]]}));
result = coll_3.aggregate([{$match: {_id: 1}},object_to_normalizeVector_expr]).toArray();
checkNormalizeResult(result,[{_id: 1, computed:[[4,0.6],[15,0.8]]}]);

assert.commandWorked(coll_3.insert({_id:2, "vec": [[11,1],[14,0]]}));
result = coll_3.aggregate([{$match: {_id: 2}},object_to_normalizeVector_expr]).toArray();
checkNormalizeResult(result,[{_id: 2, computed:[[11,1], [14,0]]}]);

assert.commandWorked(coll_3.insert({_id:3, "vec": [[14,0],[19,1]]}));
result = coll_3.aggregate([{$match: {_id: 3}},object_to_normalizeVector_expr]).toArray();
checkNormalizeResult(result,[{_id: 3, computed:[[14,0], [19,1]]}]);

assert.commandWorked(coll_3.insert({_id:4, "vec": [[13,0],[15,0],[1,0]]}));
result = coll_3.aggregate([{$match: {_id: 4}},object_to_normalizeVector_expr]).toArray();
checkNormalizeResult(result,[{_id: 4, computed:[[1,0],[13,0],[15,0]]}]);

assert.commandWorked(coll_3.insert({_id:5, "vec": []}));
result = coll_3.aggregate([{$match: {_id: 5}},object_to_normalizeVector_expr]).toArray();
checkNormalizeResult(result,[{_id: 5, computed:[]}]);

result = coll_3.aggregate([object_to_normalizeVector_expr, {$sort:{_id:1}}]).toArray();
checkNormalizeResult(result,
  [
    {_id: 0, computed:[[1, 0.6], [3, 0.8]]},
    {_id: 1, computed:[[4,0.6],[15,0.8]]},
    {_id: 2, computed:[[11,1], [14,0]]},
    {_id: 3, computed:[[14,0], [19,1]]},
    {_id: 4, computed:[[1,0],[13,0],[15,0]]},
    {_id: 5, computed:[]}
  ]);

assert.commandWorked(coll_3.insert({_id:6, "vec": 10}));
assertErrorCode(coll_3, [{$match: {_id:6}}, object_to_normalizeVector_expr], [ErrorCodes.BadValue]);

}());
