(function() {
"use strict";
load('jstests/vector_index/libs/common.js');

test_initial_sync(
    "fcbis",
    {
        initialSyncMethod: "fileCopyBased",
    }
)

}());