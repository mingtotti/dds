/******************************************************************************
 * @Description   : DDS-789:currentOp支持展示fsyncLock
 * @Author        : liuli
 * @CreateTime    : 2024.01.25
 * @LastEditTime  : 2024.01.25
 * @LastEditors   : liuli
 ******************************************************************************/
(function() {
"use strict";
const st = new ShardingTest({shards: 2, mongos: 1, config: 1});

const adminDB = st.s.getDB('admin');
assert.eq(adminDB.currentOp({fsyncLock: true}).inprog.length, 0);

assert.commandWorked(st.s.adminCommand({fsync: 1, lock: true}));
assert.neq(adminDB.currentOp({fsyncLock: true}).inprog.length, 0);

assert.commandWorked(st.s.adminCommand({fsyncUnlock: 1}));
assert.eq(adminDB.currentOp({fsyncLock: true}).inprog.length, 0);

st.stop();
}());
