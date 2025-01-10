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
    {document: {left: [[1,2]], right: "not a number"},errorcodes:[ErrorCodes.BadValue]},
    {document: {left: [[1,2]], right: 1},errorcodes:[ErrorCodes.BadValue]},
    {document: {left: [[3,4]], right:[2,3]},errorcodes:[ErrorCodes.BadValue]},
    {document: {left: [[3,4]], right:null},errorcodes:[ErrorCodes.BadValue]},
    {document: {left: [[3,4]], right:[1,2,3,null]},errorcodes:[ErrorCodes.BadValue]},
    {document: {left: [[0,0],[1,0]], right:[[3,4]]},errorcodes:[ErrorCodes.BadValue]}
];

errorTestCases.forEach(function(testCase) {
    assert.commandWorked(coll.insert(testCase.document));
    assertErrorCode(
        coll, {$project: {computed: {$cosineDistance: ["$left", "$right"]}}}, testCase.errorcodes); 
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
    {document: {left: [[0,1],[1,2],[2,3],[3,4]], right: 1}, errorCodes: [ ErrorCodes.BadValue]}, 
    {document: {left: [[0,1],[1,2],[2,3],[3,4]], right:[2,3]},errorCodes: [ErrorCodes.BadValue]},
    {document: {left: [[0,1],[1,2],[2,3],[3,4]], right:null},errorCodes: [ErrorCodes.BadValue]},
    {document: {left: [[0,1],[1,2],[2,3],[3,4]], right:[[0,1],[1,2],[2,3],null]},errorCodes: [ErrorCodes.BadValue]},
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
    }
];

innerProductTestCases.forEach(function(testCase) {
    assert.commandWorked(coll_2.insert(testCase.document));
    const result = coll_2.aggregate({$project: {computed: {$innerProductDistanceSparseVec: ["$vec1", "$vec2"]}}}).toArray();
    assert.eq(result[0].computed, testCase.innerProductDistanceExpected);

    assert(coll_2.drop());
});                           

const innerProducterrorTestCases = [
    {document: {left: [[0,1],[1,2],[3,3]], right: "not a number"}, errorCodes: [ErrorCodes.BadValue]},
    {document: {left: [[0,1],[1,2],[3,3]], right: 1}, errorCodes: [ErrorCodes.BadValue]},
    {document: {left: [[0,1],[1,2],[3,3]], right:[2,3]},errorCodes: [ErrorCodes.BadValue]},
    {document: {left: [[0,1],[1,2],[3,3]], right:null},errorCodes: [ErrorCodes.BadValue]},
    {document: {left: [[0,1],[1,2],[3,3]], right:[1,2,3,null]},errorCodes: [ErrorCodes.BadValue]},
];

innerProducterrorTestCases.forEach(function(testCase) {
    assert.commandWorked(coll_2.insert(testCase.document));

    assertErrorCode(
        coll_2, {$project: {computed: {$innerProductDistanceSparseVec: ["$left", "$right"]}}}, testCase.errorCodes); 
    assert(coll_2.drop());
});
}());
