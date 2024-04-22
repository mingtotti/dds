/*
 * @Author        : huangxiaoni
 * @CreateTime    : 2023-12-05
 * @LastEditors   : huangyouquan
 * @LastEditTime  : 2023-01-15
 * @Description   : DDS-652:backupDir参数校验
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

   // multiple dir not existing
   var adminDB = conn.getDB( 'admin' );
   var backupPathBase = MongoRunner.dataPath + jsTestName() + '/backup/652/';
   mkdir( backupPathBase );
   var backupPath = backupPathBase + '1/2/3/4/5';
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
