/*
 * @Author        : huangxiaoni
 * @CreateTime    : 2023-12-05
 * @LastEditors   : huangxiaoni
 * @LastEditTime  : 2023-12-20
 * @Description   : DDS-629:指定备份到目录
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
   var hashesOrig = computeHashes( conn );

   // backup to dir
   var adminDB = conn.getDB( 'admin' );
   var backupPathBase = MongoRunner.dataPath + 'backup';
   var backupPath = backupPathBase + '/629/';
   mkdir( backupPath );
   assert.commandWorked( adminDB.runCommand( { createBackup: 1, backupDir: backupPath } ) );
   MongoRunner.stopMongod( conn );

   // Run the backup instance.
   var conn = MongoRunner.runMongod( {
      dbpath: backupPath,
      noCleanData: true,
   } );

   // check results
   var hashesBackup = computeHashes( conn );
   assert.hashesEq( hashesOrig, hashesBackup );

   MongoRunner.stopMongod( conn );

   // rm -rf backupDir
   assert.eq( 0, runProgram( 'rm', '-rf', backupPath ) );
} )();
