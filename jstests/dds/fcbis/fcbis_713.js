/*
 * @Description   : DDS-713:用户$_backupFile接口
 * @Author        : huangxiaoni
 * @CreateTime    : 2024-03-05
 * @LastEditors   : huangxiaoni
 * @LastEditTime  : 2024-03-05
 */

( function()
{
   "use strict";

   load( "jstests/replsets/rslib.js" );

   const testName = "fcbis_test_713";
   const dbName = "fcbis_db_713";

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
   try
   {
      primaryDB.getSiblingDB( 'admin' ).aggregate( [{ $_backupFile: {} }] );
      assert.eq( "expect fail", "actual success" );
   }
   catch( e )
   {
      // "errmsg" : "$_backupFile' is not allowed in user requests", "code" : 5491300
      assert.eq( 5491300, e.code );
   }

   try
   {
      primaryDB.aggregate( [{ $_backupFile: {} }] );
      assert.eq( "expect fail", "actual success" );
   }
   catch( e )
   {
      // "errmsg" : "$_backupFile' is not allowed in user requests", "code" : 5491300
      assert.eq( 5491300, e.code );
   }

   rst.stopSet();
} )();