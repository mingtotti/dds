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
chinese_coll.createIndex({a: 1}, {collation: {locale: "zh"}});

print("done with gb18030_characters.js");
}());
