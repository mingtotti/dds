/*
 * @Author        : huangxiaoni
 * @CreateTime    : 2023-12-05
 * @LastEditors   : huangxiaoni
 * @LastEditTime  : 2023-12-07
 * @Description   : DDS-655 / DDS-656 / DDS-643 / DDS-664
 */

load( 'jstests/sequoiadb/backup/_backup_helpers.js' );

( function()
{
   'use strict';

   // Grab the storage engine, default is wiredTiger
   var storageEngine = jsTest.options().storageEngine || "wiredTiger";
   if( storageEngine !== "wiredTiger" )
   {
      jsTest.log( 'Skipping test because storageEngine is not "wiredTiger"' );
      return;
   }

   // Run the original instance and fill it with data.
   var dbPath = MongoRunner.dataPath + 'original';
   var conn = MongoRunner.runMongod( {
      dbpath: dbPath,
   } );
   fillData( conn );
   var db = conn.getDB( "admin" );

   // $backupCursor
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

      // $backupCursorExtend, timestamp is 0
      db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursorExtend: { backupId: backupId, timestamp: Timestamp( 0, 0 ) } }] );
      fillData( conn );
      // $backupCursorExtend, timestamp = current time
      db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursorExtend: { backupId: backupId, timestamp: Timestamp( Math.floor( Date.now() / 1000 ), 1 ) } }] );
      fillData( conn );
      // $backupCursorExtend, timestamp > current time
      db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursorExtend: { backupId: backupId, timestamp: Timestamp( Math.floor( Date.now() / 1000 ) + 5, 2 ) } }] );
      fillData( conn );
      var hashesOrig = computeHashes( conn );
      // $backupCursorExtend, timestamp < current time
      db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursorExtend: { backupId: backupId, timestamp: Timestamp( Math.floor( Date.now() / 1000 ) - 5, 0 ) } }] );

      // open backupCursor status, createBackup failed
      assert.eq( true, cursor.hasNext() );
      var backupPath = MongoRunner.dataPath + 'backup';
      var rc = db.adminCommand( { createBackup: 1, backupDir: backupPath } );
      assert.eq( 29102, rc.code );

      // close backupCursor
      cursor.close();

      // createBackup
      var backupPath = backup( conn, true );

      // 监控进行中的备份任务，此处只简单测试接口执行成功
      db.getSiblingDB( "admin" ).aggregate( [{ $currentOp: {} }, { $match: { "command.createBackup": { $exists: true } } }] );

      MongoRunner.stopMongod( conn );

      // Run the backup instance.
      var conn = MongoRunner.runMongod( {
         dbpath: backupPath,
         noCleanData: true,
      } );

      // check results
      var hashesBackup = computeHashes( conn );
      assert.hashesEq( hashesOrig, hashesBackup );

      // stop mongod
      MongoRunner.stopMongod( conn );
   }
   finally
   {
      cursor.close()
   }

} )();
