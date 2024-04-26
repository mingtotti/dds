/*
 * @Description   : DDS-728:同步源节点跟目标节点加密方式不同
 * @Author        : huangxiaoni
 * @CreateTime    : 2024-03-07
 * @LastEditors   : huangxiaoni
 * @LastEditTime  : 2024-03-09
 */

( function()
{
   "use strict";

   load( "jstests/libs/fail_point_util.js" );

   const keyFile = "jstests/dds/fcbis/ekf";
   run( "chmod", "600", keyFile );

   const testName = "fcbis_test_728";
   const dbName = "fcbis_db_728";
   const collName = "fcbis_coll_728";

   const rst = new ReplSetTest( {
      name: testName,
      nodes: [
         {
            enableEncryption: "",
            encryptionCipherMode: "SM4-CBC",
            encryptionKeyFile: keyFile,
         },
         {
            enableEncryption: "",
            encryptionCipherMode: "AES256-CBC",
            encryptionKeyFile: keyFile,
         },
      ],
   } );
   rst.startSet();
   rst.initiate();

   const primary = rst.getPrimary();
   const primaryDB = primary.getDB( dbName );
   const primaryColl = primaryDB[collName];

   assert.commandWorked( primaryColl.insert( { "_id": "a" }, { "writeConcern": { "w": 2 } } ) );

   jsTestLog( "Add node, initialSyncMethod is fileCopyBased." );
   const initialSyncNode = rst.add( {
      rsConfig: { priority: 0 },
      setParameter: {
         initialSyncMethod: "fileCopyBased",
         "failpoint.initialSyncHangBeforeFinish": tojson( { mode: "alwaysOn" } ),
         numInitialSyncAttempts: 2,
      },
   } );
   rst.reInitiate();
   rst.waitForState( initialSyncNode, ReplSetTest.State.STARTUP_2 );
   let initialSyncHangBeforeFinish = configureFailPoint(
      initialSyncNode,
      "initialSyncHangBeforeFinish"
   );
   initialSyncHangBeforeFinish.wait();
   try
   {
      let res = assert.commandWorked(
         initialSyncNode.adminCommand( { replSetGetStatus: 1 } )
      );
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
