(function () {
    "use strict";

    load('jstests/libs/fail_point_util.js');

    const testName = "fcbis_change_sync_source";
    const dbName = testName;

    const rst = new ReplSetTest({
        name: testName,
        nodes: [{}, { rsConfig: { priority: 0 } }],
    });
    rst.startSet();
    rst.initiate();

    const primary = rst.getPrimary();
    const primaryDB = primary.getDB(dbName);
    const secondary = rst.getSecondary();
    const collName = "testColl";
    const primaryColl = primaryDB[collName];

    assert.commandWorked(primaryColl.insert({ _id: "a" }, { writeConcern: { w: 2 } }));

    // Add a third node to the replica set, force it to sync from the primary, and have it hang in the
    // middle of initial sync.
    const initialSyncNode = rst.add({
        rsConfig: { priority: 0 },
        setParameter: {
            initialSyncMethod: "fileCopyBased",
            'failpoint.forceSyncSourceCandidate':
                tojson({ mode: { times: 1 }, data: { hostAndPort: primary.name } }),
            'failpoint.fCBISHangAfterFileCloning': tojson({ mode: 'alwaysOn' }),
            "failpoint.fCBISAllowGettingProgressAfterInitialSyncCompletes": tojson({
                mode: "alwaysOn",
            }),
            numInitialSyncAttempts: 2,
            "logComponentVerbosity": "{replication:{initialSync:{verbosity: 5}}}",
        }
    });
    rst.reInitiate();
    rst.waitForState(initialSyncNode, ReplSetTest.State.STARTUP_2);

    try {
        jsTestLog("Setting the initial sync source from secondary to primary.");
        assert.commandWorked(initialSyncNode.adminCommand({ replSetSyncFrom: secondary.name }));
    } catch (error) {
        throw error;
    }
    finally {
        assert.commandWorked(initialSyncNode.adminCommand(
            { configureFailPoint: 'fCBISHangAfterFileCloning', mode: 'off' }));
    }
    rst.awaitReplication();
    rst.awaitSecondaryNodes();
    let res = assert.commandWorked(initialSyncNode.adminCommand({ "replSetGetStatus": 1 }));
    let attempts = res.initialSyncStatus.initialSyncAttempts;
    assert.eq(2, attempts.length, attempts);
    assert.eq(primary.name, attempts[0].syncSource, res);
    assert.eq("OK", attempts[1].status);
    assert.eq(secondary.name, attempts[1].syncSource);
    rst.stopSet();
})();