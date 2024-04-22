/***************************************** 
@description : DDS-399:db∑Ω∑®≤‚ ‘
@author      : chenzejia
@create_time : 2023/11/15
@lastModify_time : 
******************************************/

(function () {
    "use strict";

    function assertSetCharset(db, charset) {
        var result = db.setCharsets(charset)
        assert.eq(result.ok, 1, "command should succeed")
        assert.eq(result.clientCharset, charset.toUpperCase(), "clientCharset should be " + charset)
        assert.eq(result.resultsCharset, charset.toUpperCase(), "resultsCharset should be " + charset)
        result = db.setClientCharset(charset)
        assert.eq(result.ok, 1, "command should succeed")
        assert.eq(result.clientCharset, charset.toUpperCase(), "clientCharset should be " + charset)
        result = db.setResultsCharset(charset)
        assert.eq(result.ok, 1, "command should succeed")
        assert.eq(result.resultsCharset, charset.toUpperCase(), "resultsCharset should be " + charset)
    }
    assertSetCharset(db, "utf8")
    assertSetCharset(db, "UTF8")
    assertSetCharset(db, "gb18030")
    assertSetCharset(db, "GB18030")

    var result = db.setCharsets("gb18040")
    assert.eq(result.ok, 0, "command should fail")
    assert.eq(result.errmsg, "Enumeration value 'GB18040' for field 'clientCharset' is not a valid value.")
    result = db.setClientCharset("gb18040")
    assert.eq(result.ok, 0, "command should fail")
    assert.eq(result.errmsg, "Enumeration value 'GB18040' for field 'clientCharset' is not a valid value.")
    result = db.setResultsCharset("gb18040")
    assert.eq(result.ok, 0, "command should fail")
    assert.eq(result.errmsg, "Enumeration value 'GB18040' for field 'resultsCharset' is not a valid value.")

    print("done with gb18030_399.js")
}());