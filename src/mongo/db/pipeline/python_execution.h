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

#include <Python.h>
#include <filesystem>
#include "mongo/base/string_data.h"
#include "mongo/db/client.h"
#include "mongo/db/exec/document_value/value.h"
#include "mongo/db/operation_context.h"
#include "mongo/db/query/query_knobs_gen.h"


namespace mongo {

class OperationContext;
typedef unsigned long long ScriptingFunction;
namespace fs = std::filesystem;

struct ScriptAccumulatorInfo {
    std::string init;
    std::string accumulator;
    std::string merge;
    std::string finalize;
};

class ParseScriptFile {
public:
    ParseScriptFile(const std::string path, const std::string type)
           : _path(std::move(path)), _operatorType(std::move(type)) { }

    void readFile();

    std::vector<std::pair<std::string, std::string>> parseArgsPattern();

    std::string parseFunc();
    ScriptAccumulatorInfo parseAccumulator();

    static constexpr auto kPython3 = "py3";
    static constexpr auto kOperatorFunction = "function";
    static constexpr auto kOperatorAccumulator = "accumulator";
    
private:
    const std::string _path;
    const std::string _operatorType;
    std::string _scriptContext;
};

/**
 * Implementation Scope for Python
 */
class PyImplScope {
    PyImplScope(const PyImplScope&) = delete;
    PyImplScope& operator=(const PyImplScope&) = delete;

public:
    explicit PyImplScope(OperationContext* opCtx);

    ~PyImplScope();

    void invoke(ScriptingFunction func, const BSONObj* args);

    ScriptingFunction createFunction(const char* code);

    BSONObj getResult();

private:
    void init();

    BSONObj readPipe(int fd, bool &exit);

    void writePipe(int fd, const BSONObj &obj);

    void addToArray(BSONArrayBuilder &builder, PyObject *res);

    void extractToBson(BSONObjBuilder& builder, PyObject *res, const char *key) ;

    PyObject* getPyObjFromBSONElement(BSONElement& elem);

    void childProcess();

    void parentProcess(ScriptingFunction func, const BSONObj* args);

private:
    int _fdPipe1[2];
    int _fdPipe2[2];
    bool _init;
    pid_t _pid;
    BSONObj _result;
    PyObject* _mainModule;
    OperationContext* _opCtx;
    std::vector<std::string> _funcs;
    StringMap<ScriptingFunction> _funcCodeToHandleMap;
};

class PyExecution {
public:
    static PyExecution* get(OperationContext* opCtx);

    void init(OperationContext* opCtx);

    PyExecution() { }

    ~PyExecution() { }

    /**
     * Invokes the python function given by 'func' with the arguments 'params' and input object
     * 'thisObj'.
     *
     * Returns the value returned by the function.
     */
    Value runString(ScriptingFunction func, const BSONObj& params);

    /**
     * Creates a function in the owned Scope* if it hasn't been created yet.
     */
    ScriptingFunction createFunction(std::string funcCode) {
        return _scope->createFunction(funcCode.c_str());
    };

    PyImplScope* getScope() {
        return _scope.get();
    }

private:
    std::unique_ptr<PyImplScope> _scope;
};

}  // namespace mongo