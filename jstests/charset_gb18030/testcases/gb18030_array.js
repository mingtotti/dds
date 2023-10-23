(function() {
"use strict";
load("jstests/charset_gb18030/lib/common.js");

var chinese_coll = assertDropAndRecreateCollection(db, "chinese_array");

var data = [
    {_id: 0, arr: ["张三", "李四", "王五"]},
    {_id: 1, arr: ["张三", "李四"]},
    {_id: 2, arr: ["张三", "李四", ["张三", "李四"], "王五"]},
    {_id: 3, arr: ["张三", "李四", ["张三", "李四", ["张三", "李四"]], "王五"]},
    {_id: 4, arr: ["张三", "李四", ["张三", "李四", ["张三", "李四"]]]},
]

// prepare data
prepareData(chinese_coll, data);
simpleFindTest(chinese_coll, data, {}, {});

var res = [
    { "_id" : 0, "arr" : [ "张三", "李四", "王五" ] },
    { "_id" : 1, "arr" : [ "张三", "李四" ] },
    { "_id" : 2, "arr" : [ "张三", "李四", [ "张三", "李四" ], "王五" ] },
    { "_id" : 3, "arr" : [ "张三", "李四", [ "张三", "李四", [ "张三", "李四" ] ], "王五" ] },
    { "_id" : 4, "arr" : [ "张三", "李四", [ "张三", "李四", [ "张三", "李四" ] ] ] }
];

simpleFindTest(chinese_coll, res, {arr: {$all: ["张三", "李四"]}}, {});

var res = [
    { "arr" : [ "张三", "李四", "王五" ] },
    { "arr" : [ "张三", "李四" ] },
    { "arr" : [ "张三", "李四", [ "张三", "李四" ], "王五" ] },
    { "arr" : [ "张三", "李四", [ "张三", "李四", [ "张三", "李四" ] ], "王五" ] },
    { "arr" : [ "张三", "李四", [ "张三", "李四", [ "张三", "李四" ] ] ] }
];
simpleFindTest(chinese_coll, res, {arr: {$all: ["张三", "李四"]}}, {_id: 0});

print("done with gb18030_array.js");
}());
