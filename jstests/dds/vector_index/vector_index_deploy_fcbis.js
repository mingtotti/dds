(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

test_initial_sync(
    "fcbis",
    {
        initialSyncMethod: "fileCopyBased",
    }
)

}());