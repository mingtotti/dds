(function () {
    "use strict";

    load("jstests/libs/fail_point_util.js");

    const testName = "fcbis_existing_backup_cursor";
    const dbName = testName;

    const rst = new ReplSetTest({
        name: testName,
        nodes: [
            {},
            {
                rsConfig: { priority: 0 },
            },
        ],
    });
    rst.startSet();
    rst.initiate();

    const primary = rst.getPrimary();
    const primaryDB = primary.getDB(dbName);
    const secondary = rst.getSecondary();
    const collName = "testColl";
    const primaryColl = primaryDB[collName];

    assert.commandWorked(
        primaryColl.insert({ _id: "a" }, { writeConcern: { w: 2 } })
    );

    assert.commandWorked(primary.adminCommand({ aggregate: 1, pipeline: [{ "$backupCursor": {} }], cursor: {} }));

    const initialSyncNode = rst.add({
        rsConfig: { priority: 0 },
        setParameter: {
            initialSyncMethod: "fileCopyBased",
            'failpoint.forceSyncSourceCandidate':
                tojson({ mode: { times: 1 }, data: { hostAndPort: primary.name } }),
            "failpoint.fCBISAllowGettingProgressAfterInitialSyncCompletes": tojson({
                mode: "alwaysOn",
            }),
            numInitialSyncAttempts: 2,
        },
    });
    rst.reInitiate();
    rst.waitForState(initialSyncNode, ReplSetTest.State.STARTUP_2);
    rst.awaitReplication();
    rst.awaitSecondaryNodes();
    let res = assert.commandWorked(
        initialSyncNode.adminCommand({ replSetGetStatus: 1 })
    );
    let attempts = res.initialSyncStatus.initialSyncAttempts;
    assert.eq(2, attempts.length, attempts);
    assert.eq("InvalidSyncSource: The existing backup cursor must be closed before $backupCursor can succeed.", attempts[0].status);
    assert.eq(primary.name, attempts[0].syncSource);
    assert.eq("OK", attempts[1].status);
    assert.eq(secondary.name, attempts[1].syncSource);
    rst.stopSet();
})();
