/*
 * @Author        : huangxiaoni
 * @CreateTime    : 2023-12-05
 * @LastEditors   : huangxiaoni
 * @LastEditTime  : 2023-12-07
 * @Description   : DDS-661:指定备份到tar包并恢复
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

   // createBackup + archive, folder not existing.
   var backupPath = backupArchive( conn, true );
   MongoRunner.stopMongod( conn );

   // tar -xf backup.tar
   assert.eq( 0, runProgram( 'tar', '-xf', backupPath + '/backup.tar', '-C', backupPath ) );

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
