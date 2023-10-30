(function() {
"use strict";
load("jstests/charset_gb18030/lib/common.js");
load("jstests/charset_gb18030/lib/gb18030_data.js");

var chinese_coll = assertDropAndRecreateCollection(db, "chinese_characters");

// prepare data
var test_data = []
for (var i = 0; i<chinese_data.length; ++i) {
    test_data.push({_id:i,a:chinese_data[i]});
}
prepareData(chinese_coll, test_data);
findWithSortTest(chinese_coll, test_data, {}, {}, {"_id": 1});
var res = chinese_coll.find({}, {}).sort({_id:1})
var resStr = "var chinese_data = [\n";
while(res.hasNext()) {
    var doc = res.next();
    resStr += "'" + doc["a"].replace("\\", "\\\\").replace("'", "\\'") + "',\n";
}
resStr += "];";

runProgram("rm", "/data/db/gb18030.out");
runProgram("rm", "/data/db/gb18030.hex");
writeFile("/data/db/gb18030.out", resStr);
chinese_coll.createIndex({a: 1}, {collation: {locale: "zh"}});
runProgram("/bin/sh", "jstests/charset_gb18030/lib/hex_gen.sh", "/data/db/gb18030.out", "/data/db/gb18030.hex");
print("output result to /data/db/gb18030.out and /data/db/gb18030.hex");
// actually, we should diff with jstests/charset_gb18030/lib/origin.hex
// since we convert GB18030 to UTF8, and reverse again, we lose some characters who
// has 2 codes in GB18030 mapped to the same code in UTF-8/Unicode
assert.eq(0, runProgram("diff", "/data/db/gb18030.hex", "jstests/charset_gb18030/lib/converted.hex"));

print("done with gb18030_characters.js");
}());
