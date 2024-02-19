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

#pragma once

#include "mongo/db/pipeline/python_execution.h"
#include "mongo/db/pipeline/accumulator_js_reduce.h"

namespace mongo {
/**
 * This expression takes a embedded script operator, an array of arguments to pass to it, and the
 * language specifier (currently limited to python3). It returns the return value of the eso with
 * the given arguments.
 */
class AccumulatorEso final : public AccumulatorJs {
public:
    static constexpr auto kName = "$eso"_sd;

    static AccumulationExpression parse(ExpressionContext* expCtx,
                                        BSONElement elem,
                                        VariablesParseState vps);
    Document serialize(boost::intrusive_ptr<Expression> initializer,
                       boost::intrusive_ptr<Expression> argument,
                       bool explain) const final;

    Value getValue(bool toBeMerged) final;
    void reduceMemoryConsumptionIfAble() final;
    void startNewGroup(Value const& input) final;

private:
    AccumulatorEso(ExpressionContext* const expCtx,
                   std::string scriptName,
                   std::string init,
                   std::string accumulate,
                   std::vector<std::pair<std::string, std::string>> argsPattern,
                   std::string merge,
                   boost::optional<std::string> finalize)
        : AccumulatorJs(expCtx, std::move(init), std::move(accumulate),
                        std::move(merge), std::move(finalize)) {
        _scriptName = scriptName;
        _argsPattern = std::move(argsPattern);
    }
    void buildArgFromInput(BSONObjBuilder &builder, Value const& input);

    std::string _scriptName;
    std::vector<std::pair<std::string, std::string>> _argsPattern;
};
}  // namespace mongo
