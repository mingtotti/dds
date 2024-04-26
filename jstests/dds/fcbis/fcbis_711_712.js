/*
 * @Description   : DDS-711:fileBaseInitialSyncMaxLagSec参数校验
                    DDS-712:fileBaseInitialSyncMaxCyclesWithoutProgress参数校验
 * @Author        : huangxiaoni
 * @CreateTime    : 2024-03-07
 * @LastEditors   : huangxiaoni
 * @LastEditTime  : 2024-03-09
 */

( function()
{
   "use strict";

   load( "jstests/replsets/rslib.js" );

   const testName = "fcbis_test_711_712";
   const dbName = "fcbis_db_711_712";
   const collName = "fcbis_coll_711_712";

   // valid fileBasedInitialSyncMaxLagSec and fileBasedInitialSyncMaxCyclesWithoutProgress
   // min value
   runTest( 0, 1 );
   // default value
   runTest( 300, 3 );
   // middle value
   runTest( 1000000, 1000000 );
   // max int32
   runTest( 2147483647, 2147483647 );

   function runTest ( fileBasedInitialSyncMaxLagSecValue, fileBasedInitialSyncMaxCyclesWithoutProgressValue )
   {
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

      jsTestLog( "Restarting secondary, set valid fileBasedInitialSyncMaxLagSec and fileBasedInitialSyncMaxCyclesWithoutProgress." );
      rst.restart( secondary, {
         "startClean": true,
         "setParameter": {
            "initialSyncMethod": "fileCopyBased",
            "fileBasedInitialSyncMaxLagSec": fileBasedInitialSyncMaxLagSecValue,
            "fileBasedInitialSyncMaxCyclesWithoutProgress": fileBasedInitialSyncMaxCyclesWithoutProgressValue,
            "numInitialSyncAttempts": 2
         }
      } );
      rst.awaitReplication();
      rst.awaitSecondaryNodes();
      reconnect( secondary );

      // check parameters
      const paramInfo = secondary.adminCommand( { getParameter: "*" } );
      assert.eq( fileBasedInitialSyncMaxLagSecValue, paramInfo.fileBasedInitialSyncMaxLagSec );
      assert.eq( fileBasedInitialSyncMaxCyclesWithoutProgressValue, paramInfo.fileBasedInitialSyncMaxCyclesWithoutProgress );

      // check data
      const primaryHash = primaryDB.runCommand( { "dbHash": 1 } );
      const secondaryHash = secondaryDB.runCommand( { "dbHash": 1 } );
      assert.eq( primaryHash.md5, secondaryHash.md5, 'primaryHash and secondaryHash do not match' );

      rst.stopSet();
   }
} )();