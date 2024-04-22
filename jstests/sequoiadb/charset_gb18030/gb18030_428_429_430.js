/***************************************** 
@description : DDS-428:使用连接串方式指定字符集
               DDS-429:多个shell连接相同数据库指定字符集
               DDS-430:多个shell连接不同数据库指定字符集
@author      : wuyan
@create_time : 2023/11/30
@lastModify_time : 
******************************************/

( function()
{
   "use strict";
   var connInfo = db.getMongo().host;
   var dbName = "testcs428";
   var dbName1 = "testcs430";
   var connString1 = "mongodb://" + connInfo + "/" + dbName + "?charset=gb18030";
   print( "---connectstring1==" + connString1 );
   var ret1 = runMongoProgram( "mongo", connString1, "jstests/sequoiadb/charset_gb18030/lib/testGB18030.js" );
   assert.eq( ret1, 0 );
   var connString2 = "mongodb://" + connInfo + "/" + dbName + "?charset=utf8";
   print( "---connectstring2==" + connString2 );
   var ret2 = runMongoProgram( "mongo", connString2, "jstests/sequoiadb/charset_gb18030/lib/testUTF8.js" );
   assert.eq( ret2, 0 );

   var connString3 = "mongodb://" + connInfo + "/" + dbName1 + "?charset=gb18030";
   print( "---connectstring3==" + connString3 );
   var ret3 = runMongoProgram( "mongo", connString3, "jstests/sequoiadb/charset_gb18030/lib/testGB18030.js" );
   assert.eq( ret3, 0 );
}() )