/***************************************** 
@description : DDS-694:全量字符集测试
@author      : chenzejia
@create_time : 2023/12/4
@lastModify_time : 
******************************************/

(function () {
    "use strict";
    load("jstests/sequoiadb/charset_gb18030/lib/common.js");
    load("jstests/sequoiadb/charset_gb18030/lib/gb18030_data.js");
    load("jstests/sequoiadb/charset_gb18030/lib/grade1.js");
    load("jstests/sequoiadb/charset_gb18030/lib/grade2.js");
    load("jstests/sequoiadb/charset_gb18030/lib/grade3.js");

    var test_data = [];
    test_data.push({ _id: -1, a: single[0] });
    for (var i = 0; i < 50; ++i) {
        if (i % 5 == 0) {
            test_data.push({ _id: i, a: double1[random_number(double1)] });
        } else {
            test_data.push({ _id: i, a: double2[random_number(double2)] });
        }
        test_data.push({ _id: i + 50, a: four[random_number(four)] });
        test_data.push({ _id: i + 100, a: cjk_grade1[random_number(cjk_grade1)] });
        test_data.push({ _id: i + 150, a: other_grade1[random_number(other_grade1)] });
        test_data.push({ _id: i + 200, a: grade2[random_number(grade2)] });
        test_data.push({ _id: i + 250, a: cjk_grade3[random_number(cjk_grade3)] });
        test_data.push({ _id: i + 300, a: kxbs[random_number(kxbs)] });
    }
    test_all_characters(chinese_data);
    test_ddl(test_data, 10);
    test_dml(test_data);

    function test_all_characters(data) {
        runProgram("rm", "/data/db/gb18030.out");
        runProgram("rm", "/data/db/gb18030.hex");
        runProgram("rm", "/data/db/gb18030.sort.out");
        runProgram("rm", "/data/db/gb18030.sort.hex");
        var coll = assertDropAndRecreateCollection(db, "chinese_characters");
        // prepare data
        var test_data = []
        for (var i = 0; i < data.length; ++i) {
            test_data.push({ _id: i, a: data[i] });
        }
        prepareData(coll, test_data);
        findWithSortTest(coll, test_data, {}, {}, { "_id": 1 });

        var result_func = function (res) {
            var resStr = "var chinese_data = [\n";
            while (res.hasNext()) {
                var doc = res.next();
                resStr += "'" + doc["a"].replace("\\", "\\\\").replace("'", "\\'") + "',\n";
            }
            resStr += "];";
            return resStr;
        }
        var res = coll.find({}, {}).sort({ _id: 1 })
        var resStr = result_func(res);
        writeFile("/data/db/gb18030.out", resStr);
        runProgram("/bin/sh", "jstests/sequoiadb/charset_gb18030/lib/hex_gen.sh", "/data/db/gb18030.out", "/data/db/gb18030.hex");
        print("output result to /data/db/gb18030.out and /data/db/gb18030.hex");
        assert.eq(0, runProgram("diff", "/data/db/gb18030.hex", "jstests/sequoiadb/charset_gb18030/lib/icu571.hex"));
        coll.drop();
    }

    function test_ddl(test_data, rate) {
        common_test(double1)
        common_test(double2)
        common_test(four)
        common_test(cjk_grade1)
        common_test(other_grade1)
        common_test(grade2)
        common_test(cjk_grade3)
        common_test(kxbs)
        function common_test(array) {
            for (var i = 0; i < rate; ++i) {
                var db_name = array[random_number(array)];
                var database = db.getSiblingDB(db_name);
                var coll_name = array[random_number(array)];
                var coll = assertCreateCollection(database, coll_name);
                // 创建索引
                assert.commandWorked(coll.createIndex({ a: 1 }, { collation: { locale: "zh" } }));
                prepareData(coll, test_data);
                var result = coll.find({}, {}).hint({ a: 1 }).toArray();
                assert(arrayEq(result, test_data));
                // 删除索引
                var cmdRes = database.runCommand({ dropIndexes: coll_name, index: "a_1" });
                assert(cmdRes.ok === 1, tojson(cmdRes));
                // 删除集合
                cmdRes = database.runCommand({ drop: coll_name });
                assert(cmdRes.ok === 1, tojson(cmdRes));
                // 删除数据库
                cmdRes = database.runCommand({ dropDatabase: 1 });
                assert(cmdRes.ok === 1, tojson(cmdRes));
            }
        }

    }

    function test_dml(test_data) {
        var coll = assertDropAndRecreateCollection(db, "test_dml");
        prepareData(coll, test_data);
        coll.createIndex({ a: 1 }, { collation: { locale: "zh" } });
        // findWithSort
        findWithSortTest(coll, test_data, {}, {}, { "a": 1 });
        // findWithCollation
        findWithCollationTest(coll, test_data, {}, {}, {}, { locale: "zh" });
        // findWithIndex
        var result = coll.find({}, {}).hint({ a: 1 }).toArray();
        assert(arrayEq(result, test_data));
        // findWithRegex
        for (var i = 1; i < test_data.length; ++i) {
            var regex = "^" + test_data[i]["a"] + "$";
            var res = coll.find({ a: { $regex: regex } }).toArray();
            var expected = [test_data[i]];
            arrayEq(res, expected);
            res = coll.find({ a: { $regex: new RegExp(test_data[i]["a"], "i") } }).toArray();
            assert(res, expected);
        }
        // update
        for (var i = 0; i < test_data.length; i++) {
            coll.update({ a: test_data[i]["a"] }, { $set: { a: "new_" + test_data[i]["a"] } });
            var expected = [{ _id: test_data[i]["_id"], a: "new_" + test_data[i]["a"] }];
            var res = coll.find({ a: "new_" + test_data[i]["a"] }).toArray();
            arrayEq(res, expected);

            coll.update({ a: "new_" + test_data[i]["a"] }, { $push: { arr: test_data[i]["a"] } });
            expected = [{ _id: test_data[i]["_id"], a: "new_" + test_data[i]["a"], arr: [test_data[i]["a"]] }];
            res = coll.find({ a: "new_" + test_data[i]["a"] }).toArray();
            arrayEq(res, expected);
        }
        // delete
        for (var i = 0; i < test_data.length; i++) {
            coll.remove({ a: "new_" + test_data[i]["a"] });
            var res = coll.find({ a: "new_" + test_data[i]["a"] }).toArray();
            assert.eq(res.length, 0);
        }
        coll.drop();
    }

    function random_number(data) {
        var random = Math.floor(Math.random() * data.length);
        return random;
    }
    print("done with gb18030_characters_694.js");
}());
