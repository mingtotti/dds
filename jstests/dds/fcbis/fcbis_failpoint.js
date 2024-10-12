/*
 * @Description   : DDS-721:failpoint.fCBISHangAfterFileCloning阶段异常
                    DDS-722:failpoint.fCBISHangBeforeDeletingOldStorageFiles阶段异常
                    DDS-723:failpoint.fCBISHangAfterDeletingOldStorageFiles阶段异常
                    DDS-724:failpoint.fCBISHangBeforeDeletingTheDeleteMarker阶段异常
                    DDS-725:failpoint.fCBISHangBeforeMovingTheNewFiles阶段异常
                    DDS-748:failpoint.fCBISHangAfterMovingTheNewFiles阶段异常
                    DDS-749:failpoint.fCBISHangBeforeSwitchingStorage阶段异常
                    DDS-750:failpoint.fCBISHangAfterAttemptingGetLastApplied阶段异常
                    DDS-771:failpoint.fCBISAllowGettingProgressAfterInitialSyncCompletes阶段异常
 * @Author        : huangxiaoni
 * @CreateTime    : 2023-12-05
 * @LastEditors   : huangxiaoni
 * @LastEditTime  : 2024-03-09
 */

( function()
{
   "use strict";

   load( "jstests/libs/fail_point_util.js" );

   const testName = "fcbis_test_721";
   const dbName = "fcbis_db_721";
   const collName = "fcbis_coll_721";

   runTest(
      [
         {},
         { rsConfig: { priority: 0 } },
      ],
      {},
      "fCBISHangAfterFileCloning",
      () => { }
   );

   runTest(
      [
         {},
         { rsConfig: { priority: 0 } },
      ],
      {},
      "fCBISHangBeforeDeletingOldStorageFiles",
      () => { }
   );

   runTest(
      [
         {},
         { rsConfig: { priority: 0 } },
      ],
      {},
      "fCBISHangAfterDeletingOldStorageFiles",
      () => { }
   );

   runTest(
      [
         {},
         { rsConfig: { priority: 0 } },
      ],
      {},
      "fCBISHangBeforeDeletingTheDeleteMarker",
      () => { }
   );

   runTest(
      [
         {},
         { rsConfig: { priority: 0 } },
      ],
      {},
      "fCBISHangBeforeMovingTheNewFiles",
      ( dbpath ) =>
      {
         const marker = cat( dbpath + "/INITIAL_SYNC_MOVING_FILES" );
         const files = marker.split( '\0' );
         let dest;
         const randomIndex = Math.floor( Math.random() * files.length );
         const filepath = files[randomIndex];
         const filename = files[randomIndex].split( '/' ).pop();
         const hasJournal = filepath.includes('journal');
         if (hasJournal) {
            dest = dbpath + "/journal/" + filename;
         } else {
            dest = dbpath + "/" + filename;
         }
         jsTestLog( "The syncing node stopped before moving the new files. Manually moving file from " + files[randomIndex] + " to " + dest );
         run( "mv", files[randomIndex], dest );
      }
   );

   runTest(
      [
         {},
         { rsConfig: { priority: 0 } },
      ],
      {},
      "fCBISHangAfterMovingTheNewFiles",
      () => { }
   );

   runTest(
      [
         {},
         { rsConfig: { priority: 0 } },
      ],
      {},
      "fCBISHangAfterAttemptingGetLastApplied",
      () => { }
   );

   function runTest ( nodesConfig, newMemberConfig, failpoint, injectFileMovingFunc )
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

      assert.commandWorked( primaryColl.insert( { _id: "a" }, { writeConcern: { w: 2 } } ) );

      let defaultConfig = {
         rsConfig: { priority: 0 },
         setParameter: {
            initialSyncMethod: "fileCopyBased",
            "logComponentVerbosity": "{ replication: { initialSync: { verbosity: 5 } } }",
         },
      };
      defaultConfig["setParameter"]["failpoint." + failpoint] = tojson( { mode: "alwaysOn" } );

      let config = Object.assign( defaultConfig, newMemberConfig );
      const initialSyncNode = rst.add( config );
      rst.reInitiate();
      rst.waitForState( initialSyncNode, ReplSetTest.State.STARTUP_2 );
      while( true )
      {
         try
         {
            let failpointObj = configureFailPoint(
               initialSyncNode,
               failpoint
            );
            failpointObj.wait();
         } catch( error )
         {
            if( error.code == 355 )
            {
               jsTestLog( "Waiting failpoint " + failpoint + " interrupted by switching storage engine. Sleep 5 seconds and retry" );
               sleep( 5000 );
               continue;
            }
            else
            {
               jsTestLog( "Occured exception" );
               throw error;
            }
         }
         break;
      }
      rst.stop( initialSyncNode, 9, { skipValidatingExitCode: true, forRestart: true } );
      injectFileMovingFunc( rst.getDbPath( initialSyncNode ) );
      rst.start( initialSyncNode, {
         restart: true,
         startClean: false,
         setParameter: {
            initialSyncMethod: "fileCopyBased",
            "logComponentVerbosity": "{ replication: { initialSync: { verbosity: 5 } } }",
         }
      } );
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
