(function () {
    "use strict";

    load("jstests/libs/fail_point_util.js");

    const keyFile = "jstests/dds/fcbis/ekf";
    run("chmod", "600", keyFile);

    const testName = "fcbis_fallback_logical";
    const dbName = testName;

    const rst = new ReplSetTest({
        name: testName,
        nodes: [
            {
                enableEncryption: "",
                encryptionCipherMode: "SM4-CBC",
                encryptionKeyFile: keyFile,
            },
            {
                rsConfig: { priority: 0 },
                directoryperdb: "",
                wiredTigerDirectoryForIndexes: "",
            },
        ],
    });
    rst.startSet();
    rst.initiate();

    const primary = rst.getPrimary();
    const primaryDB = primary.getDB(dbName);
    const collName = "testColl";
    const primaryColl = primaryDB[collName];

    assert.commandWorked(
        primaryColl.insert({ _id: "a" }, { writeConcern: { w: 2 } })
    );

    const initialSyncNode = rst.add({
        rsConfig: { priority: 0 },
        setParameter: {
            initialSyncMethod: "fileCopyBased",
            "failpoint.initialSyncHangBeforeFinish": tojson({ mode: "alwaysOn" }),
            numInitialSyncAttempts: 2,
        },
    });
    rst.reInitiate();
    rst.waitForState(initialSyncNode, ReplSetTest.State.STARTUP_2);
    let initialSyncHangBeforeFinish = configureFailPoint(
        initialSyncNode,
        "initialSyncHangBeforeFinish"
    );
    initialSyncHangBeforeFinish.wait();
    try {
        let res = assert.commandWorked(
            initialSyncNode.adminCommand({ replSetGetStatus: 1 })
        );
        assert.eq("logical", res.initialSyncStatus.method, res);
    } catch (error) {
        throw error;
    }
    finally {
        initialSyncHangBeforeFinish.off();
    }
    rst.awaitReplication();
    rst.awaitSecondaryNodes();
    rst.stopSet();
})();
