/***************************************** 
@description : DDS-701:设置字符集为GB18030，测试数据类型
@author      : chenzejia
@create_time : 2023/12/4
@lastModify_time : 
******************************************/

(function() {
"use strict";
load("jstests/sequoiadb/charset_gb18030/lib/common.js");

var chinese_coll = assertDropAndRecreateCollection(db, "chinese_types");

var type_data= [
    {_id: 0, a: MinKey, ty: "MinKey"},
    {_id: 1, a: null, ty: "null"},
    {_id: 2, a: 1, ty: "Number"},
    {_id: 3, a: NumberLong(2), ty: "NumberLong"},
    {_id: 4, a: "中国", ty: "String"},
    // Symbol not implemented in JS
    {_id: 5, a: {}, ty: "Empty Object"},
    {_id: 6, a: new DBRef("中国.中国", ObjectId("0102030405060708090A0B0C")), ty: "DBRef"},
    {_id: 7, a: [[]], ty: "Empty Array"},
    {_id: 8, a: [[1, 2, "中国", "中国"]], ty: "Array"},
    {_id: 9, a: BinData(0, "77+9"), ty: "BinData"},
    {_id: 10, a: new ObjectId("0102030405060708090A0B0C"), ty: "ObjectId"},
    {_id: 11, a: true, ty: "Boolean"},
    {_id: 12, a: new Date(2), ty: "Date"},
    {_id: 13, a: new Timestamp(1 / 1000, 1), ty: "Timestamp"},
    {_id: 14, a: /中国/, ty: "RegExp"},
    {
        _id: 15,
        a: new DBPointer("中国.中国", new ObjectId("0102030405060708090A0B0C")),
        ty: "DBPointer"
    },
    {_id: 16, a: function() {return "中国"}, ty: "Code"},
    // Code with Scope not implemented in JS
    {_id: 17, a: MaxKey, ty: "MaxKey"}
]

var exp_data= [
    {_id: 0, a: MinKey, ty: "MinKey"},
    {_id: 1, a: null, ty: "null"},
    {_id: 2, a: 1, ty: "Number"},
    {_id: 3, a: NumberLong(2), ty: "NumberLong"},
    {_id: 4, a: "中国", ty: "String"},
    // Symbol not implemented in JS
    {_id: 5, a: {}, ty: "Empty Object"},
    {_id: 6, a: new DBRef("中国.中国", ObjectId("0102030405060708090A0B0C")), ty: "DBRef"},
    {_id: 7, a: [[]], ty: "Empty Array"},
    {_id: 8, a: [[1, 2, "中国", "中国"]], ty: "Array"},
    {_id: 9, a: BinData(0, "77+9"), ty: "BinData"},
    {_id: 10, a: new ObjectId("0102030405060708090A0B0C"), ty: "ObjectId"},
    {_id: 11, a: true, ty: "Boolean"},
    {_id: 12, a: new Date(2), ty: "Date"},
    {_id: 13, a: new Timestamp(1 / 1000, 1), ty: "Timestamp"},
    {_id: 14, a: /中国/, ty: "RegExp"},
    {
        _id: 15,
        a: new DBPointer("中国.中国", new ObjectId("0102030405060708090A0B0C")),
        ty: "DBPointer"
    },
    // code will output as below format
    {_id: 16, a: { code: "function() {return \"中国\"}"}, ty: "Code"},
    // Code with Scope not implemented in JS
    {_id: 17, a: MaxKey, ty: "MaxKey"}
]

// prepare data
prepareData(chinese_coll, type_data)

findWithSortTest(chinese_coll, exp_data, {}, {}, {"_id": 1})

print("done with gb18030_types_701.js")
}());
