/***************************************** 
@description : DDS-398:hello√¸¡Ó≤‚ ‘
@author      : chenzejia
@create_time : 2023/11/15
@lastModify_time : 
******************************************/

(function () {
    "use strict";

    function assertRunHello(db, charset) {
        result = db.runCommand({ hello: 1, clientCharset: charset })
        assert.eq(result.ok, 1, "command should succeed")
        assert.eq(result.clientCharset, charset.toUpperCase(), "clientCharset should be " + charset)
        result = db.runCommand({ hello: 1, resultsCharset: charset })
        assert.eq(result.ok, 1, "command should succeed")
        assert.eq(result.resultsCharset, charset.toUpperCase(), "resultsCharset should be " + charset)
    }
    assertRunHello(db, "utf8")
    assertRunHello(db, "UTF8")
    assertRunHello(db, "gb18030")
    assertRunHello(db, "GB18030")

    var result = db.runCommand({ hello: 1, clientCharset: "gb18040" })
    assert.eq(result.ok, 0, "command should fail")
    assert.eq(result.errmsg, "Enumeration value 'GB18040' for field 'clientCharset' is not a valid value.")
    result = db.runCommand({ hello: 1, resultsCharset: "gb18040" })
    assert.eq(result.ok, 0, "command should fail")
    assert.eq(result.errmsg, "Enumeration value 'GB18040' for field 'resultsCharset' is not a valid value.")

    print("done with gb18030_398.js")
}())