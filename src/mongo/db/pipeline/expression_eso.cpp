/**
 *    Copyright (C) xxx-present MongoDB, Inc.
 *
 *    This program is free software: you can redistribute it and/or modify
 *    it under the terms of the Server Side Public License, version 1,
 *    as published by MongoDB, Inc.
 *
 *    This program is distributed in the hope that it will be useful,
 *    but WITHOUT ANY WARRANTY; without even the implied warranty of
 *    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *    Server Side Public License for more details.
 *
 *    You should have received a copy of the Server Side Public License
 *    along with this program. If not, see
 *    <http://www.mongodb.com/licensing/server-side-public-license>.
 *
 *    As a special exception, the copyright holders give permission to link the
 *    code of portions of this program with the OpenSSL library under certain
 *    conditions as described in each individual source file and distribute
 *    linked combinations including the program with the OpenSSL library. You
 *    must comply with the Server Side Public License in all respects for
 *    all of the code used other than as permitted herein. If you modify file(s)
 *    with this exception, you may extend this exception to your version of the
 *    file(s), but you are not obligated to do so. If you do not wish to do so,
 *    delete this exception statement from your version. If you delete this
 *    exception statement from all source files in the program, then also delete
 *    it in the license file.
 */

#include "mongo/db/pipeline/expression_eso.h"

namespace mongo {

REGISTER_STABLE_EXPRESSION(eso, ExpressionEso::parse);

ExpressionEso::ExpressionEso(ExpressionContext* const expCtx,
                             std::string scriptName,
                             boost::intrusive_ptr<Expression> passedArgs,
                             std::vector<std::pair<std::string, std::string>> argsPattern,
                             std::string funcSource,
                             std::string lang) 
    : ExpressionFunction(expCtx, std::move(passedArgs), false, std::move(funcSource),
                         std::move(lang)) {
    _scriptName = std::move(scriptName);
    _argsPattern = std::move(argsPattern);
}

boost::intrusive_ptr<Expression> ExpressionEso::parse(ExpressionContext* const expCtx,
                                                           BSONElement expr,
                                                           const VariablesParseState& vps) {
    uassert(4660802,
            str::stream() << kExpressionName << " cannot be used inside a validator.",
            !expCtx->isParsingCollectionValidator);
    uassert(312731,
            str::stream() << kExpressionName
                          << " requires an object as an argument, found: " << expr.type(),
            expr.type() == BSONType::Object);
    uassert(313739, str::stream() << "The directory of internalQueryEmbeddedScriptFileDirectory is empty",
            !internalQueryEmbeddedScriptFileDirectory.empty());
    
    BSONElement nameField;
    BSONElement argsField;
    std::string scriptName, path;
    std::string bodyValue;
    std::vector<std::pair<std::string, std::string>> argsPattern;
    
    nameField = expr["name"];
    uassert(312732, "$eso missing required argument 'name'", nameField);
    uassert(312733, str::stream() << "$eso name must be a string; found: "
            << nameField.type(), nameField.type() == BSONType::String);

    scriptName = nameField.str();
    path = internalQueryEmbeddedScriptFileDirectory + "/" + scriptName;
    ParseScriptFile parse(path, ParseScriptFile::kOperatorFunction);

    parse.readFile();
    argsPattern = parse.parseArgsPattern();
    bodyValue = parse.parseFunc();

    argsField = expr["args"];
    uassert(312734, "$eso missing required argument 'args'", argsField);
    boost::intrusive_ptr<Expression> argsExpr = parseOperand(expCtx, argsField, vps);

    return new ExpressionEso(expCtx,
                             std::move(scriptName),
                             std::move(argsExpr),
                             std::move(argsPattern),
                             std::move(bodyValue),
                             ParseScriptFile::kPython3);
}

Value ExpressionEso::serialize(bool explain) const {
    MutableDocument d;
    d["name"] = Value(_scriptName);
    d["args"] = Value(_passedArgs->serialize(explain));
    return Value(Document{{kExpressionName, d.freezeToValue()}});
}

void ExpressionEso::buildArgument(BSONObjBuilder &builder, Value const& input)  const {
    std::vector<Value> arr = input.getArray();
    uassert(312735, str::stream() << "The number of arguments in $eso is different from that in the "
            << "script file " << _scriptName,  arr.size() == _argsPattern.size());
    auto it = _argsPattern.begin();

    // TODO: check field type
    for (size_t i = 0; i < arr.size(); ++i) {
        arr[i].addToBsonObj(&builder, it->first);
        ++it;
    }
}

Value ExpressionEso::evaluate(const Document& root, Variables* variables) const {
    auto pyExec = getExpressionContext()->getPyExecWithScope();
    auto scope = pyExec->getScope();

    // createFunction is memoized in PyImplScope, so it's ok to call this for each
    // eval call.
    ScriptingFunction func = scope->createFunction(_funcSource.c_str());
    uassert(312736, "The body function did not evaluate", func);

    auto argValue = _passedArgs->evaluate(root, variables);
    uassert(312737, "The args field must be of type array", argValue.getType() == BSONType::Array);

    BSONObjBuilder builder;
    buildArgument(builder, argValue);
    return pyExec->runString(func, builder.obj());
}
}  // namespace mongo
