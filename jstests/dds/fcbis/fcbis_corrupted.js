(function () {
    "use strict";

    const testName = "fcbis_file_corrupted";
    const dbName = testName;

    const rst = new ReplSetTest({
        name: testName,
        nodes: [{}, { rsConfig: { priority: 0 } }, { rsConfig: { priority: 0 } }],
    });
    rst.startSet();
    rst.initiate();

    const primary = rst.getPrimary();
    const primaryDB = primary.getDB(dbName);
    const secondary = rst.getSecondary();
    const collName = "testColl";
    const primaryColl = primaryDB[collName];

    rst.awaitSecondaryNodes();

    assert.commandWorked(
        primaryColl.insert({ _id: "a" }, { writeConcern: { w: 2 } })
    );

    rst.restart(secondary, {
        startClean: true,
        setParameter: {
            initialSyncMethod: "fileCopyBased",
            "logComponentVerbosity": "{replication:{initialSync:{verbosity: 5}}}",
        }
    });
    rst.awaitSecondaryNodes();
    rst.stopSet();
})();