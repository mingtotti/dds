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

#include "mongo/platform/basic.h"

#include "mongo/bson/bsonobjbuilder.h"
#include "mongo/db/pipeline/accumulator_eso.h"
#include "mongo/db/pipeline/make_py_function.h"
#include "mongo/db/pipeline/map_reduce_options_gen.h"

namespace mongo {

REGISTER_ACCUMULATOR(eso, AccumulatorEso::parse);

AccumulationExpression AccumulatorEso::parse(ExpressionContext* const expCtx,
                                            BSONElement elem,
                                            VariablesParseState vps) {
    uassert(313737,
            str::stream() << kName << " cannot be used inside a validator.",
            !expCtx->isParsingCollectionValidator);
    uassert(313738,
            str::stream() << kName
                          << " requires an object as an argument, found: " << elem.type(),
            elem.type() == BSONType::Object);
    uassert(313739, str::stream() << "The directory of internalQueryEmbeddedScriptFileDirectory is empty",
            !internalQueryEmbeddedScriptFileDirectory.empty());
    
    BSONElement nameField;
    BSONElement argsField;
    ScriptAccumulatorInfo info;
    std::string scriptName, path;
    std::string init, accumulate, merge;
    boost::optional<std::string> finalize;
    std::vector<std::pair<std::string, std::string>> argsPattern;
    
    nameField = elem["name"];
    uassert(313739, "$eso missing required argument 'name'", nameField);
    uassert(313740, str::stream() << "$eso name must be a string; found: "
            << nameField.type(), nameField.type() == BSONType::String);

    scriptName = nameField.str();
    path = internalQueryEmbeddedScriptFileDirectory + "/" + scriptName;
    ParseScriptFile parse(path, ParseScriptFile::kOperatorAccumulator);

    parse.readFile();
    argsPattern = parse.parseArgsPattern();
    info = parse.parseAccumulator();
    init = info.init;
    accumulate = info.accumulator;
    merge = info.merge;
    finalize = info.finalize;

    argsField = elem["args"];
    uassert(313741, "$eso missing required argument 'args'", argsField);
    boost::intrusive_ptr<Expression> argsExpr = Expression::parseOperand(expCtx, argsField, vps);

    auto factory = [expCtx = expCtx,
                    scriptName = std::move(scriptName),
                    init = std::move(init),
                    accumulate = std::move(accumulate),
                    argsPattern = std::move(argsPattern),
                    merge = std::move(merge),
                    finalize = std::move(finalize)]() {
        return new AccumulatorEso(expCtx, scriptName, init, accumulate, std::move(argsPattern), merge, finalize);
    };
    return {
        std::move(ExpressionConstant::create(expCtx, Value(BSONArray()))), std::move(argsExpr),
        std::move(factory), AccumulatorEso::kName };
}

Document AccumulatorEso::serialize(boost::intrusive_ptr<Expression> initializer,
                                   boost::intrusive_ptr<Expression> argument,
                                   bool explain) const {
    MutableDocument args;
    args.addField("name", Value(_scriptName));
    args.addField("args", Value(argument->serialize(explain)));
    return DOC(kName << args.freeze());            
}

Value AccumulatorEso::getValue(bool toBeMerged) {
    // _state is initialized when we encounter the first document in each group. We never create
    // empty groups: even in a {$group: {_id: 1, ...}}, we will return zero groups rather than one
    // empty group.
    invariant(_state);

    // Ensure we've actually called accumulate/merge for every input document.
    reduceMemoryConsumptionIfAble();
    invariant(_pendingCalls.empty());

    // If toBeMerged then we return the current state, to be fed back in to accumulate / merge /
    // finalize later. If not toBeMerged then we return the final value, by calling finalize.
    if (toBeMerged) {
        return *_state;
    }

    // Get the final value given the current accumulator state.

    if (_finalize) {
        auto expCtx = getExpressionContext();
        auto pyExec = expCtx->getPyExecWithScope();
        auto func = makePyFunc(expCtx, *_finalize);

        Value value = pyExec->runString(func, {});
        // clear state
        func = makePyFunc(expCtx, _init);
        // TODO
        pyExec->runString(func, {});
        return value;
    } else {
        return *_state;
    }
}

void AccumulatorEso::buildArgFromInput(BSONObjBuilder &builder, Value const& input) {
    std::vector<Value> arr = input.getArray();
    uassert(313746, str::stream() << "The number of arguments in $eso is different from that in the "
            << "script file " << _scriptName, 
            arr.size() == _argsPattern.size());
    auto it = _argsPattern.begin();

    // TODO: check field type
    for (size_t i = 0; i < arr.size(); ++i) {
        arr[i].addToBsonObj(&builder, it->first);
        ++it;
    }
}

void AccumulatorEso::startNewGroup(Value const& input) {
    // Between groups the _state should be empty: we initialize it to be empty it in the
    // constructor, and we clear it at the end of each group (in .reset()).
    invariant(!_state);

    auto expCtx = getExpressionContext();
    auto pyExec = expCtx->getPyExecWithScope();
    auto func = makePyFunc(expCtx, _init);
    _state = pyExec->runString(func, {});

    // getApproximateSize includes sizeof(Value), but we already counted that in resetMemUsageBytes
    // as part of sizeof(*this).
    incrementMemUsageBytes(_state->getApproximateSize() - sizeof(Value));
}

void AccumulatorEso::reduceMemoryConsumptionIfAble() {
    // _state should be nonempty because we populate it in startNewGroup.
    invariant(_state);

    if (_pendingCalls.empty()) {
        return;
    }

    auto expCtx = getExpressionContext();
    auto pyExec = expCtx->getPyExecWithScope();

    ScriptingFunction func;
    // Expose user functions.
    if (_pendingCallsMerging) {
        func = makePyFunc(expCtx, _merge.c_str());            
    } else {
        func = makePyFunc(expCtx, _accumulate.c_str());
    }

    for (auto it = _pendingCalls.begin(), end = _pendingCalls.end(); it != end; ++it) {
        auto&& input = *it;
        BSONObjBuilder builder;
        if (_pendingCallsMerging) {
            _state->addToBsonObj(&builder, "__state1__");
            input.addToBsonObj(&builder, "__state2__");
        } else {
            _state->addToBsonObj(&builder, "__state__");
            buildArgFromInput(builder, input);
        }
        _state = pyExec->runString(func, builder.obj());
    }

    _pendingCalls.clear();
    resetMemUsageBytes();
    incrementMemUsageBytes(_state->getApproximateSize());
}

}  // namespace mongo
