/*
 * @Description   : DDS-771:failpoint.fCBISAllowGettingProgressAfterInitialSyncCompletes阶段异常
 * @Author        : huangxiaoni
 * @CreateTime    : 2024-03-07
 * @LastEditors   : huangxiaoni
 * @LastEditTime  : 2024-03-09
 */

( function()
{
   "use strict";

   load( "jstests/libs/fail_point_util.js" );

   const testName = "fcbis_test_771";
   const dbName = "fcbis_db_771";
   const collName = "fcbis_coll_771";

   const rst = new ReplSetTest( {
      name: testName,
      nodes: [
         {},
         {
            rsConfig: { priority: 0 },
         },
      ],
   } );
   rst.startSet();
   rst.initiate();

   const primary = rst.getPrimary();
   const primaryDB = primary.getDB( dbName );
   const primaryColl = primaryDB[collName];

   assert.commandWorked( primaryColl.insert( { _id: "a" }, { writeConcern: { w: 2 } } ) );

   assert.commandWorked( primary.adminCommand( { aggregate: 1, pipeline: [{ "$backupCursor": {} }], cursor: {} } ) );

   const initialSyncNode = rst.add( {
      rsConfig: { priority: 0 },
      setParameter: {
         initialSyncMethod: "fileCopyBased",
         'failpoint.forceSyncSourceCandidate':
            tojson( { mode: { times: 1 }, data: { hostAndPort: primary.name } } ),
         "failpoint.fCBISAllowGettingProgressAfterInitialSyncCompletes": tojson( {
            mode: "alwaysOn",
         } ),
         numInitialSyncAttempts: 2,
      },
   } );
   rst.reInitiate();
   rst.waitForState( initialSyncNode, ReplSetTest.State.STARTUP_2 );
   rst.awaitReplication();
   rst.awaitSecondaryNodes();

   const secondary = rst.getSecondary();
   const secondaryDB = secondary.getDB( dbName );

   let res = assert.commandWorked(
      initialSyncNode.adminCommand( { replSetGetStatus: 1 } )
   );
   let attempts = res.initialSyncStatus.initialSyncAttempts;
   assert.eq( 2, attempts.length, attempts );
   assert.eq( "InvalidSyncSource: The existing backup cursor must be closed before $backupCursor can succeed.", attempts[0].status );
   assert.eq( primary.name, attempts[0].syncSource );
   assert.eq( "OK", attempts[1].status );
   assert.eq( secondary.name, attempts[1].syncSource );

   // check results
   const primaryHash = primaryDB.runCommand( { dbHash: 1 } );
   const secondaryHash = secondaryDB.runCommand( { dbHash: 1 } );
   assert.eq( primaryHash.md5, secondaryHash.md5, 'primaryHash and secondaryHash do not match' );

   rst.stopSet();
} )();
