(function() {
"use strict";
load("jstests/charset_gb18030/lib/common.js");

var lines = [
    '丳丵丷丼乀乁乂乄乆乊乑乕乗乚乛乢',
    '侾俀俁係俆俇俈俉俋俌俍俒俓俔俕俖',
    '働僎僐僑僒僓僔僕僗僘僙僛僜僝僞僟',
    '凱凲凴凷凾刄刅刉刋刌刏刐刓刔刕刜',
    '匬匭匯匰匱匲匳匴匵匶匷匸匼匽區卂',
    '哖哘哛哠員哢哣哤哫哬哯哰哱哴哵哶',
    '嘝嘠嘡嘢嘥嘦嘨嘩嘪嘫嘮嘯嘰嘳嘵嘷',
    '圥圦圧圫圱圲圴圵圶圷圸圼圽圿坁坃',
    '塒塓塕塖塗塙塚塛塜塝塟塠塡塢塣塤',
]
for (var i = 0; i < lines.length; ++i) {
    print(lines[i]);
    var db_name = lines[i];
    var coll_name = lines[i];
    var database = db.getSiblingDB(db_name);
    var coll = assertCreateCollection(database, coll_name);
    // 删除集合
    var cmdRes = database.runCommand({ drop: coll_name });
    assert(cmdRes.ok === 1, tojson(cmdRes));
    // 删除数据库
    var cmdRes = database.runCommand({ dropDatabase: 1 });
    assert(cmdRes.ok === 1, tojson(cmdRes));
}

print("done with gb18030_db.js")
}());
