/***************************************** 
@description : DDS-618:设置rateLimit，所有操作均为慢操作
@author      : chenzejia
@create_time : 2023/11/30
@lastModify_time : 
******************************************/
(function () {
    'use strict';

    var conn = MongoRunner.runMongod({ profile: 2, slowms: 0, rateLimit: 100 });
    var db = conn.getDB('test');
    // insert 1000 documents
    for (var i = 0; i < 1000; i++) {
        db.batch.insert({ n: i, tag: "rateLimit test" });
    }
    var cnt1 = db.system.profile.count({ op: "insert", ns: "test.batch" });
    print(cnt1);
    assert(950 < cnt1 && cnt1 < 1010);
    var cnt2 = db.system.profile.count({ op: "insert", ns: "test.batch", rateLimit: 1 });
    assert.eq(cnt1, cnt2);

    MongoRunner.stopMongod(conn);
})();