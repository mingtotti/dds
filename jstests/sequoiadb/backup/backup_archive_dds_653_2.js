/*
 * @Author        : huangxiaoni
 * @CreateTime    : 2023-12-05
 * @LastEditors   : huangxiaoni
 * @LastEditTime  : 2023-12-11
 * @Description   : DDS-653:archive参数校验：parameter invalid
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

   // backup, archive not absolute path
   assert.commandFailed( adminDB.runCommand( { createBackup: 1, archive: "backup" } ) );

   // repeated backup, archive file exist
   assert.commandWorked( adminDB.runCommand( { createBackup: 1, archive: backupPath + '/backup.tar' } ) );
   assert.commandFailed( adminDB.runCommand( { createBackup: 1, archive: backupPath + '/backup.tar' } ) );
   assert.eq( 0, runProgram( 'rm', '-rf', backupPath ) );

   // backup, archive is ""/null
   assert.commandFailed( adminDB.runCommand( { createBackup: 1, archive: "" } ) );
   assert.commandFailed( adminDB.runCommand( { createBackup: 1, archive: null } ) );

   MongoRunner.stopMongod( conn );
} )();
