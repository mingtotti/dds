/*
 * @Author        : huangxiaoni
 * @CreateTime    : 2023-12-05
 * @LastEditors   : huangxiaoni
 * @LastEditTime  : 2023-12-11
 * @Description   : DDS-646 / DDS-651 / DDS-657 / DDS-658 / DDS-642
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
      // open backupCursor
      cursor = db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursor: {} }] );
      var obj = cursor.next();
      var backupId = obj.metadata.backupId;

      // $backupCursorExtend, parameter verify

      // backupId invalid
      // backupId is ""
      try
      {
         db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursorExtend: { backupId: "", timestamp: Timestamp( 0, 0 ) } }] );
         assert.eq( "fail", "success" );
      } catch( e )
      {
         // The 'backupId' parameter of the $backupCursorExtend stage must be a BinData value, but found: string
         assert.eq( 14, e.code );
      }
      // backupId is null
      try
      {
         // The 'backupId' parameter of the $backupCursorExtend stage must be a BinData value, but found: null
         db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursorExtend: { backupId: null, timestamp: Timestamp( 0, 0 ) } }] );
         assert.eq( "fail", "success" );
      } catch( e )
      {
         assert.eq( 14, e.code );
      }
      // backupId not exist or backup closed
      cursor.close();
      try
      {
         db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursorExtend: { backupId: ObjectId(), timestamp: Timestamp( 0, 0 ) } }] );
         assert.eq( "fail", "success" );
      }
      catch( e )
      {
         // The 'backupId' parameter of the $backupCursorExtend stage must be a UUID value, but found: objectId
         assert.eq( 14, e.code );
      }

      // timestamp invalid
      cursor = db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursor: {} }] );
      var obj = cursor.next();
      var backupId = obj.metadata.backupId;
      // timestamp is "123"
      try
      {
         db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursorExtend: { backupId: backupId, timestamp: "123" } }] );
         assert.eq( "fail", "success" );
      } catch( e )
      {
         // The 'timestamp' parameter of the $backupCursorExtend stage must be a Timestamp value, but found: string
         assert.eq( 14, e.code );
      }
      // timestamp is null
      try
      {
         db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursorExtend: { backupId: backupId, timestamp: null } }] );
         assert.eq( "fail", "success" );
      } catch( e )
      {
         // The 'timestamp' parameter of the $backupCursorExtend stage must be a Timestamp value, but found: null
         assert.eq( 14, e.code );
      }

      // without parameter
      try
      {
         db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursorExtend: {} }] );
         assert.eq( "fail", "success" );
      } catch( e )
      {
         // Required parameter missing: backupId
         assert.eq( 72, e.code );
      }

      // missing parameter
      // missing backupId
      try
      {
         db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursorExtend: { backupId: backupId } }] );
         assert.eq( "fail", "success" );
      } catch( e )
      {
         // Required parameter missing: timestamp
         assert.eq( 72, e.code );
      }
      // missing timestamp
      try
      {
         db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursorExtend: { timestamp: Timestamp( 0, 0 ) } }] );
         assert.eq( "fail", "success" );
      } catch( e )
      {
         // Required parameter missing: backupId
         assert.eq( 72, e.code );
      }

      cursor.close();
      MongoRunner.stopMongod( conn );
   }
   finally
   {
      cursor.close()
   }
} )();
