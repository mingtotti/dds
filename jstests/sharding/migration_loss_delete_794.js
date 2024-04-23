/******************************************************************************
 * @Description   : DDS-794:在迁移过程，迁移源delete操作可能会丢失
 * @Author        : huangyouquan
 * @CreateTime    : 2024.01.26
 * @LastEditTime  : 2024.01.26
 * @LastEditors   : huangyouquan
 ******************************************************************************/

load("jstests/libs/chunk_manipulation_util.js");

let staticMongod = MongoRunner.runMongod({});

const st = new ShardingTest({shards: 2, rs: {nodes: 1}});

let testDB = st.s.getDB('test');
assert.commandWorked(st.s.adminCommand({enableSharding: 'test'}));
st.ensurePrimaryShard('test', st.shard0.shardName);
assert.commandWorked(st.s.adminCommand({shardCollection: 'test.dummy', key: {x: 1}}));

assert.commandWorked(testDB.dummy.insert({x: 1234}));

let res = testDB.dummy.findOne({x: 1234});
assert.neq(res, null);

// Pause a migration before the moveChunk command is sent to the destination shard.
pauseMoveChunkAtStep(st.shard0, moveChunkStepNames.parsedOptions);

let joinMoveChunk =
    moveChunkParallel(staticMongod, st.s0.host, {x: 0}, null, 'test.dummy', st.shard1.shardName);

waitForMoveChunkStep(st.shard0, moveChunkStepNames.parsedOptions);

const awaitShell = startParallelShell("db.getSiblingDB('test').dummy.remove({x: 1234});", st.s.port);

unpauseMoveChunkAtStep(st.shard0, moveChunkStepNames.parsedOptions);
awaitShell();

joinMoveChunk();

res = testDB.dummy.findOne({x: 1234});
assert.eq(res, null);

st.stop();
MongoRunner.stopMongod(staticMongod);