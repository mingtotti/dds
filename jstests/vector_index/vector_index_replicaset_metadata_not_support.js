(function() {
"use strict";
load('jstests/vector_index/libs/common.js');

test_initial_sync(
    "metadata_not_support",
    {
        "enableTestCommands": 1,
        "failpoint.vectorIndexMetadataNotSupport": "{mode:'alwaysOn'}"
    }
)

}());