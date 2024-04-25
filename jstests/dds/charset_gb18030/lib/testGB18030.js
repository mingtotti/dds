/******************************************************************************
 * @Description   : 测试指定gb18030字符集连接数据库，验证字符集，执行插入/查询数据
 * @Author        : wu yan
 * @CreateTime    : Do not edit
 * @LastEditTime  : 2023.12.13
 * @LastEditors   : wu yan
 ******************************************************************************/
var result = db.runCommand( { hello: 1, clientCharset: "gb18030" } );
var resultError = result.ok;
var clientCharset = result.clientCharset;
var resultCharset = result.resultsCharset;
print( "\n---check charset gb18030" )
if( 1 != resultError )
{
   throw "---check charset error! get resultError is " + resultError;
}
if( clientCharset != "GB18030" )
{
   throw "---check charset error! get clientCharset is " + clientCharset;
}
if( resultCharset != "GB18030" )
{

   throw "---check charset error! get resultCharset is " + resultCharset;
}

print( "\n---test insert and query " )
db.createCollection( "test" );
var doc = [{ _id: 1, a: 1, b: "test测试中文字符#￥@%%^" },
{ _id: 2, a: [2, 34.5], b: { a: "姓名", age: 23 } },
{ _id: 3, a: "榄戦瓍榄嶉瓑", b: { a: "姓名", age: 23 } },];
db.test.insert( doc );
var actResult = db.test.find().toArray();
if( JSON.stringify( actResult ) !== JSON.stringify( doc ) )
{
   throw "---check data error. expData is " + JSON.stringify( doc ) + ", actData is " + JSON.stringify( actResult );
}
db.test.drop();
