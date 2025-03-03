(function() {
    "use strict";
    load('jstests/dds/vector_index/libs/common.js');

    var coll = assertDropAndRecreateCollection(db, "test_filter_ivf_empty");
    db.runCommand({
        createIndexes:"test_filter_ivf_empty",
        indexes:[{
            key:{a:"vector"},
            name:"a",
            vectorSearchDefinition:{
                numDimensions:NumberInt(5),
                similarity:"cosine",
                type: "IVF",
            }
        }]
    });

    var data=[]
    for(var i=0;i<1000;i++) {
        var vec=[]
        for(var j=0;j<5;j++) {
            vec.push(Math.random())
        }
        data.push({_id:i,a:vec})
    }

    coll.insert(data);

    var expRes = [];

    // $eq
    for (var i = 0; i < 1000; ++i) {
        expRes = [{_id:i}]
        testSearchKnnFilter(
            coll,
            [0.1,0.1,0.1,0.1,0.1],
            "a",
            "a",
            {_id:i},
            expRes
        );
    }

    // $lte
    expRes = [];
    for (var i = 0; i <= 5; ++i) {
        expRes.push({_id:i});
    }
    testSearchKnnFilter(
        coll,
        [0.1,0.1,0.1,0.1,0.1],
        "a",
        "a",
        {_id:{$lte:5}},
        expRes);

    // $gte
    expRes = [];
    for (var i = 995; i < 1000; ++i) {
        expRes.push({_id:i});
    }
    testSearchKnnFilter(
        coll,
        [0.1,0.1,0.1,0.1,0.1],
        "a",
        "a",
        {_id:{$gte:995}},
        expRes);

    // $and
    expRes = [];
    for (var i = 300; i < 310; ++i) {
        expRes.push({_id:i});
    }
    testSearchKnnFilter(
        coll,
        [0.1,0.1,0.1,0.1,0.1],
        "a",
        "a",
        {$and:[{_id:{$gte:300}}, {_id:{$lt:310}}]},
        expRes);
    }());