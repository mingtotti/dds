(function() {
"use strict";
load('jstests/dds/vector_index/libs/common.js');

test_initial_sync(
    "metadata_not_support",
    {
        "enableTestCommands": 1,
        "failpoint.vectorIndexMetadataNotSupport": "{mode:'alwaysOn'}"
    }
)

}());