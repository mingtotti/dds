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

#include "mongo/db/pipeline/python_execution.h"

#include <filesystem>
#include <fstream>
#include <regex>

#include "mongo/base/status_with.h"
#include "mongo/util/str.h"

namespace mongo {


void ParseScriptFile::readFile() {
    std::ifstream file(_path, std::ios::binary);
    uassert(312779, str::stream() << "Failed to open file: " << _path, file.is_open());

    file.seekg(0, std::ios::end);
    std::streampos fileSize = file.tellg();
    file.seekg(0, std::ios::beg);
    _scriptContext.assign(fileSize, '\0');
    file.read(&_scriptContext[0], fileSize);
    file.close();
}

std::vector<std::pair<std::string, std::string>> ParseScriptFile::parseArgsPattern() {
    std::smatch match;
    std::regex pattern;
    std::string head;
    std::vector<std::pair<std::string, std::string>> mArgs;
    
    pattern.assign("#\\s*eso_head([\\s\\S]*?)#\\s*eso_head_end");                                                                                                              
    uassert(312781, str::stream() << "The 'eso_head' of script file: " << _path << " is not found",
            std::regex_search(_scriptContext, match, pattern));
    head = match[1];

    pattern.assign("lang\\s*:\\s*(.*+)");                                                                                                              
    uassert(312782, str::stream() << "The 'lang' of script file: " << _path << "is not found",
            std::regex_search(head, match, pattern));
    uassert(312783, "Currently the only supported language specifier is 'py3'", match[1] == kPython3);

    pattern.assign("type\\s*:\\s*(.*+)");                                                                                                              
    uassert(312784, str::stream() << "The 'type' of script file: " << _path << "is not found",
            std::regex_search(head, match, pattern));
    uassert(312785, "Currently the only supported type specifier is 'accumulator' or 'function'",
            match[1] == kOperatorAccumulator || match[1] == _operatorType);

    std::string::const_iterator start = head.begin();
    std::string::const_iterator end = head.end();
    pattern.assign("args\\s*:\\s*-(\\w+)\\s*:\\s*(\\w+)");
    while(std::regex_search(start, end, match, pattern)) {
        mArgs.emplace_back(match[1], match[2]);
        start = match.suffix().first;
        pattern.assign("-(\\w+)\\s*:\\s*(\\w+)");
    }
    return mArgs;
}

std::string ParseScriptFile::parseFunc() {
    std::smatch match;
    std::regex pattern;
    
    pattern.assign("#\\s*eso_body([\\s\\S]*?)#\\s*eso_body_end");
    uassert(312786, str::stream() << "The 'eso_body' of script file: " << _path << "is not found",
            std::regex_search(_scriptContext, match, pattern));
    return match[1];                                                
}
    
ScriptAccumulatorInfo ParseScriptFile::parseAccumulator() {
    ScriptAccumulatorInfo info;
    std::smatch match;
    std::regex pattern;
    
    pattern.assign("#\\s*eso_init([\\s\\S]*?)#\\s*eso_init_end");
    uassert(312787, str::stream() << "The 'eso_init' of script file: " << _path << "is not found",
            std::regex_search(_scriptContext, match, pattern)); 
    info.init = match[1];

    pattern.assign("#\\s*eso_accumulate([\\s\\S]*?)#\\s*eso_accumulate_end");
    uassert(312788, str::stream() << "The 'eso_accumulate' of script file: " << _path << "is not found",
            std::regex_search(_scriptContext, match, pattern));
    info.accumulator = match[1];

    pattern.assign("#\\s*eso_merge([\\s\\S]*?)#\\s*eso_merge_end");
    uassert(312789, str::stream() << "The 'eso_merge' of script file: " << _path << "is not found",
            std::regex_search(_scriptContext, match, pattern));
    info.merge = match[1];

    pattern.assign("#\\s*eso_finalize([\\s\\S]*?)#\\s*eso_finalize_end");
    std::regex_search(_scriptContext, match, pattern);
    info.finalize = match[1];
    return info;
}

PyImplScope::PyImplScope(OperationContext* opCtx) {
    _result = BSONObj();
    _init = false;
    _pid = -1;
    _opCtx = opCtx;
}

void PyImplScope::init() {
    int err = 0;
    _init = true;
    err = pipe(_fdPipe1);
    uassert(312791, "Failed to create a pipe for sending messages", err != -1);
    err = pipe(_fdPipe2);
    uassert(312792, "Failed to create a pipe for recieving messages", err != -1);
    _pid = fork();
    uassert(312793, "Failed to create a child process for python engine", _pid != -1);
    _opCtx->setChildPid(_pid);
    if (_pid == 0) {
        Py_Initialize();
        _mainModule = PyImport_AddModule("__main__");
        close(_fdPipe1[1]);
        close(_fdPipe2[0]);
    } else {
        close(_fdPipe1[0]);
        close(_fdPipe2[1]);
    }
}

PyImplScope::~PyImplScope() {
    close(_fdPipe1[1]);
    close(_fdPipe2[0]);
}

void PyImplScope::addToArray(BSONArrayBuilder &builder, PyObject *res) {
    if (PyLong_Check(res)) {
        long value = PyLong_AsLong(res);
        builder.append(value);
    } else if (PyFloat_Check(res)) {
        double value = PyFloat_AsDouble(res);
        builder.append(value);
    } else if (PyUnicode_Check(res)) {
        const char* value = PyUnicode_AsUTF8(res);
        builder.append(value);
    } else if (PyBytes_Check(res)) {
        const char* value = PyBytes_AsString(res);
        builder.append(value);
    } else if (PyDict_Check(res)) {
        Py_ssize_t pos = 0;
        BSONObjBuilder inner(builder.subobjStart());
        PyObject *pKey = NULL, *pValue = NULL;
        while(PyDict_Next(res, &pos, &pKey, &pValue)){
            extractToBson(inner, pValue, PyUnicode_AsUTF8(pKey));
        }
        inner.done();
    } else if (PyList_Check(res)) {
        BSONArrayBuilder inner(builder.subarrayStart());
        for (Py_ssize_t i = 0; i < PyList_Size(res); ++i) {
            addToArray(inner, PyList_GetItem(res, i));
        }
    } else {
        uassert(312794, "not code", 0);
    }    
}

void PyImplScope::extractToBson(BSONObjBuilder& builder, PyObject *res, const char *key) {
    if (PyLong_Check(res)) {
        long value = PyLong_AsLong(res);
        builder.append(key, value);
    } else if (PyFloat_Check(res)) {
        double value = PyFloat_AsDouble(res);
        builder.append(key, value);
    } else if (PyUnicode_Check(res)) {
        const char* value = PyUnicode_AsUTF8(res);
        builder.append(key, value);
    } else if (PyBytes_Check(res)) {
        const char* value = PyBytes_AsString(res);
        builder.append(key, value);
    } else if (PyDict_Check(res)) {
        Py_ssize_t pos = 0;
        BSONObjBuilder inner(builder.subobjStart(key));
        PyObject *pKey = NULL, *pValue = NULL;
        while(PyDict_Next(res, &pos, &pKey, &pValue)){
            extractToBson(inner, pValue, PyUnicode_AsUTF8(pKey));
        }
        inner.done();
    } else if (PyList_Check(res)) {
        BSONArrayBuilder inner(builder.subarrayStart(key));
        for (Py_ssize_t i = 0; i < PyList_Size(res); ++i) {
            addToArray(inner, PyList_GetItem(res, i));
        }
    } else {
        uassert(312795, "not code", 0);
    }
}

PyObject* PyImplScope::getPyObjFromBSONElement(BSONElement& elem){
    PyObject* arg = NULL;
    switch (elem.type()) {
        case mongo::String:
            arg = PyUnicode_FromString(elem.String().c_str());
            break;
        case mongo::NumberInt:
            arg = PyLong_FromLong(elem.Int());
            break;
        case mongo::NumberLong:
            arg = PyLong_FromLong(elem.numberLong());
            break;
        case mongo::NumberDouble:
            arg = PyFloat_FromDouble(elem.Number());
            break;
        case mongo::Bool:
            arg = PyBool_FromLong(elem.Bool());
            break;
        case mongo::Array:
            {
                std::vector<BSONElement> array = elem.Array();
                int len = array.size();
                arg = PyList_New(0);
                for (int i = 0; i < len; ++i) {
                    PyObject *sub = getPyObjFromBSONElement(array[i]);
                    PyList_Append(arg, sub);
                    Py_XDECREF(sub);
                }
            }
            break;
        case mongo::Object:
            {
                BSONObj obj = elem.Obj().getOwned();
                BSONObjIterator it(obj);
                arg = PyDict_New();
                while(it.more()) {
                    BSONElement e = it.next();
                    PyObject *key = Py_BuildValue("s", e.fieldName());
                    PyObject *sub = getPyObjFromBSONElement(e);
                    PyObject *value = Py_BuildValue("O", sub);
                    PyDict_SetItem(arg, key, value);
                    Py_XDECREF(key);
                    Py_XDECREF(sub);
                    Py_XDECREF(value);      
                }
            }
            break;
        default:
            uassert(312796, str::stream() << "can't handle type: " << elem.type()
                    << " " << elem.toString(), 0);
    }
    return arg;
}

BSONObj PyImplScope::readPipe(int fd, bool &exit) {
    int len = 0, size = 0, left = 0;
    BSONObj obj;
    char *pos = NULL;
    std::unique_ptr<char[]> args;

    size = read(fd, &len, 4);
    left = len;
    args.reset(new char[len + 1]);
    pos = args.get();
    while(true) {
        size = read(fd, pos, std::min(left, 4096));
        if (size == 0) {
            exit = true;
            return BSONObj();
        }
        pos += size;
        left = left - size;
        if (left <= 0) {
            break;
        }
    }
    args[len] = '\0';
    obj = BSONObj(args.get());
    return obj.getOwned();
}

void PyImplScope::writePipe(int fd, const BSONObj &obj) {   
    int len = 0;
    len = obj.objsize();
    write(fd, &len, 4);
    write(fd, obj.objdata(), len);
}

void PyImplScope::childProcess() {
    std::string errMsg;
    while (true) {
        int nargs = 0;
        bool exit = false;
        std::string codeStr;
        BSONObj argsObj;
        BSONObj codeObj;
        BSONObjBuilder returnValue;      
        PyObject* rs = NULL;
        PyObject* pArgs = NULL;
        PyObject* pDict = NULL;
        PyObject* pResult = NULL;
        PyGILState_STATE gState;

        // read python args and code from pipe  
        argsObj = readPipe(_fdPipe1[0], exit);
        if (exit) {
            goto child_exist;
        } 
        nargs = argsObj.nFields();
        if (nargs) {
            BSONObjIterator it(argsObj);
            for (int i = 0; i < nargs; i++) {
                BSONElement next = it.next();   
                pArgs = getPyObjFromBSONElement(next);
                // set arguments to python context
                if(PyModule_AddObject(_mainModule, next.fieldName(), pArgs) < 0) {
                    errMsg = "Failed to add object to module __main__";
                    Py_XDECREF(pArgs);
                    goto error;
                }
            }
        }
        codeObj = readPipe(_fdPipe1[0], exit);
        if (exit) {
            goto child_exist;
        }
        codeStr = codeObj.firstElement().str();

        // run python code
        gState = PyGILState_Ensure();
        pDict = PyModule_GetDict(_mainModule);
        if (!pDict) {
            errMsg = "The dict of module __main__ is empty";
            goto error;
        }
        rs = PyRun_String(codeStr.c_str(), Py_file_input, pDict, NULL);         
        if (!rs) {
            if (PyErr_Occurred()) {
                errMsg = "Failed to execute python code: \"" + codeStr + "\"";
                goto error;
            }
        }
        PyGILState_Release(gState);

        // write the result to pipe
        pResult = PyDict_GetItemString(pDict, "__state__");
        if (!pResult) {
            errMsg = "Can't read __state__ as the result of execution python code: \"" + codeStr + "\"";
        }
        extractToBson(returnValue, pResult, "");
        writePipe(_fdPipe2[1], returnValue.obj());
    }

child_exist:
    // child process exit
    close(_fdPipe1[0]);
    close(_fdPipe2[1]);
    Py_XDECREF(_mainModule);
    Py_Finalize();
    exit(0);
error:
    // write error message to parent process
    BSONObjBuilder errBuilder;
    errBuilder.append("errMsg", errMsg);
    writePipe(_fdPipe2[1], errBuilder.obj());
    goto child_exist;
}

void PyImplScope::parentProcess(ScriptingFunction func, const BSONObj* args) {
    int rc = 0;
    bool exit = false;
    std::string codrStr;
    BSONObj result;
    BSONObjBuilder builder;
    struct timeval timeout;

    // write python args and code to pipe
    writePipe(_fdPipe1[1], *args);
    codrStr = _funcs[func - 1];
    builder.append("code", codrStr);
    writePipe(_fdPipe1[1], builder.obj());

    timeout.tv_sec = 0.5;
    timeout.tv_usec = 0;
    // check db.killOp(opid)
    while(true) {
        fd_set rfds;
        FD_ZERO(&rfds);
        FD_SET(_fdPipe2[0], &rfds);
        rc = select(_fdPipe2[0] + 1, &rfds, NULL, NULL, &timeout);
        uassert(312801, "Error when listenning fd by select", rc != -1);
        if (rc != 0) {
            break;
        }

        // check whether the kill operation exists
        Status status = _opCtx->checkForInterruptNoAssert();
        if (status == ErrorCodes::Interrupted && _pid != -1
            && 0 == kill(_pid, 0)) {
            kill(_pid, SIGKILL);
            uassert(312802, "Python execution interrupted", 0);
            break;
        }
    }
    // read the result from pipe
    _result = readPipe(_fdPipe2[0], exit);
}

void PyImplScope::invoke(ScriptingFunction func, const BSONObj* args) {
    if (!_init) {
        init();
    }
    if (_pid == 0) {
        childProcess();
    } else {
        parentProcess(func, args);
    }
    return;
}

ScriptingFunction PyImplScope::createFunction(const char* code) {
    auto it = _funcCodeToHandleMap.find(StringData(code));
    if (it != _funcCodeToHandleMap.end()) {
        return it->second;
    }
    _funcs.emplace_back(code);
    _funcCodeToHandleMap.emplace(code, _funcs.size());
    return ScriptingFunction(_funcs.size());
}

BSONObj PyImplScope::getResult() {
    return _result;
}

namespace {
const auto getPyExec = OperationContext::declareDecoration<std::unique_ptr<PyExecution>>();
}  // namespace

PyExecution* PyExecution::get(OperationContext* opCtx) {
    auto& exec = getPyExec(opCtx);
    if (!exec) {
        exec = std::make_unique<PyExecution>();
        exec->init(opCtx);
    }
    return exec.get();
}

void PyExecution::init(OperationContext* opCtx) {
    PyImplScope *scope = new PyImplScope(opCtx);
    _scope.reset(scope);
}

Value PyExecution::runString(ScriptingFunction func, const BSONObj& params) {
    _scope->invoke(func, &params);
    BSONObj res = _scope->getResult();
    BSONElement firstElem = res.firstElement();
    uassert(312803, firstElem.String().c_str(), 0 != strcmp(firstElem.fieldName(), "errMsg"));
    return Value(firstElem);
}

}  // namespace mongo
