/*
 * @Description   : DDS-711:fileBaseInitialSyncMaxLagSec参数校验
 * @Author        : huangxiaoni
 * @CreateTime    : 2024-03-07
 * @LastEditors   : huangxiaoni
 * @LastEditTime  : 2024-03-09
 */

( function()
{
   "use strict";

   load( "jstests/replsets/rslib.js" );

   const testName = "fcbis_test_711";
   const dbName = "fcbis_db_711";
   const collName = "fcbis_coll_711";

   const rst = new ReplSetTest( {
      name: testName,
      nodes: [
         {},
         { "rsConfig": { "priority": 0 } }
      ]
   } );
   rst.startSet();
   rst.initiate();

   const primary = rst.getPrimary();
   const primaryDB = primary.getDB( dbName );
   const primaryColl = primaryDB[collName];
   const secondary = rst.getSecondary();
   const secondaryDB = secondary.getDB( dbName );

   assert.commandWorked( primaryColl.insert( { "_id": "a" }, { "writeConcern": { "w": 2 } } ) );

   // invalid fileBasedInitialSyncMaxLagSec
   runTest( rst, -1 );
   runTest( rst, 2147483648 );
   runTest( rst, "test" );
   runTest( rst, null );

   function runTest ( rst, fileBasedInitialSyncMaxLagSecValue )
   {
      rst.stop( secondary, 2, { forRestart: true } );

      jsTestLog( "Restarting secondary, set invalid fileBasedInitialSyncMaxLagSec." );
      try
      {
         rst.start( secondary, {
            "restart": true,
            "startClean": true,
            "setParameter": {
               "initialSyncMethod": "fileCopyBased",
               "fileBasedInitialSyncMaxLagSec": fileBasedInitialSyncMaxLagSecValue,
               "numInitialSyncAttempts": 2
            }
         } );
         assert.eq( "expect fail", "actual success" );
      }
      catch( error )
      {
         assert.eq( "MongoDB process stopped with exit code: 2", error.message );
      }

      // 恢复节点
      rst.start( secondary, {
         "restart": true,
         "startClean": true,
         "setParameter": {
            "initialSyncMethod": "fileCopyBased",
            "fileBasedInitialSyncMaxLagSec": 300,
            "numInitialSyncAttempts": 2
         }
      } );
      rst.awaitReplication();
      rst.awaitSecondaryNodes();
      reconnect( secondary );
   }

   // check parameters
   const paramInfo = secondary.adminCommand( { getParameter: "*" } );
   assert.eq( 300, paramInfo.fileBasedInitialSyncMaxLagSec );

   // check data
   const primaryHash = primaryDB.runCommand( { "dbHash": 1 } );
   const secondaryHash = secondaryDB.runCommand( { "dbHash": 1 } );
   assert.eq( primaryHash.md5, secondaryHash.md5, 'primaryHash and secondaryHash do not match' );

   rst.stopSet();
} )();