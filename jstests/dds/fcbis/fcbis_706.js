/*
 * @Description   : DDS-706:源节点为fileCopyBased同步，目标节点为logic同步
 * @Author        : huangxiaoni
 * @CreateTime    : 2024-03-05
 * @LastEditors   : huangxiaoni
 * @LastEditTime  : 2024-03-05
 */

( function()
{
   "use strict";

   load( "jstests/replsets/rslib.js" );

   const testName = "fcbis_test_706";
   const dbName = "fcbis_db_706";
   const collName = "fcbis_coll_706";

   const rst = new ReplSetTest( {
      name: testName,
      nodes: [
         { "setParameter": { "initialSyncMethod": "fileCopyBased" } },
         { "rsConfig": { "priority": 0 }, "setParameter": { "initialSyncMethod": "fileCopyBased" } },
         { "rsConfig": { "priority": 0 }, "setParameter": { "initialSyncMethod": "fileCopyBased" } }
      ]
   } );
   rst.startSet();
   rst.initiate();
   rst.awaitSecondaryNodes();

   const primary = rst.getPrimary();
   const primaryDB = primary.getDB( dbName );
   const primaryColl = primaryDB[collName];
   const secondary = rst.getSecondary();
   const secondaryDB = secondary.getDB( dbName );

   assert.commandWorked( primaryColl.insert( { "_id": "a" }, { "writeConcern": { "w": 2 } } ) );

   jsTestLog( "Restarting secondary, initialSyncMethod is logic." );
   rst.restart( secondary, {
      "startClean": true,
      "setParameter": {
         "initialSyncMethod": "logical",
         "logComponentVerbosity": "{replication:{initialSync:{verbosity: 5}}}",
      }
   } );
   rst.awaitReplication();
   rst.awaitSecondaryNodes();
   reconnect( secondary );

   // check results
   jsTestLog( "Check primaryHash and secondaryHash md5." );
   const primaryHash = primaryDB.runCommand( { "dbHash": 1 } );
   const secondaryHash = secondaryDB.runCommand( { "dbHash": 1 } );
   assert.eq( primaryHash.md5, secondaryHash.md5, 'primaryHash and secondaryHash do not match' );

   rst.stopSet();
} )();