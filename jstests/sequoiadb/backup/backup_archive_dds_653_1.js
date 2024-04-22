/*
 * @Author        : huangxiaoni
 * @CreateTime    : 2023-12-05
 * @LastEditors   : huangyouquan
 * @LastEditTime  : 2023-01-15
 * @Description   : DDS-653:archive参数校验：多级目录不存在、包含特殊字符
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
   var backupPathBase = MongoRunner.dataPath + jsTestName() + '/backup';
   mkdir( backupPathBase );
   var backupPath = backupPathBase + '/1/2.1/3-1/4_1/5';
   var adminDB = conn.getDB( 'admin' );
   assert.commandWorked( adminDB.runCommand( { createBackup: 1, archive: backupPath + "/backup.tar" } ) );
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
   assert.eq( 0, runProgram( 'rm', '-rf', backupPathBase ) );
} )();
