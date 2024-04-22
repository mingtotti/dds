/***************************************** 
@description : DDS-697:设置字符集为GB18030，执行函数操作
@author      : chenzejia
@create_time : 2023/12/4
@lastModify_time : 
******************************************/

(function () {
    "use strict";
    load("jstests/sequoiadb/charset_gb18030/lib/common.js");

    var chinese_coll = assertDropAndRecreateCollection(db, "chinese_function");
    var chinese_coll_out = assertDropAndRecreateCollection(db, "chinese_function_out");

    // prepare data
    prepareData(chinese_coll, nation_data);

    // map-reduce
    var mapFunc = function () { emit(this.大洲, 1) }
    var reduceFunc = function (key, values) { return Array.sum(values); }

    var exp_res = [
        { "_id": "北美洲", "value": 4 },
        { "_id": "大洋洲", "value": 2 },
        { "_id": "非洲", "value": 4 },
        { "_id": "南美洲", "value": 7 },
        { "_id": "欧洲", "value": 21 },
        { "_id": "亚洲", "value": 23 }
    ]

    chinese_coll.mapReduce(mapFunc, reduceFunc, { out: chinese_coll_out.getName() });
    findWithCollationTest(chinese_coll_out, exp_res, {}, {}, { "_id": 1 }, { locale: "zh" });

    // function in condition
    var testFunc = function () {
        return this.大洲 == "大洋洲"
    }

    var res = [
        { "_id": "澳大利亚" },
        { "_id": "新西兰" },
    ]

    findWithCollationTest(chinese_coll, res, { $where: testFunc }, { "_id": 1 }, { "_id": 1 }, { locale: "zh" });
    chinese_coll.drop();
    chinese_coll_out.drop();

    print("done with gb18030_function_697.js");
}());
