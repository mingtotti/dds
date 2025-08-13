(function () {
    "use strict";

    load("jstests/libs/fail_point_util.js");

    const testName = "fcbis_restart";
    const dbName = testName;

    function runTest(nodesConfig, newMemberConfig, failpoint, injectFileMovingFunc, collNum) {
        const rst = new ReplSetTest({
            name: testName,
            nodes: nodesConfig,
        });
        rst.startSet();
        rst.initiate();

        const primary = rst.getPrimary();
        const primaryDB = primary.getDB(dbName);
        for (var i = 0; i < collNum; ++i) {
            const collName = "testColl_" + failpoint + "_" + i;
            const primaryColl = primaryDB[collName];
            assert.commandWorked(
                primaryColl.insert({ _id: "a" }, { writeConcern: { w: 2 } })
            );
        }

        let defaultConfig = {
            rsConfig: { priority: 0 },
            setParameter: {
                initialSyncMethod: "fileCopyBased",
                "logComponentVerbosity": "{replication:{initialSync:{verbosity: 5}}}",
            },
        };
        defaultConfig["setParameter"]["failpoint." + failpoint] = tojson({ mode: "alwaysOn" });

        let config = Object.assign(defaultConfig, newMemberConfig);
        const initialSyncNode = rst.add(config);
        rst.reInitiate();
        rst.waitForState(initialSyncNode, ReplSetTest.State.STARTUP_2);
        while (true) {
            try {
                let failpointObj = configureFailPoint(
                    initialSyncNode,
                    failpoint
                );
                failpointObj.wait();
            } catch (error) {
                if (error.code == 355) {
                    jsTestLog("Waiting failpoint " + failpoint + " interrupted by switching storage engine. Sleep 5 seconds and retry");
                    sleep(5000);
                    continue;
                }
                else {
                    jsTestLog("Occured exception");
                    throw error;
                }
            }
            break;
        }
        rst.stop(initialSyncNode, 2, { forRestart: true });
        injectFileMovingFunc(rst.getDbPath(initialSyncNode));
        rst.start(initialSyncNode, {
            restart: true,
            startClean: false,
            setParameter: {
                initialSyncMethod: "fileCopyBased",
                "logComponentVerbosity": "{replication:{initialSync:{verbosity: 5}}}",
            }
        });
        rst.awaitSecondaryNodes();
        rst.stopSet();
    }

    runTest(
        [
            {},
            { rsConfig: { priority: 0 } },
        ],
        {},
        "fCBISHangAfterBackupCursor",
        () => {},
        10
    );

    runTest(
        [
            {},
            { rsConfig: { priority: 0 } },
        ],
        {},
        "fCBISHangAfterBackupCursorDrains",
        () => {},
        600
    );

    runTest(
        [
            {},
            { rsConfig: { priority: 0 } },
        ],
        {},
        "fCBISHangGetLocalFiles",
        () => {},
        10
    );

})();
