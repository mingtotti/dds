(function () {
    "use strict";

    load("jstests/libs/fail_point_util.js");

    const keyFile = "jstests/sequoiadb/fcbis/ekf";
    run("chmod", "600", keyFile);

    const testName = "fcbis_sync_source";
    const dbName = testName;

    function runTest(nodesConfig, newMemberConfig, assertFunc) {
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
                "failpoint.fCBISHangAfterFileCloning": tojson({ mode: "alwaysOn" }),
            },
        };

        let config = Object.assign(defaultConfig, newMemberConfig);
        const initialSyncNode = rst.add(config);
        rst.reInitiate();
        rst.waitForState(initialSyncNode, ReplSetTest.State.STARTUP_2);
        let fCBISHangAfterFileCloning = configureFailPoint(
            initialSyncNode,
            "fCBISHangAfterFileCloning"
        );
        fCBISHangAfterFileCloning.wait();
        try {
            assertFunc(rst, initialSyncNode);
        } catch (error) {
            throw error;
        }
        finally {
            fCBISHangAfterFileCloning.off();
        }
        rst.awaitSecondaryNodes();
        rst.stopSet();
    }

    runTest(
        [
            { directoryperdb: "", wiredTigerDirectoryForIndexes: "" },
            { rsConfig: { priority: 0 } },
        ],
        {
            directoryperdb: "",
            wiredTigerDirectoryForIndexes: "",
        },
        (rst, initialSyncNode) => {
            let res = assert.commandWorked(
                initialSyncNode.adminCommand({ replSetGetStatus: 1 })
            );
            assert.eq(rst.getPrimary().name, res.syncSourceHost, res);
        }
    );

    runTest(
        [
            { directoryperdb: "", wiredTigerDirectoryForIndexes: "" },
            { rsConfig: { priority: 0 } },
        ],
        {},
        (rst, initialSyncNode) => {
            let res = assert.commandWorked(
                initialSyncNode.adminCommand({ replSetGetStatus: 1 })
            );
            assert.eq(rst.getSecondary().name, res.syncSourceHost, res);
        }
    );

    runTest(
        [
            {
                enableEncryption: "",
                encryptionCipherMode: "SM4-CBC",
                encryptionKeyFile: keyFile,
            },
            { rsConfig: { priority: 0 } },
        ],
        {
            enableEncryption: "",
            encryptionCipherMode: "SM4-CBC",
            encryptionKeyFile: keyFile,
        },
        (rst, initialSyncNode) => {
            let res = assert.commandWorked(
                initialSyncNode.adminCommand({ replSetGetStatus: 1 })
            );
            assert.eq(rst.getPrimary().name, res.syncSourceHost, res);
        }
    );

    runTest(
        [
            {
                enableEncryption: "",
                encryptionCipherMode: "SM4-CBC",
                encryptionKeyFile: keyFile,
            },
            { rsConfig: { priority: 0 } },
        ],
        {},
        (rst, initialSyncNode) => {
            let res = assert.commandWorked(
                initialSyncNode.adminCommand({ replSetGetStatus: 1 })
            );
            assert.eq(rst.getSecondary().name, res.syncSourceHost, res);
        }
    );
})();
