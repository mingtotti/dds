/*
 * @Description   : DDS-704:同步节点配置fileCopyBased同步方式，完成数据同步后升主，继续做数据操作
 * @Author        : huangxiaoni
 * @CreateTime    : 2024-03-05
 * @LastEditors   : huangxiaoni
 * @LastEditTime  : 2024-03-05
 */

( function()
{
   "use strict";

   load( "jstests/replsets/rslib.js" );

   const testName = "fcbis_test_704";
   const dbName = "fcbis_db_704";
   const collName = "fcbis_coll_704";

   const rst = new ReplSetTest( {
      name: testName,
      nodes: [
         { "setParameter": { "initialSyncMethod": "fileCopyBased" } },
         { "rsConfig": { "priority": 0 }, "setParameter": { "initialSyncMethod": "fileCopyBased" } }
      ]
   } );
   rst.startSet();
   rst.initiate();
   rst.awaitSecondaryNodes();

   const primary = rst.getPrimary();
   const primaryDB = primary.getDB( dbName );
   const primaryColl = primaryDB[collName];

   assert.commandWorked( primaryColl.insert( { "_id": "a1" }, { "writeConcern": { "w": 2 } } ) );

   assert.commandWorked( primaryDB.adminCommand( { "replSetStepDown": 60, "force": true } ) );

   const newPrimary = rst.getPrimary();
   const newPrimaryDB = newPrimary.getDB( dbName );
   const newPrimaryColl = newPrimaryDB.getCollection( collName );
   const newSecondary = rst.getSecondary();
   const newSecondaryDB = newSecondary.getDB( dbName );
   assert.commandWorked( newPrimaryColl.insert( { "_id": "a2" }, { "writeConcern": { "w": 2 } } ) );

   // check results
   jsTestLog( "Check primaryHash and secondaryHash md5." );
   const primaryHash = newPrimaryDB.runCommand( { "dbHash": 1 } );
   const secondaryHash = newSecondaryDB.runCommand( { "dbHash": 1 } );
   assert.eq( primaryHash.md5, secondaryHash.md5, 'primaryHash and secondaryHash do not match' );

   rst.stopSet();
} )();