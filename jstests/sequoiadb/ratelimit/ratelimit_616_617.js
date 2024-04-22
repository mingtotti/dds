/***************************************** 
@description : DDS-616:设置rateLimit，收集普通操作
               DDS-617:更新rateLimit，收集普通操作
@author      : chenzejia
@create_time : 2023/11/30
@lastModify_time : 
******************************************/
(function () {
    'use strict';

    // set rateLimit to 100 and slowms to 5000ms, also enable 'all queries' profiling mode
    // here we need a big slowms value to prevent sporadic failures because of random slow inserts
    var conn = MongoRunner.runMongod({ profile: 2, slowms: 50000, rateLimit: 100 });
    var db = conn.getDB('test');

    db.setProfilingLevel(0);
    db.system.profile.drop();
    db.createCollection("system.profile", { capped: true, size: 1024 * 1024 * 4 });
    db.setProfilingLevel(2);

    // insert 10000 documents
    for (var i = 0; i < 10000; i++) {
        db.batch.insert({ n: i, tag: "rateLimit test" });
    }
    var cnt_insert = db.system.profile.count({ op: "insert", ns: "test.batch" });
    assert(70 < cnt_insert && cnt_insert < 130, "rateLimit failed to filter events (" + cnt_insert + ")" + tojson(db.system.profile.find({ op: "insert", ns: "test.batch" }).toArray()));
    var cnt = db.system.profile.count({ op: "insert", ns: "test.batch", rateLimit: 100 });
    assert.eq(cnt_insert, cnt);

    db.batch.createIndex({ n: 1 });
    // find 10000 documents
    for (var i = 0; i < 10000; i++) {
        var result = db.batch.find({ n: i }).toArray();
    }
    var cnt_find = db.system.profile.count({ op: "query", ns: "test.batch" });
    assert(70 < cnt_find && cnt_find < 130, "rateLimit failed to filter events (" + cnt_find + ")" + tojson(db.system.profile.find({ op: "query", ns: "test.batch" }).toArray()));
    cnt = db.system.profile.count({ op: "query", ns: "test.batch", rateLimit: 100 });
    assert.eq(cnt_find, cnt);

    // update 10000 documents
    for (var i = 0; i < 10000; i++) {
        db.batch.update({ n: i }, { $set: { tag: "rateLimit Test" } });
    }
    var cnt_update = db.system.profile.count({ op: "update", ns: "test.batch" });
    assert(70 < cnt_update && cnt_update < 130, "rateLimit failed to filter events (" + cnt_update + ")" + tojson(db.system.profile.find({ op: "update", ns: "test.batch" }).toArray()));
    cnt = db.system.profile.count({ op: "update", ns: "test.batch", rateLimit: 100 });
    assert.eq(cnt_update, cnt);

    // remove 10000 documents
    for (var i = 0; i < 10000; i++) {
        db.batch.remove({ n: i });
    }
    var cnt_remove = db.system.profile.count({ op: "remove", ns: "test.batch" });
    assert(70 < cnt_remove && cnt_remove < 130, "rateLimit failed to filter events (" + cnt_remove + ")" + tojson(db.system.profile.find({ op: "remove", ns: "test.batch" }).toArray()));
    cnt = db.system.profile.count({ op: "remove", ns: "test.batch", rateLimit: 100 });
    assert.eq(cnt_remove, cnt);

    // update rateLimit to 50
    db.runCommand({ profile: 2, slowms: 50000, ratelimit: 50 });

    // insert 10000 documents
    for (var i = 10000; i < 20000; i++) {
        db.batch.insert({ n: i, tag: "rateLimit test" });
    }
    var cnt_insert2 = db.system.profile.count({ op: "insert", ns: "test.batch" }) - cnt_insert;
    assert(140 < cnt_insert2 && cnt_insert2 < 260, "rateLimit failed to filter events (" + cnt_insert2 + ")" + tojson(db.system.profile.find({ op: "insert", ns: "test.batch" }).toArray()));
    cnt = db.system.profile.count({ op: "insert", ns: "test.batch", rateLimit: 50 });
    assert.eq(cnt_insert2, cnt);

    // find 10000 documents
    for (var i = 10000; i < 20000; i++) {
        var result = db.batch.find({ n: i }).toArray();
    }
    var cnt_find2 = db.system.profile.count({ op: "query", ns: "test.batch" }) - cnt_find;
    assert(140 < cnt_find2 && cnt_find2 < 260, "rateLimit failed to filter events (" + cnt_find2 + ")" + tojson(db.system.profile.find({ op: "query", ns: "test.batch" }).toArray()));
    cnt = db.system.profile.count({ op: "query", ns: "test.batch", rateLimit: 50 });
    assert.eq(cnt_find2, cnt);

    // update 10000 documents
    for (var i = 10000; i < 20000; i++) {
        db.batch.update({ n: i }, { $set: { tag: "rateLimit Test" } });
    }
    var cnt_update2 = db.system.profile.count({ op: "update", ns: "test.batch" }) - cnt_update;
    assert(140 < cnt_update2 && cnt_update2 < 260, "rateLimit failed to filter events (" + cnt_update2 + ")" + tojson(db.system.profile.find({ op: "update", ns: "test.batch" }).toArray()));
    cnt = db.system.profile.count({ op: "update", ns: "test.batch", rateLimit: 50 });
    assert.eq(cnt_update2, cnt);

    // remove 10000 documents
    for (var i = 10000; i < 20000; i++) {
        db.batch.remove({ n: i });
    }
    var cnt_remove2 = db.system.profile.count({ op: "remove", ns: "test.batch" }) - cnt_remove;
    assert(140 < cnt_remove2 && cnt_remove2 < 260, "rateLimit failed to filter events (" + cnt_remove2 + ")" + tojson(db.system.profile.find({ op: "remove", ns: "test.batch" }).toArray()));
    cnt = db.system.profile.count({ op: "remove", ns: "test.batch", rateLimit: 50 });
    assert.eq(cnt_remove2, cnt);

    MongoRunner.stopMongod(conn);
})();