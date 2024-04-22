/*
 * @Author        : huangxiaoni
 * @CreateTime    : 2023-12-05
 * @LastEditors   : huangxiaoni
 * @LastEditTime  : 2023-12-07
 * @Description   : DDS-639 / DDS-640 / DDS-641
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

   var cursor1 = null;
   var cursor2 = null;
   var cursor3 = null;
   try
   {
      // 首次开启物理增量备份
      var cursor1 = db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursor: { thisBackupName: "bak_1", incrementalBackup: true } }] );
      if( cursor1.itcount < 5 )
      {
         assert( "check failed" );
      }
      cursor1.close();

      // 非首次开启物理增量备份
      var cursor2 = db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursor: { thisBackupName: "bak_2", incrementalBackup: true, srcBackupName: "bak_1" } }] );
      if( cursor2.itcount < 5 )
      {
         assert( "check failed" );
      }
      cursor2.close();

      // 关闭物理增量备份
      var cursor3 = db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursor: { disableIncrementalBackup: false } }] );
      if( cursor3.itcount < 5 )
      {
         assert( "check failed" );
      }
      cursor3.close();
   }
   finally
   {
      cursor1.close();
      cursor2.close();
      cursor3.close();
   }

   MongoRunner.stopMongod( conn );
} )();
