/***************************************** 
@description : DDS-618:设置rateLimit，所有操作均为慢操作
@author      : chenzejia
@create_time : 2023/11/30
@lastModify_time : 
******************************************/
(function () {
    'use strict';

    var conn = MongoRunner.runMongod({ profile: 2, slowms: 100, rateLimit: 0 });
    var db = conn.getDB('test');
    // insert 200 documents
    for (var i = 0; i < 200; i++) {
        db.batch.insert({ n: i, tag: "rateLimit test" });
    }
    var cnt1 = db.system.profile.count({ op: "insert" });
    assert(190 < cnt1 && cnt1 < 210, "" + cnt1);
    var cnt2 = db.system.profile.count({ op: "insert", rateLimit: 1 });
    assert.eq(cnt1, cnt2);

    // set rateLimit to 1
    assert.commandWorked(db.runCommand({ profile: 2, ratelimit: 1 }));
    // insert 200 documents
    for (var i = 0; i < 200; i++) {
        db.batch.insert({ n: i, tag: "rateLimit test" });
    }
    var cnt3 = db.system.profile.count({ op: "insert" });
    assert(390 < cnt3 && cnt3 < 410, "" + cnt3);
    var cnt4 = db.system.profile.count({ op: "insert", rateLimit: 1 });
    assert.eq(cnt3, cnt4);

    MongoRunner.stopMongod(conn);
})();