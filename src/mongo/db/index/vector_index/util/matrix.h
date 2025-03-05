/**
 *    Copyright (C) 2023-present SequoaDB, Inc.
 *
 *    This program is free software: you can redistribute it and/or modify
 *    it under the terms of the Server Side Public License, version 1,
 *    as published by SequoaDB, Inc.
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

#include "mongo/db/index/vector_index/util/vector.h"
#include <memory>

namespace mongo {
namespace vector_index {

class Matrix {
public:
    Matrix(ScalarType type, size_t rows, size_t cols)
    : _type(type),
      _rows(rows),
      _cols(cols),
      _rowSize(cols * getScalarSize(type)),
      _dataSize(rows * _rowSize) {
        _ownedData = std::make_unique<char[]>(_dataSize);
        uassert(ErrorCodes::InternalError, "Failed to allocate matrix", _ownedData);
    }

    Matrix(Matrix&& other)
    : _type(other._type),
      _rows(other._rows),
      _cols(other._cols),
      _rowSize(other._rowSize),
      _dataSize(other._dataSize) {
        _ownedData = std::move(other._ownedData);
        other._rows = 0;
        other._cols = 0;
        other._rowSize = 0;
        other._dataSize = 0;
    }

    Matrix(ScalarType type)
    : _type(type),
      _rows(0),
      _cols(0),
      _rowSize(0),
      _dataSize(0) {
    }

    ~Matrix() = default;

    ScalarType getType() const {
        return _type;
    }

    size_t getRows() const {
        return _rows;
    }

    size_t getCols() const {
        return _cols;
    }

    size_t getRowSize() const {
        return _rowSize;
    }

    size_t getDataSize() const {
        return _dataSize;
    }

    void* getRawRow(size_t index) {
        dassert(index < _rows);
        return _ownedData.get() + index * _rowSize;
    }

    const void* getRawRow(size_t index) const {
        dassert(index < _rows);
        return _ownedData.get() + index * _rowSize;
    }

    void setRawRow(size_t index, const void* row) {
        dassert(index < _rows);
        memcpy(_ownedData.get() + index * _rowSize, row, _rowSize);
    }

    template<typename T>
    const T* getRowAs(size_t index) const {
        return (T*)(getRawRow(index));
    }

    template<typename T>
    T* getRowAs(size_t index) {
        return (T*)(getRawRow(index));
    }

    DenseVectorView getRowAsVector(size_t index) {
        return DenseVectorView(_type, _cols, getRawRow(index));
    }

    DenseVectorView getRowAsVector(size_t index) const {
        return DenseVectorView(_type, _cols, getRawRow(index));
    }

    void setRowAsVector(size_t index, const DenseVectorView& vector) {
        setRawRow(index, vector.getRawData());
    }

    template<typename T>
    T getScalarAs(size_t row, size_t col) const {
        dassert(row < _rows && col < _cols);
        return getRowAs<T>(row)[col];
    }

    template<typename T>
    void setScalarAs(size_t row, size_t col, T value) {
        dassert(row < _rows && col < _cols);
        getRowAs<T>(row)[col] = value;
    }

    void resetZero() {
        memset(_ownedData.get(), 0, _dataSize);
    }

    void reset(size_t rows, size_t cols) {
        if ((_rows == rows && _cols == cols)) {
            resetZero();
            return;
        } else if (rows * cols == _rows * _cols) {
            _rows = rows;
            _cols = cols;
            _rowSize = cols * getScalarSize(_type);
            resetZero();
            return;
        }
        _rows = rows;
        _cols = cols;
        _rowSize = cols * getScalarSize(_type);
        _dataSize = rows * _rowSize;
        _ownedData = std::make_unique<char[]>(_dataSize);
        uassert(ErrorCodes::InternalError, "Failed to allocate matrix", _ownedData);
        resetZero();
    }

    void release() {
        _ownedData.reset();
        _rows = 0;
        _cols = 0;
        _rowSize = 0;
        _dataSize = 0;
    }

    void copy(const Matrix& other) {
        dassert(_type == other._type);
        dassert(_rows == other._rows && _cols == other._cols);
        memcpy(_ownedData.get(), other._ownedData.get(), _dataSize);
    }

    void resize(size_t rows, size_t cols) {
        if (cols == _cols && rows == _rows) {
            return;
        } else {
            size_t newRowSize = cols * getScalarSize(_type);
            size_t copyRows = std::min(rows, _rows);
            size_t copyRowSize = std::min(cols, _cols) * getScalarSize(_type);
            size_t zeroColSize = cols > _cols ? (cols - _cols) * getScalarSize(_type) : 0;
            std::unique_ptr<char[]> newData(new char[rows * cols * getScalarSize(_type)]);
            uassert(ErrorCodes::InternalError, "Failed to allocate matrix", newData);
            char* srcPtr = _ownedData.get();
            char* dstPtr = newData.get();
            for (size_t i = 0; i < copyRows; ++i, srcPtr += _rowSize, dstPtr += newRowSize) {
                memcpy(dstPtr, srcPtr, copyRowSize);
                if (zeroColSize > 0) {
                    memset(dstPtr + copyRowSize, 0, zeroColSize);
                }
            }
            if (rows > _rows) {
                memset(dstPtr, 0, (rows - _rows) * newRowSize);
            }
            _ownedData.swap(newData);
            _rows = rows;
            _cols = cols;
            _rowSize = newRowSize;
            _dataSize = rows * newRowSize;
        }
    }

    bool isValid() const {
        return _ownedData.get() != nullptr;
    }

protected:
    ScalarType _type;
    size_t _rows;
    size_t _cols;
    size_t _rowSize;
    size_t _dataSize;
    std::unique_ptr<char[]> _ownedData;
};

} // namespace vector_index
} // namespace mongo