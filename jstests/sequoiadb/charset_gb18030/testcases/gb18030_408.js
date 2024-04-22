/***************************************** 
@description : DDS-408:设置字符集为GB18030，执行数据库和集合相关DDL操作
@author      : chenzejia
@create_time : 2023/11/16
@lastModify_time : 
******************************************/

(function () {
    "use strict";
    load("jstests/sequoiadb/charset_gb18030/lib/common.js");

    // 创建数据库，数据库名包含中文字符
    var db_name = "数据库_408";
    var mydb = db.getSiblingDB(db_name);
    mydb.dropDatabase();
    mydb = db.getSiblingDB(db_name);
    // 创建集合，集合名包含中文字符，指定collation
    var collName1 = "集合1";
    var coll1 = assertCreateCollection(mydb, collName1, { "collation": { "locale": "zh", "strength": 2 } });
    // 创建集合，集合名包含中文字符，不指定collation
    var collName2 = "集合2";
    var coll2 = assertCreateCollection(mydb, collName2, {});
    // 通过cloneCollection创建集合，集合名包含中文字符
    var collName3 = "集合3";
    //assert.commandWorked(mydb.runCommand({ cloneCollectionAsCapped: collName1, toCollection: collName3, size: 10000 }));
    var coll3 = mydb.getCollection(collName3);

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
    // 插入数据并验证
    prepareData(coll1, insert_data);
    prepareData(coll2, insert_data);
    prepareData(coll3, insert_data);
    simpleFindTest(coll1, insert_data, {}, {});
    simpleFindTest(coll2, insert_data, {}, {});
    simpleFindTest(coll3, insert_data, {}, {});

    // 重命名集合，集合名包含中文字符
    var newCollName = "新集合壹";
    assert.commandWorked(coll1.renameCollection(newCollName));
    var newColl = mydb.getCollection(newCollName);

    // 删除集合
    assert(newColl.drop());
    assert(coll2.drop());
    assert(coll3.drop());

    // 删除数据库
    assert.commandWorked(mydb.dropDatabase());

    print("done with gb18030_408.js")
}());