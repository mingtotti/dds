/***************************************** 
@description : DDS-404:设置字符集为GB18030，执行aggregate语句
@author      : chenzejia
@create_time : 2023/11/16
@lastModify_time : 
******************************************/

(function () {
    "use strict";
    load("jstests/sequoiadb/charset_gb18030/lib/common.js");
    var coll = assertDropAndRecreateCollection(db, "gb18030_403");
    var insert_data = [
        { "_id": 0, "字符串": "共产党万岁！", "数组": ["张三", "李四", "123Abc"], "对象": { "a": "张三", "b": "李四" } },
        { "_id": 1, "字符串": "", "数组": ["", "+-*", "王五"], "对象": { "a": "1", "b": "2" } },
        { "_id": 2, "字符串": " 广东广州 ", "数组": ["12", "34", "56"], "对象": { "a": "a", "b": "b" } },
        { "_id": 3, "字符串": "壹贰叁肆", "数组": ["ab", "cd", "AD"], "对象": { "a": "123", "b": "aBC" } },
        { "_id": 4, "字符串": "abc", "数组": ["广州", "汕头", "深圳"], "对象": { "a": "巨杉", "b": "数据库" } },
        { "_id": 5, "字符串": "!@#&*%", "数组": ["壹", "贰", "叁"], "对象": { "a": "广州", "b": "深圳" } },
        { "_id": 6, "字符串": "巨杉数据库", "数组": [" ", "1", "？"], "对象": { "a": "", "b": "αβγ" } },
        { "_id": 7, "字符串": "123αβγ", "数组": ["巨杉", "分布式", "数据库"], "对象": { "a": "壹贰", "b": "叁肆" } },
    ]
    prepareData(coll, insert_data);

    // $match,$addFields,$concat
    var stages = [{ $match: { "字符串": "abc" } }, { "$addFields": { "字符串": { "$concat": ["$字符串", "123"] } } }];
    var expected_data = [
        { "_id": 4, "字符串": "abc123", "数组": ["广州", "汕头", "深圳"], "对象": { "a": "巨杉", "b": "数据库" } },
    ];
    aggregateTest(coll, expected_data, stages);
    // $count
    stages = [{ $match: { "字符串": { $gt: "" } } }, { "$count": "数量" }];
    expected_data = [{ "数量": 7 }];
    aggregateTest(coll, expected_data, stages);
    // $group
    stages = [{ $group: { _id: "$字符串", "每组个数": { $sum: 1 } } }];
    expected_data = [
        { "_id": "123αβγ", "每组个数": 1 },
        { "_id": "巨杉数据库", "每组个数": 1 },
        { "_id": "abc", "每组个数": 1 },
        { "_id": "壹贰叁肆", "每组个数": 1 },
        { "_id": "", "每组个数": 1 },
        { "_id": "共产党万岁！", "每组个数": 1 },
        { "_id": " 广东广州 ", "每组个数": 1 },
        { "_id": "!@#&*%", "每组个数": 1 }
    ];
    aggregateTest(coll, expected_data, stages);
    // $project
    stages = [{ $project: { _id: 0, "字符串": 1 } }];
    expected_data = [
        { "字符串": "共产党万岁！" },
        { "字符串": "" },
        { "字符串": " 广东广州 " },
        { "字符串": "壹贰叁肆" },
        { "字符串": "abc" },
        { "字符串": "!@#&*%" },
        { "字符串": "巨杉数据库" },
        { "字符串": "123αβγ" },
    ];
    aggregateTest(coll, expected_data, stages);
    // $unwind
    stages = [{ $match: { "_id": 0 } }, { $unwind: "$数组" }];
    expected_data = [
        { "_id": 0, "字符串": "共产党万岁！", "数组": "张三", "对象": { "a": "张三", "b": "李四" } },
        { "_id": 0, "字符串": "共产党万岁！", "数组": "李四", "对象": { "a": "张三", "b": "李四" } },
        { "_id": 0, "字符串": "共产党万岁！", "数组": "123Abc", "对象": { "a": "张三", "b": "李四" } },
    ];
    aggregateTest(coll, expected_data, stages);
    // $limit,$sort
    stages = [{ $sort: { "字符串": -1 } }, { $limit: 1 }];
    expected_data = [
        { "_id": 6, "字符串": "巨杉数据库", "数组": [" ", "1", "？"], "对象": { "a": "", "b": "αβγ" } },
    ]
    aggregateTest(coll, expected_data, stages);
    // $lookup,$documents
    stages = [{ $match: { "_id": 0 } }, { $lookup: { localField: "字符串", foreignField: "字符串", as: "result", pipeline: [{ $documents: [{ "字符串": "共产党万岁！", "外表字段": " 广州巨杉数据库" }] }] } }];
    expected_data = [
        { "_id": 0, "字符串": "共产党万岁！", "数组": ["张三", "李四", "123Abc"], "对象": { "a": "张三", "b": "李四" }, "result": [{ "_id": 0, "字符串": "共产党万岁！", "外表字段": " 广州巨杉数据库" }] },
    ];
    //aggregateTest(coll, expected_data, stages);
    // $ifnull
    stages = [{ $match: { "_id": 0 } }, { $addFields: { "字符": { $ifNull: ["$字符串", "123"] } } }];
    expected_data = [
        { "_id": 0, "字符串": "共产党万岁！", "数组": ["张三", "李四", "123Abc"], "对象": { "a": "张三", "b": "李四" }, "字符": "共产党万岁！" },
    ];
    aggregateTest(coll, expected_data, stages);
    // $substr
    stages = [{ $match: { "_id": 0 } }, { $addFields: { "字符串": { $substr: ["$字符串", 0, 3] } } }];
    expected_data = [
        { "_id": 0, "字符串": "共", "数组": ["张三", "李四", "123Abc"], "对象": { "a": "张三", "b": "李四" } },
    ];
    aggregateTest(coll, expected_data, stages);
    // $toLower，$toUpper
    stages = [{ $match: { "_id": 4 } }, { $project: { "小写": { $toLower: "$字符串" }, "大写": { $toUpper: "$字符串" } } }];
    expected_data = [
        { "_id": 4, "小写": "abc", "大写": "ABC" },
    ];
    aggregateTest(coll, expected_data, stages);
    // $trim
    stages = [{ $match: { "_id": 2 } }, { $addFields: { "字符串": { $trim: { input: "$字符串" } } } }];
    expected_data = [
        { "_id": 2, "字符串": "广东广州", "数组": ["12", "34", "56"], "对象": { "a": "a", "b": "b" } },
    ];
    aggregateTest(coll, expected_data, stages);
    // $split
    stages = [{ $match: { "_id": 2 } }, { $addFields: { "字符串": { $split: ["$字符串", "广"] } } }];
    expected_data = [
        { "_id": 2, "字符串": [" ", "东", "州 "], "数组": ["12", "34", "56"], "对象": { "a": "a", "b": "b" } },
    ];
    aggregateTest(coll, expected_data, stages);
    coll.drop();

    print("done with gb18030_404.js")
}());