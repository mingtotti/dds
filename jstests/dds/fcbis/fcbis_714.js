/*
 * @Description   : DDS-722 : failpoint.fCBISHangBeforeDeletingOldStorageFiles阶段异常
 * @Author        : huangxiaoni
 * @CreateTime    : 2023-12-05
 * @LastEditors   : huangxiaoni
 * @LastEditTime  : 2024-01-18
 */

( function()
{
   "use strict";

   load( "jstests/replsets/rslib.js" );

   const testName = "fcbis_test_714";
   const dbName = testName;
   const collName = "fcbis_db_714";

   const rst = new ReplSetTest( {
      name: testName,
      nodes: [
         {},
         { rsConfig: { priority: 0 } },
         { rsConfig: { priority: 0 } }
      ],
      nodeOptions: {
         oplogSize: 1,
         setParameter: {
            initialSyncMethod: "fileCopyBased",
         }
      }
   } );
   rst.startSet();
   rst.initiate();

   const primary = rst.getPrimary();
   const primaryDB = primary.getDB( dbName );
   const primaryColl = primaryDB[collName];
   const secondary = rst.getSecondary();
   const secondaryDB = secondary.getDB( dbName );

   rst.awaitSecondaryNodes();

   assert.commandWorked( primaryColl.insert( { _id: "a" } ) );

   rst.stop( secondary, 2, { forRestart: true } );

   for( let i = 0; i < 1000; i++ )
   {
      assert.commandWorked( primaryColl.insertMany( [
         { 'item': 'abc', 'price': 10, 'quantity': 2, 'date': new Date( '2014-03-01T08:00:00Z' ) },
         { 'item': 'jkl', 'price': 20, 'quantity': 1, 'date': new Date( '2014-03-01T09:00:00Z' ) },
         { 'item': 'xyz', 'price': 5, 'quantity': 10, 'date': new Date( '2014-03-15T09:00:00Z' ) },
         { 'item': 'xyz', 'price': 5, 'quantity': 20, 'date': new Date( '2014-04-04T11:21:39.736Z' ) },
         { 'item': 'abc', 'price': 10, 'quantity': 10, 'date': new Date( '2014-04-04T21:23:13.331Z' ) },
         { 'item': 'def', 'price': 7.5, 'quantity': 5, 'date': new Date( '2015-06-04T05:08:13Z' ) },
         { 'item': 'def', 'price': 7.5, 'quantity': 10, 'date': new Date( '2015-09-10T08:43:00Z' ) },
         { 'item': 'abc', 'price': 10, 'quantity': 5, 'date': new Date( '2016-02-06T20:20:13Z' ) },
      ], { writeConcern: { w: 2 } } ) );
   }

   rst.start( secondary, {
      restart: true,
      startClean: false,
      setParameter: {
         initialSyncMethod: "fileCopyBased",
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
