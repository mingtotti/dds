/***************************************** 
@description : DDS-428:ʹ�����Ӵ���ʽָ���ַ���
               DDS-429:���shell������ͬ���ݿ�ָ���ַ���
               DDS-430:���shell���Ӳ�ͬ���ݿ�ָ���ַ���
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
   var ret1 = runMongoProgram( "mongo", connString1, "jstests/dds/charset_gb18030/lib/testGB18030.js" );
   assert.eq( ret1, 0 );
   var connString2 = "mongodb://" + connInfo + "/" + dbName + "?charset=utf8";
   print( "---connectstring2==" + connString2 );
   var ret2 = runMongoProgram( "mongo", connString2, "jstests/dds/charset_gb18030/lib/testUTF8.js" );
   assert.eq( ret2, 0 );

   var connString3 = "mongodb://" + connInfo + "/" + dbName1 + "?charset=gb18030";
   print( "---connectstring3==" + connString3 );
   var ret3 = runMongoProgram( "mongo", connString3, "jstests/dds/charset_gb18030/lib/testGB18030.js" );
   assert.eq( ret3, 0 );
}() )