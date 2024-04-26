/*
 * @Description   : DDS-770:同步源和同步节点指定数据目录和索引目录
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

   const testName = "fcbis_test_770";
   const dbName = "fcbis_db_770";
   const collName = "fcbis_coll_770";

   // 源节点和新节点都不指定数据库文件和索引文件目录
   runTest(
      [
         {
            directoryperdb: "",
            wiredTigerDirectoryForIndexes: ""
         },
         { rsConfig: { priority: 0 } },
      ],
      {
         directoryperdb: "",
         wiredTigerDirectoryForIndexes: "",
      },
      ( rst, initialSyncNode ) =>
      {
         let res = assert.commandWorked(
            initialSyncNode.adminCommand( { replSetGetStatus: 1 } )
         );
         assert.eq( rst.getPrimary().name, res.syncSourceHost, res );
      }
   );

   // 源节点不指定数据库文件和索引文件目录，新节点默认
   runTest(
      [
         {
            directoryperdb: "",
            wiredTigerDirectoryForIndexes: ""
         },
         { rsConfig: { priority: 0 } },
      ],
      {},
      ( rst, initialSyncNode ) =>
      {
         let res = assert.commandWorked(
            initialSyncNode.adminCommand( { replSetGetStatus: 1 } )
         );
         assert.eq( rst.getSecondary().name, res.syncSourceHost, res );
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

      const primary = rst.getPrimary();
      const primaryDB = primary.getDB( dbName );
      const primaryColl = primaryDB[collName];

      assert.commandWorked(
         primaryColl.insert( { _id: "a" }, { writeConcern: { w: 2 } } )
      );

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
      let fCBISHangAfterFileCloning = configureFailPoint(
         initialSyncNode,
         "fCBISHangAfterFileCloning"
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
      const primaryHash = primaryDB.runCommand( { dbHash: 1 } );
      const secondaryHash = secondaryDB.runCommand( { dbHash: 1 } );
      assert.eq( primaryHash.md5, secondaryHash.md5, 'primaryHash and secondaryHash do not match' );

      rst.stopSet();
   }
} )();
