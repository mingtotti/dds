/*
 * @Description   : DDS-705:源节点为logic同步，目标节点为fileCopyBased同步
                    DDS-707:同步节点logic同步方式修改为fileCopyBased
 * @Author        : huangxiaoni
 * @CreateTime    : 2023-12-05
 * @LastEditors   : huangxiaoni
 * @LastEditTime  : 2024-01-18
 */

( function()
{
   "use strict";

   load( "jstests/replsets/rslib.js" );

   const testName = "fcbis_test_705";
   const dbName = "fcbis_db_705";
   const collName = "fcbis_coll_705";

   const rst = new ReplSetTest( {
      name: testName,
      nodes: [
         {},
         { "rsConfig": { "priority": 0 } },
         { "rsConfig": { "priority": 0 } }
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

   jsTestLog( "Restarting secondary, initialSyncMethod is fileCopyBased." );
   rst.restart( secondary, {
      "startClean": true,
      "setParameter": {
         "initialSyncMethod": "fileCopyBased",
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