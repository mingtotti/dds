/***************************************** 
@description : DDS-433:mongoshell指定字符集参数规格验证
@author      : wuyan
@create_time : 2023/11/30
@lastModify_time : 
******************************************/
( function()
{
   "use strict";
   var connInfo = db.serverStatus().host;
   var connString = "mongodb://" + connInfo;
   var ret = runMongoProgram( "mongo", connString, "--charset", "utf16", "jstests/sequoiadb/charset_gb18030/lib/testGB18030.js" );
   assert.eq( ret, 1 );
   var ret1 = runMongoProgram( "mongo", connString, "--charset", "utf8|gb18030", "jstests/sequoiadb/charset_gb18030/lib/testUTF8.js" );
   assert.eq( ret1, 1 );
}() )