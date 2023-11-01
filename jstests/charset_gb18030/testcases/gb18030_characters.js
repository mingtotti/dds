(function() {
"use strict";
load("jstests/charset_gb18030/lib/common.js");
load("jstests/charset_gb18030/lib/gb18030_data.js");

runProgram("rm", "/data/db/gb18030.out");
runProgram("rm", "/data/db/gb18030.hex");
runProgram("rm", "/data/db/gb18030.sort.out");
runProgram("rm", "/data/db/gb18030.sort.hex");

var chinese_coll = assertDropAndRecreateCollection(db, "chinese_characters");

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
prepareData(chinese_coll, test_data);
findWithSortTest(chinese_coll, test_data, {}, {}, {"_id": 1});
var res = chinese_coll.find({}, {}).sort({_id:1})
var resStr = result_func(res);
writeFile("/data/db/gb18030.out", resStr);
runProgram("/bin/sh", "jstests/charset_gb18030/lib/hex_gen.sh", "/data/db/gb18030.out", "/data/db/gb18030.hex");
print("output result to /data/db/gb18030.out and /data/db/gb18030.hex");
assert.eq(0, runProgram("diff", "/data/db/gb18030.hex", "jstests/charset_gb18030/lib/icu571.hex"));

chinese_coll.createIndex({a: 1}, {collation: {locale: "zh"}});

print("done with gb18030_characters.js");
}());
