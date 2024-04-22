/***************************************** 
@description : DDS-698:设置字符集为GB18030，测试$graphLookup聚集符
@author      : chenzejia
@create_time : 2023/12/4
@lastModify_time : 
******************************************/

(function () {
    "use strict";
    load("jstests/sequoiadb/charset_gb18030/lib/common.js");

    var chinese_coll = assertDropAndRecreateCollection(db, "chinese_graph_lookup");

    var data = [
        { _id: 0, 姓名: "张三" },
        { _id: 1, 姓名: "李四", 上级: "张三" },
        { _id: 2, 姓名: "陈七" },
        { _id: 3, 姓名: "赵八", 上级: "陈七" },
        { _id: 4, 姓名: "王五", 上级: "张三" },
        { _id: 5, 姓名: "马六", 上级: "李四" },
        { _id: 6, 姓名: "何九", 上级: "赵八" },
        { _id: 7, 姓名: "谢十", 上级: ["赵八", "何九"] }
    ]

    // prepare data
    prepareData(chinese_coll, data);

    // aggregate lookup collection scan
    var res = [
        { "_id": 0, "姓名": "张三", "汇报": [] },
        { "_id": 1, "姓名": "李四", "上级": "张三", "汇报": [{ "_id": 0, "姓名": "张三" }] },
        { "_id": 2, "姓名": "陈七", "汇报": [] },
        { "_id": 3, "姓名": "赵八", "上级": "陈七", "汇报": [{ "_id": 2, "姓名": "陈七" }] },
        { "_id": 4, "姓名": "王五", "上级": "张三", "汇报": [{ "_id": 0, "姓名": "张三" }] },
        { "_id": 5, "姓名": "马六", "上级": "李四", "汇报": [{ "_id": 0, "姓名": "张三" }, { "_id": 1, "姓名": "李四", "上级": "张三" }] },
        { "_id": 6, "姓名": "何九", "上级": "赵八", "汇报": [{ "_id": 3, "姓名": "赵八", "上级": "陈七" }, { "_id": 2, "姓名": "陈七" }] },
        { "_id": 7, "姓名": "谢十", "上级": ["赵八", "何九"], "汇报": [{ "_id": 3, "姓名": "赵八", "上级": "陈七" }, { "_id": 6, "姓名": "何九", "上级": "赵八" }, { "_id": 2, "姓名": "陈七" }] }
    ]
    aggregateTest(chinese_coll, res,
        [{ $graphLookup: { from: chinese_coll.getName(), startWith: "$上级", connectFromField: "上级", connectToField: "姓名", as: "汇报" } }]
    );
    chinese_coll.drop();

    print("done with gb18030_graphLookup_698.js");
}());
