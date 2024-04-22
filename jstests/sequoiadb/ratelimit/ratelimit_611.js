/***************************************** 
@description : DDS-611:启动实例指定--rateLimit参数，同时指定启动参数冲突
@author      : chenzejia
@create_time : 2023/11/30
@lastModify_time : 
******************************************/
(function () {
    'use strict';

    // ensure that mongod does not accept non-default values for both --rateLimit and --slowOpSampleRate
    clearRawMongoProgramOutput();
    assert.throws(() => MongoRunner.runMongod({ rateLimit: 100, slowOpSampleRate: 0.7 }));
    assert(rawMongoProgramOutput().includes(
        "Can't specify non-default values for both --rateLimit and --slowOpSampleRate options."));

    // SDBDDS-117 Native bug, not handling
    // ensure that mongod does not accept non-default values for both --rateLimit and --profileFilter
    // clearRawMongoProgramOutput();
    // assert.throws(() => MongoRunner.runMongod({ rateLimit: 100, profileFilter: "{op:'test'}" }));
    // assert(rawMongoProgramOutput().includes(
    //     "Can't specify non-default values for both --rateLimit and --profileFilter options."));
})();