/*
 * @Description   : DDS-710:initialSyncMethod参数校验
 * @Author        : huangxiaoni
 * @CreateTime    : 2024-03-07
 * @LastEditors   : huangxiaoni
 * @LastEditTime  : 2024-03-09
 */

( function()
{
   "use strict";

   load( 'jstests/libs/fail_point_util.js' );

   const testName = "fcbis_test_710";
   const dbName = "fcbis_db_710";
   const collName = "fcbis_coll_710";

   const rst = new ReplSetTest( {
      name: testName,
      nodes: [{}, { "rsConfig": { "priority": 0 } }],
   } );
   rst.startSet();
   rst.initiate();

   const primary = rst.getPrimary();
   const primaryDB = primary.getDB( dbName );
   const primaryColl = primaryDB[collName];

   assert.commandWorked( primaryColl.insert( { "_id": "a" }, { "writeConcern": { "w": 2 } } ) );

   // add node, invalid initialSyncMethod
   jsTestLog( "Add node, initialSyncMethod invalid." );
   const initialSyncNode = rst.add( {
      rsConfig: { priority: 0 },
      setParameter: {
         initialSyncMethod: "test",
         "failpoint.initialSyncHangBeforeFinish": tojson( { mode: "alwaysOn" } ),
         numInitialSyncAttempts: 2,
      },
   } );
   rst.reInitiate();
   rst.waitForState( initialSyncNode, ReplSetTest.State.STARTUP_2 );
   let initialSyncHangBeforeFinish = configureFailPoint( initialSyncNode, "initialSyncHangBeforeFinish" );
   initialSyncHangBeforeFinish.wait();
   try
   {
      let res = assert.commandWorked( initialSyncNode.adminCommand( { replSetGetStatus: 1 } ) );
      assert.eq( "logical", res.initialSyncStatus.method, res );
   } catch( error )
   {
      throw error;
   }
   finally
   {
      initialSyncHangBeforeFinish.off();
   }
   rst.awaitReplication();
   rst.awaitSecondaryNodes();

   const secondary = rst.getSecondary();
   const secondaryDB = secondary.getDB( dbName );

   // check results
   const primaryHash = primaryDB.runCommand( { dbHash: 1 } );
   const secondaryHash = secondaryDB.runCommand( { dbHash: 1 } );
   assert.eq( primaryHash.md5, secondaryHash.md5, 'primaryHash and secondaryHash do not match' );

   rst.stopSet();
} )();