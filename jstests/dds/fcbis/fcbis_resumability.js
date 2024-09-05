(function () {
    "use strict";

    load("jstests/libs/fail_point_util.js");

    const testName = "fcbis_resumability";
    const dbName = testName;

    function runTest(nodesConfig, newMemberConfig, failpoint, injectFileMovingFunc) {
        const rst = new ReplSetTest({
            name: testName,
            nodes: nodesConfig,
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
        rst.stop(initialSyncNode, 9, { skipValidatingExitCode: true, forRestart: true });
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
        () => { }
    );

    runTest(
        [
            {},
            { rsConfig: { priority: 0 } },
        ],
        {},
        "fCBISHangBeforeMovingTheNewFiles",
        (dbpath) => {
            const marker = cat(dbpath + "/INITIAL_SYNC_MOVING_FILES");
            const files = marker.split('\0');
            let dest;
            const randomIndex = Math.floor(Math.random() * files.length);
            const filepath = files[randomIndex];
            const filename = files[randomIndex].split('/').pop();
            const hasJournal = filepath.includes('journal');
            if (hasJournal) {
                dest = dbpath + "/journal/" + filename;
            } else {
                dest = dbpath + "/" + filename;
            }

            jsTestLog("The syncing node stopped before moving the new files. Manually moving file from " + files[randomIndex] + " to " + dest);
            run("mv", files[randomIndex], dest);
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
})();
