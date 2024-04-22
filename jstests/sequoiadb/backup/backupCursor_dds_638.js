/*
 * @Author        : huangxiaoni
 * @CreateTime    : 2023-12-05
 * @LastEditors   : huangxiaoni
 * @LastEditTime  : 2023-12-07
 * @Description   : DDS-638
 */

load( 'jstests/sequoiadb/backup/_backup_helpers.js' );

( function()
{
   'use strict';

   // Run the original instance and fill it with data.
   var dbPath = MongoRunner.dataPath + 'original';
   var conn = MongoRunner.runMongod( {
      dbpath: dbPath,
   } );
   fillData( conn );
   var db = conn.getDB( "admin" );

   var cursor = null;
   try
   {
      cursor = db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursor: {} }] );
      var backupId = null;
      while( cursor.hasNext() )
      {
         var obj = cursor.next();
         // 包含backupId，获取backupId
         if( obj.hasOwnProperty( "metadata" ) )
         {
            // 判断key长度
            assert.eq( 5, Object.keys( obj.metadata ).length );
            backupId = obj.metadata.backupId;
         }
         // 判断backupId不为空
         assert.neq( null, backupId );

         // 判断ns/uuid等
         if( obj.hasOwnProperty( "ns" ) && obj.ns == "admin.system.version" )
         {
            assert.eq( 5, Object.keys( obj ).length );
            var backupCLUUID = obj.uuid;
            var expCLUUID = db.getSiblingDB( "admin" ).getCollectionInfos( { name: "system.version" } )[0].info.uuid;
            assert.eq( expCLUUID, new UUID( backupCLUUID ) );
            break;
         }
      }
      cursor.close();
   }
   finally
   {
      cursor.close()
   }

   MongoRunner.stopMongod( conn );
} )();
