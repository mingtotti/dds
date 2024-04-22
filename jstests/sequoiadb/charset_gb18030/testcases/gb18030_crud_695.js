/***************************************** 
@description : DDS-695:设置字符集为GB18030，执行crud语句
@author      : chenzejia
@create_time : 2023/12/4
@lastModify_time : 
******************************************/

(function () {
    "use strict";
    load("jstests/sequoiadb/charset_gb18030/lib/common.js");

    var chinese_coll = assertDropAndRecreateCollection(db, "chinese_国家_crud");

    // prepare data
    prepareData(chinese_coll, nation_data);
    simpleFindTest(chinese_coll, nation_data, {}, {});
    findWithSortTest(chinese_coll, sorted_id_data, {}, {}, { "_id": 1 });
    findWithSortTest(chinese_coll, sorted_city_data, {}, {}, { "城市.首都": 1 });
    findWithCollationTest(chinese_coll, sorted_id_collation_data, {}, {}, { "_id": 1 }, { locale: "zh" });
    aggregateFindTest(chinese_coll, sorted_id_data, {}, { "_id": 1 });

    var temp_data = { _id: "朝鲜", "城市": { "首都": "平壤", "主要城市": ["咸兴", "清津", "元山", "开城"] }, "时区": "朝鲜标准时间", "大洲": "亚洲" };
    prepareData(chinese_coll, temp_data);
    simpleFindTest(chinese_coll, [temp_data], { _id: "朝鲜" });
    aggregateFindTest(chinese_coll, [temp_data], { _id: "朝鲜" }, { "_id": 1 });

    // update
    var temp_data = { _id: "朝鲜", "城市": { "首都": "平壤", "主要城市": ["咸兴", "清津", "元山", "开城", "南浦"] }, "时区": "朝鲜标准时间", "大洲": "亚洲" };
    chinese_coll.updateMany({ _id: "朝鲜" }, { $push: { "城市.主要城市": "南浦" } });
    simpleFindTest(chinese_coll, [temp_data], { _id: "朝鲜" }, {});
    aggregateFindTest(chinese_coll, [temp_data], { _id: "朝鲜" }, { "_id": 1 });

    var temp_data = { _id: "朝鲜", "城市": { "首都": "平壤", "主要城市": ["咸兴", "清津", "元山", "开城", "南浦"] }, "时区": "朝鲜标准时间", "大洲": "亚洲", "测试": "测试" };
    chinese_coll.updateMany({ "城市.首都": "平壤" }, { $set: { "测试": "测试" } });
    simpleFindTest(chinese_coll, [temp_data], { "城市.首都": "平壤" }, {});
    aggregateFindTest(chinese_coll, [temp_data], { "城市.首都": "平壤" }, { "_id": 1 });

    // remove
    chinese_coll.deleteMany({ "城市.首都": "平壤" });
    findWithSortTest(chinese_coll, sorted_id_data, {}, {}, { "_id": 1 });

    // insert again
    var temp_data = { _id: "朝鲜", "城市": { "首都": "平壤", "主要城市": ["咸兴", "清津", "元山", "开城"] }, "时区": "朝鲜标准时间", "大洲": "亚洲" };
    prepareData(chinese_coll, temp_data);

    // find and modify
    var temp_data = { _id: "朝鲜", "城市": { "首都": "平壤", "主要城市": ["咸兴", "清津", "元山", "开城", "南浦"] }, "时区": "朝鲜标准时间", "大洲": "亚洲" };
    var res_left = chinese_coll.findAndModify({ query: { _id: "朝鲜" }, update: { $push: { "城市.主要城市": "南浦" } }, new: true });
    assert(anyEq(res_left, temp_data));

    var res_left = chinese_coll.findAndModify({ query: { _id: "朝鲜" }, remove: true });
    assert(anyEq(res_left, temp_data));

    chinese_coll.drop();

    print("done with gb18030_crud_695.js");
}());
