/***************************************** 
@description : DDS-699:设置字符集为GB18030，测试$group聚集符
@author      : chenzejia
@create_time : 2023/12/4
@lastModify_time : 
******************************************/

(function () {
    "use strict";
    load("jstests/sequoiadb/charset_gb18030/lib/common.js");

    var chinese_coll = assertDropAndRecreateCollection(db, "chinese_group");

    // prepare data
    prepareData(chinese_coll, nation_data);

    // aggregate group
    var res = [
        { "_id": "亚洲", "count": 23 },
        { "_id": "北美洲", "count": 4 },
        { "_id": "南美洲", "count": 7 },
        { "_id": "大洋洲", "count": 2 },
        { "_id": "欧洲", "count": 21 },
        { "_id": "非洲", "count": 4 }
    ]
    aggregateTest(chinese_coll, res,
        [{ $group: { _id: "$大洲", count: { $count: {} } } }, { $sort: { 大洲: 1 } }]
    );
    chinese_coll.drop();

    print("done with gb18030_group_699.js");
}());
