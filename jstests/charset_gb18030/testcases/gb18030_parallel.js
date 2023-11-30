(function() {
"use strict";
load("jstests/charset_gb18030/lib/common.js");
load("jstests/charset_gb18030/lib/gb18030_data.js");
load("jstests/libs/parallelTester.js");

function testThread(mongo, index, test_data) {
    load("jstests/charset_gb18030/lib/common.js");
    var m = new Mongo(mongo);
    var db1 = m.getDB("test");
    var coll = assertDropAndRecreateCollection(db1, "chinese_parallel_" + index);
    prepareData(coll, test_data);
    findWithSortTest(coll, test_data, {}, {}, {"_id": 1});
}

var result_func = function(res) {
    var resStr = "var chinese_data = [\n";
    while(res.hasNext()) {
        var doc = res.next();
        resStr += "'" + doc["a"].replace("\\", "\\\\").replace("'", "\\'") + "',\n";
    }
    resStr += "];";
    return resStr;
}

// prepare data
var test_data = []
for (var i = 0; i<chinese_data.length; ++i) {
    test_data.push({_id:i,a:chinese_data[i]});
}

var threads = [];
var threadNum = 5;
for (i = 0; i < threadNum; ++i) {
    var thread = new Thread(testThread, db.getMongo(), i, test_data);
    thread.start();
    threads.push(thread);
}
for (i = 0; i < threadNum; ++i) {
    threads[i].join();
}

print("done with gb18030_parallel.js");
}());
