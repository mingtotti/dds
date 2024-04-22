/***************************************** 
@description : DDS-410:设置字符集为GB18030，创建用户
@author      : chenzejia
@create_time : 2023/11/16
@lastModify_time : 
******************************************/

(function () {
    "use strict";
    load("jstests/sequoiadb/charset_gb18030/lib/common.js");

    var userName = "用户_410";
    var password = "密码_410";
    // 创建用户
    var result = db.runCommand({ "createUser": userName, "pwd": password, "roles": ["readWrite"] })
    assert.eq(result.ok, 1);
    // 获取用户信息
    result = db.getUser(userName);
    assert.eq(result.user, userName);
    assert.eq(result.db, db.getName());
    assert.eq(result.roles[0].role, "readWrite");
    // SDBDDS-98 don't resolve,product document add constraint
    // // 认证登录
    // result = db.auth(userName, password);
    // assert.eq(result, 1);
    // // 登出
    // result = db.logout();
    // assert.eq(result.ok, 1);
    // 删除用户
    result = db.dropUser(userName);
    assert.eq(result, true);

    print("done with gb18030_410.js")
}());