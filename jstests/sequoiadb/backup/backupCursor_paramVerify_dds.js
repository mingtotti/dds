/*
 * @Author        : huangxiaoni
 * @CreateTime    : 2023-12-05
 * @LastEditors   : huangxiaoni
 * @LastEditTime  : 2023-12-11
 * @Description   : DDS-645 / DDS-648 / DDS-649 / DDS-650 / DDS-673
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
      cursor = db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursor: { thisBackupName: "bak_1", incrementalBackup: true } }] );
      cursor.next();
      cursor.close();

      // thisBackupName invalid
      // thisBackupName is exist
      try
      {
         cursor = db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursor: { thisBackupName: "bak_1", incrementalBackup: true } }] );
         cursor.next();
         assert.eq( "fail", "success" );
      } catch( e )
      {
         // Invalid argument
         assert.eq( 2, e.code );
      }
      // thisBackupName is null
      try
      {
         db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursor: { thisBackupName: null, incrementalBackup: true } }] );
         assert.eq( "fail", "success" );
      } catch( e )
      {
         // The 'thisBackupName' parameter of the $backupCursor stage must be a string value, but found: null
         assert.eq( 14, e.code );
      }

      // incrementalBackup invalid
      // incrementalBackup is "xxx"
      try
      {
         db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursor: { thisBackupName: "bak_2", incrementalBackup: "true" } }] );
         assert.eq( "fail", "success" );
      } catch( e )
      {
         // incrementalBackup' parameter of the $backupCursor stage must be a boolean value, but found: string
         assert.eq( 14, e.code );
      }
      // incrementalBackup is null
      try
      {
         db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursor: { thisBackupName: "bak_2", incrementalBackup: null } }] );
         assert.eq( "fail", "success" );
      } catch( e )
      {
         // The 'incrementalBackup' parameter of the $backupCursor stage must be a boolean value, but found: null
         assert.eq( 14, e.code );
      }

      // srcBackupName invalid
      // srcBackupName is not exist
      try
      {
         db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursor: { thisBackupName: "bak_2", incrementalBackup: true, srcBackupName: "xxx" } }] );
         assert.eq( "fail", "success" );
      } catch( e )
      {
         // No such file or directory
         assert.eq( 8, e.code );
      }
      // srcBackupName is null
      try
      {
         db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursor: { thisBackupName: "bak_2", incrementalBackup: true, srcBackupName: null } }] );
         assert.eq( "fail", "success" );
      } catch( e )
      {
         // The 'srcBackupName' parameter of the $backupCursor stage must be a string value, but found: null
         assert.eq( 14, e.code );
      }
      // srcBackupName is ""
      try
      {
         db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursor: { thisBackupName: "bak_2", incrementalBackup: true, srcBackupName: "" } }] );
         assert.eq( "fail", "success" );
      } catch( e )
      {
         // 72：'srcBackupName' needs to be a non-empty string
         assert.eq( 72, e.code );
      }

      // disableIncrementalBackup invalid
      // disableIncrementalBackup is "xxx"
      try
      {
         db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursor: { disableIncrementalBackup: "true" } }] );
         assert.eq( "fail", "success" );
      } catch( e )
      {
         // The 'disableIncrementalBackup' parameter of the $backupCursor stage must be a boolean value, but found: string
         assert.eq( 14, e.code );
      }
      // disableIncrementalBackup is null
      try
      {
         db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursor: { disableIncrementalBackup: null } }] );
         assert.eq( "fail", "success" );
      } catch( e )
      {
         // The 'disableIncrementalBackup' parameter of the $backupCursor stage must be a boolean value, but found: null
         assert.eq( 14, e.code );
      }

      // missing parameter
      // missing incrementalBackup
      try
      {
         // 'thisBackupName' and 'srcBackupName' parameters are only allowed when 'incrementalBackup' is true
         db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursor: { thisBackupName: "bak_1" } }] );
         assert.eq( "fail", "success" );
      } catch( e )
      {
         assert.eq( 72, e.code );
      }
      // missing thisBackupName
      try
      {
         db.getSiblingDB( 'admin' ).aggregate( [{ $backupCursor: { incrementalBackup: true } }] );
         assert.eq( "fail", "success" );
      } catch( e )
      {
         // 'thisBackupName' needs to exist when incrementalBackup=true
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
