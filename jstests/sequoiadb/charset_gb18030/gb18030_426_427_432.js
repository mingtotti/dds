/***************************************** 
@description : DDS-426:使用--charset参数指定字符集
               DDS-427:多个shell端连接相同节点，分别指定不同字符集
               DDS-432:执行脚本设置字符集
@author      : wuyan
@create_time : 2023/11/30
@lastModify_time : 
******************************************/

( function()
{
   "use strict";
   var connInfo = db.getMongo().host;
   var connString = "mongodb://" + connInfo;
   print( "---connString==" + connString );
   var ret = runMongoProgram( "mongo", connString, "--charset", "gb18030", "jstests/sequoiadb/charset_gb18030/lib/testGB18030.js" );
   assert.eq( ret, 0 );
   var ret1 = runMongoProgram( "mongo", connString, "--charset", "utf8", "jstests/sequoiadb/charset_gb18030/lib/testUTF8.js" );
   assert.eq( ret1, 0 );
}() )