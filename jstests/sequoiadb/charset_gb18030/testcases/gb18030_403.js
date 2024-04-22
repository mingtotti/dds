/***************************************** 
@description : DDS-403:设置字符集为GB18030，执行插入语句
@author      : chenzejia
@create_time : 2023/11/16
@lastModify_time : 
******************************************/

(function () {
    "use strict";
    load("jstests/sequoiadb/charset_gb18030/lib/common.js");
    var coll = assertDropAndRecreateCollection(db, "gb18030_403");
    var insert_data = [
        { "_id": 0, "字符串": "共产党万岁！", "str1": "魑魅魍魉", "str2": "aMaあ㈘ж", "str3": "245+-*÷≈" },
        { "_id": 1, "字符串": "", "str1": null, "str2": "\n\t\r", "str3": " # ￥%^*&" },
        { "_id": 2, "对象": {}, "obj1": { "a": "广州", "b": "巨杉" }, "obj2": { "a": { "b": "分布式", "c": "数据库" } }, "obj3": { "a": "1A#￥$" } },
        { "_id": 3, "数组": [], "arr1": ["a", "壹贰叁"], "arr2": [["12", "嘦巭"], "班加罗尔"], "arr3": ["+", "-", "*", "/"] },
        { "_id": 4, "正则": /^赵钱孙李$/, "regex1": / 12abc /, "regex2": /null*?/, "regex3": /!，。/ },
        { "_id": 5, "code1": function () { return "这是1段代码" }, "code2": Code('function(){return "圣彼得堡";}', { scope: true }) },
        { "_id": 6, "数值1": NumberInt(1), "数值2": NumberLong(9999), "数值3": NumberDecimal("3.1415926"), "double": 3.14 },
        { "_id": 7, "date": new Date("2020-01-01"), "timestamp": Timestamp(1, 1) },
        { "_id": 8, "null": null, "boolean": true, "binData": BinData(0, "77+9"), "undefined": undefined, "objectId": ObjectId("0102030405060708090A0B0C") },
        { "_id": 9, "minkey": MinKey(), "maxKey": MaxKey() },
        { "_id": 10, "dbPoint": DBPointer("db.coll", ObjectId("0102030405060708090A0B0C")), "dbRef": DBRef("db.coll", ObjectId("0102030405060708090A0B0C"), "db") }
    ]
    var expected_data = [
        { "_id": 0, "字符串": "共产党万岁！", "str1": "魑魅魍魉", "str2": "aMaあ㈘ж", "str3": "245+-*÷≈" },
        { "_id": 1, "字符串": "", "str1": null, "str2": "\n\t\r", "str3": " # ￥%^*&" },
        { "_id": 2, "对象": {}, "obj1": { "a": "广州", "b": "巨杉" }, "obj2": { "a": { "b": "分布式", "c": "数据库" } }, "obj3": { "a": "1A#￥$" } },
        { "_id": 3, "数组": [], "arr1": ["a", "壹贰叁"], "arr2": [["12", "嘦巭"], "班加罗尔"], "arr3": ["+", "-", "*", "/"] },
        { "_id": 4, "正则": /^赵钱孙李$/, "regex1": / 12abc /, "regex2": /null*?/, "regex3": /!，。/ },
        { "_id": 5, "code1": { "code": "function () { return \"这是1段代码\" }" }, "code2": { "code": "function(){return \"圣彼得堡\";}", "scope": { "scope": true } } },
        { "_id": 6, "数值1": 1, "数值2": NumberLong(9999), "数值3": NumberDecimal("3.1415926"), "double": 3.14 },
        { "_id": 7, "date": ISODate("2020-01-01T00:00:00Z"), "timestamp": Timestamp(1, 1) },
        { "_id": 8, "null": null, "boolean": true, "binData": BinData(0, "77+9"), "undefined": undefined, "objectId": ObjectId("0102030405060708090a0b0c") },
        { "_id": 9, "minkey": MinKey, "maxKey": MaxKey },
        { "_id": 10, "dbPoint": DBPointer("db.coll", ObjectId("0102030405060708090a0b0c")), "dbRef": DBRef("db.coll", ObjectId("0102030405060708090a0b0c"), "db") }
    ]
    prepareData(coll, insert_data);
    simpleFindTest(coll, expected_data, {}, {});
    coll.drop();

    print("done with gb18030_403.js")
}());