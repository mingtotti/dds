(function() {
"use strict";
load("jstests/charset_gb18030/lib/common.js");

// GB18030 charset collection
var chinese_coll = assertDropAndRecreateCollection(db, "chinese_replaceRoot");

var data = [
    {_id: 0, name: "ÕÅÈı", pets: {dogs: "¹·", cats: "Ã¨"}},
    {_id: 1, name: "ÀîËÄ", pets: {birds: "Äñ", cats: "Ã¨"}},
    {_id: 2, name: "ÍõÎå", pets: {birds: "Äñ", fish: "Óã"}},
    {_id: 4, name: "ÂíÁù", pets: {birds: "Äñ"}},
]

// prepare data
prepareData(chinese_coll, data);

var res = [
    { "dogs" : "¹·", "cats" : "Ã¨", "birds" : "Äñ", "fish" : "Óã" },
    { "dogs" : "¹·", "cats" : "Ã¨", "birds" : "Äñ", "fish" : "Óã" },
    { "dogs" : "¹·", "cats" : "Ã¨", "birds" : "Äñ", "fish" : "Óã" },
    { "dogs" : "¹·", "cats" : "Ã¨", "birds" : "Äñ", "fish" : "Óã" }
]
aggregateTest(chinese_coll, res,
    [{$replaceRoot: {newRoot: {$mergeObjects: [{dogs: "¹·", cats: "Ã¨", birds: "Äñ", fish: "Óã"}, "$pets"]}}}]
)

var res = [
    { "_id" : 0, "name" : "ÕÅÈı", "pets" : { "dogs" : "¹·", "cats" : "Ã¨", "pig" : "Öí" } },
    { "_id" : 1, "name" : "ÀîËÄ", "pets" : { "birds" : "Äñ", "cats" : "Ã¨", "pig" : "Öí" } },
    { "_id" : 2, "name" : "ÍõÎå", "pets" : { "birds" : "Äñ", "fish" : "Óã", "pig" : "Öí" } },
    { "_id" : 4, "name" : "ÂíÁù", "pets" : { "birds" : "Äñ", "pig" : "Öí" } }
]

aggregateTest(chinese_coll, res,
    [{$set: {"pets.pig": "Öí"}}]
)

print("done with gb18030_replicaRoot.js");
}());
