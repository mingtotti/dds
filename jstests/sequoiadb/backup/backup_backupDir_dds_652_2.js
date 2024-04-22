/*
 * @Author        : huangxiaoni
 * @CreateTime    : 2023-12-05
 * @LastEditors   : huangxiaoni
 * @LastEditTime  : 2023-12-20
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

   // backup init
   var backupPath = MongoRunner.dataPath + 'backup';
   mkdir( backupPath );
   var adminDB = conn.getDB( 'admin' );

   // backup, backupDir not absolute path
   assert.commandFailed( adminDB.runCommand( { createBackup: 1, backupDir: "backup" } ) );

   // repeated backup, dir not empty
   assert.commandWorked( adminDB.runCommand( { createBackup: 1, backupDir: backupPath } ) );
   assert.commandFailed( adminDB.runCommand( { createBackup: 1, backupDir: backupPath } ) );
   assert.eq( 0, runProgram( 'rm', '-rf', backupPath ) );

   // backup, backupDir is ""/null
   assert.commandFailed( adminDB.runCommand( { createBackup: 1, backupDir: "" } ) );
   assert.commandFailed( adminDB.runCommand( { createBackup: 1, backupDir: null } ) );

   MongoRunner.stopMongod( conn );
} )();
