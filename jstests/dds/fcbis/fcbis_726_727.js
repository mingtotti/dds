/*
 * @Description   : DDS-726:同步源节点跟目标节点均为普通加密方式
                    DDS-727:同步源节点跟目标节点均为国密加密方式
 * @Author        : huangxiaoni
 * @CreateTime    : 2023-12-05
 * @LastEditors   : huangxiaoni
 * @LastEditTime  : 2024-01-18
 */

( function()
{
   "use strict";

   load( "jstests/libs/fail_point_util.js" );

   const keyFile = "jstests/dds/fcbis/ekf";
   run( "chmod", "600", keyFile );

   const testName = "fcbis_test_726";
   const dbName = "fcbis_db_726";
   const collName = "fcbis_coll_726";

   // 源节点和同步节点都开启国密
   runTest(
      [
         { enableEncryption: "", encryptionCipherMode: "SM4-CBC", encryptionKeyFile: keyFile },
         { rsConfig: { priority: 0 } }
      ],
      { enableEncryption: "", encryptionCipherMode: "SM4-CBC", encryptionKeyFile: keyFile },
      ( rst, initialSyncNode ) =>
      {
         let res = assert.commandWorked(
            initialSyncNode.adminCommand( { replSetGetStatus: 1 } )
         );
         assert.eq( rst.getPrimary().name, res.syncSourceHost, res );
      }
   );

   // 源节点和同步节点都开启AES256-CBC
   runTest(
      [
         {
            enableEncryption: "",
            encryptionCipherMode: "AES256-CBC",
            encryptionKeyFile: keyFile
         },
         {
            rsConfig: { priority: 0 }
         }
      ],
      {
         enableEncryption: "",
         encryptionCipherMode: "AES256-CBC",
         encryptionKeyFile: keyFile
      },
      ( rst, initialSyncNode ) =>
      {
         let res = assert.commandWorked(
            initialSyncNode.adminCommand( { replSetGetStatus: 1 } )
         );
         assert.eq( rst.getPrimary().name, res.syncSourceHost, res );
      }
   );

   function runTest ( nodesConfig, newMemberConfig, assertFunc )
   {
      const rst = new ReplSetTest( {
         name: testName,
         nodes: nodesConfig,
      } );
      rst.startSet();
      rst.initiate();
      rst.awaitSecondaryNodes();

      const primary = rst.getPrimary();
      const primaryDB = primary.getDB( dbName );
      const primaryColl = primaryDB[collName];

      assert.commandWorked( primaryColl.insert( { "_id": "a" }, { "writeConcern": { "w": 2 } } ) );

      jsTestLog( "Add node, initialSyncMethod is fileCopyBased." );
      let defaultConfig = {
         rsConfig: { priority: 0 },
         setParameter: {
            initialSyncMethod: "fileCopyBased",
            "failpoint.fCBISHangAfterFileCloning": tojson( { mode: "alwaysOn" } ),
         },
      };
      let config = Object.assign( defaultConfig, newMemberConfig );
      const initialSyncNode = rst.add( config );
      rst.reInitiate();
      rst.waitForState( initialSyncNode, ReplSetTest.State.STARTUP_2 );
      let fCBISHangAfterFileCloning = configureFailPoint( initialSyncNode, "fCBISHangAfterFileCloning"
      );
      fCBISHangAfterFileCloning.wait();

      try
      {
         assertFunc( rst, initialSyncNode );
      } catch( error )
      {
         throw error;
      }
      finally
      {
         fCBISHangAfterFileCloning.off();
      }
      rst.awaitReplication();
      rst.awaitSecondaryNodes();

      const secondary = rst.getSecondary();
      const secondaryDB = secondary.getDB( dbName );

      // check results
      jsTestLog( "Check primaryHash and secondaryHash md5." );
      const primaryHash = primaryDB.runCommand( { "dbHash": 1 } );
      const secondaryHash = secondaryDB.runCommand( { "dbHash": 1 } );
      assert.eq( primaryHash.md5, secondaryHash.md5, 'primaryHash and secondaryHash do not match' );

      rst.stopSet();
   }
} )();
