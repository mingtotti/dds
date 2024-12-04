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

#include "mongo/base/error_codes.h"
#include "mongo/bson/util/builder.h"
#include "mongo/util/assert_util.h"
#include "mongo/db/index/vector_index/util/scalar.h"
#include "mongo/util/bufreader.h"
#include <memory>

namespace mongo {
namespace vector_index {

class VectorView {
public:
    VectorView()
    : _type(ScalarType::kFloat),
      _dim(0),
      _dataSize(0),
      _data(nullptr) {
    }

    VectorView(ScalarType type, size_t dim, void* data)
    : _type(type),
      _dim(dim),
      _dataSize(dim * getScalarSize(type)),
      _data(data) {
    }

    VectorView(ScalarType type, size_t dim, const void* data)
    : _type(type),
      _dim(dim),
      _dataSize(dim * getScalarSize(type)),
      _data(const_cast<void*>(data)) {
    }

    VectorView(const VectorView& other)
    : _type(other._type),
      _dim(other._dim),
      _dataSize(other._dataSize),
      _data(other._data) {
    }

    VectorView& operator=(const VectorView& other) {
        _type = other._type;
        _dim = other._dim;
        _dataSize = other._dataSize;
        _data = other._data;
        return *this;
    }

    inline ScalarType getType() const {
        return _type;
    }

    inline size_t getDim() const {
        return _dim;
    }

    inline size_t getDataSize() const {
        return _dataSize;
    }

    inline const void* getRawData() const {
        return _data;
    }

    inline void* getRawData() {
        return _data;
    }

    template<typename T>
    const T* getDataAs() const {
        return (T*)(_data);
    }

    template<typename T>
    T* getDataAs() {
        return (T*)(_data);
    }

    template<typename T>
    T getScalarAs(size_t index) const {
        dassert(index < _dim);
        return ((T*)(_data))[index];
    }

    template<typename T>
    T& getScalarAsRef(size_t index) {
        dassert(index < _dim);
        return ((T*)(_data))[index];
    }

    template<typename T>
    void setScalarAs(size_t index, T value) {
        dassert(index < _dim);
        ((T*)(_data))[index] = value;
    }

    void copyRawData(const void* data) {
        memcpy(_data, data, _dataSize);
    }

    void setRawData(const void* data) {
        _data = const_cast<void*>(data);
    }

public:
    struct SorterDeserializeSettings {
        size_t _dim;
        ScalarType _type;
    };

    void serializeForSorter(BufBuilder& buf) const {
        buf.appendBuf(_data, _dataSize);
    }

    static VectorView deserializeForSorter(
        BufReader& reader,
        const SorterDeserializeSettings& settings
    ) {
        VectorView res(settings._type, settings._dim);
        res.setRawData(reader.skip(res.getDataSize()));
        return res;
    }

protected:
    VectorView(ScalarType type, size_t dim)
    : _type(type),
      _dim(dim),
      _dataSize(dim * getScalarSize(type)),
      _data(nullptr) {
    }

protected:
    ScalarType _type;
    size_t _dim;
    size_t _dataSize;
    void* _data;
};

class Vector : public VectorView {
public:
    Vector()
    : VectorView(),
      _ownedData(nullptr) {
    }

    Vector(ScalarType type, size_t dim)
    : VectorView(type, dim) {
        _ownedData = std::make_unique<char[]>(_dataSize);
        uassert(ErrorCodes::InternalError, "Failed to allocate vector", _ownedData);
        _data = _ownedData.get();
    }

    Vector(size_t dim)
    : Vector(ScalarType::kFloat, dim) {
    }

    Vector(const VectorView& other)
    : VectorView(other.getType(), other.getDim()) {
        _ownedData = std::make_unique<char[]>(_dataSize);
        uassert(ErrorCodes::InternalError, "Failed to allocate vector", _ownedData);
        _data = _ownedData.get();
        memcpy(_data, other.getRawData(), _dataSize);
    }

    Vector(const Vector& other)
    : VectorView(other.getType(), other.getDim()) {
        _ownedData = std::make_unique<char[]>(_dataSize);
        uassert(ErrorCodes::InternalError, "Failed to allocate vector", _ownedData);
        _data = _ownedData.get();
        memcpy(_data, other.getRawData(), _dataSize);
    }

    Vector(Vector&& other)
    : VectorView(other._type, other._dim) {
        _ownedData = std::move(other._ownedData);
        _data = _ownedData.get();
        other._dim = 0;
        other._dataSize = 0;
        other._data = nullptr;
    }

    ~Vector() = default;

    Vector& operator=(const VectorView& other) {
        _type = other.getType();
        _dim = other.getDim();
        _dataSize = other.getDataSize();
        _ownedData = std::make_unique<char[]>(_dataSize);
        uassert(ErrorCodes::InternalError, "Failed to allocate vector", _ownedData);
        _data = _ownedData.get();
        memcpy(_data, other.getRawData(), _dataSize);
        return *this;
    }

    Vector& operator=(const Vector& other) {
        _type = other.getType();
        _dim = other.getDim();
        _dataSize = other.getDataSize();
        _ownedData = std::make_unique<char[]>(_dataSize);
        uassert(ErrorCodes::InternalError, "Failed to allocate vector", _ownedData);
        _data = _ownedData.get();
        memcpy(_data, other.getRawData(), _dataSize);
        return *this;
    }

    Vector& operator=(Vector&& other) {
        std::swap(_type, other._type);
        std::swap(_dim, other._dim);
        std::swap(_ownedData, other._ownedData);
        std::swap(_dataSize, other._dataSize);
        _data = _ownedData.get();
        other._data = other._ownedData.get();
        return *this;
    }

    void resetZero() {
        memset(_data, 0, _dataSize);
    }

    void force(ScalarType type, size_t dim) {
        if (_type == type && _dim == dim) {
            return;
        }
        dassert(getScalarSize(type) * dim <= _dataSize);
        _type = type;
        _dim = dim;
        _dataSize = dim * getScalarSize(type);
    }

    void resize(size_t dim) {
        if (dim == _dim) {
            return;
        }
        size_t newDataSize = dim * getScalarSize(_type);
        std::unique_ptr<char[]> newData(new char[newDataSize]);
        uassert(ErrorCodes::InternalError, "Failed to allocate vector", newData);
        char* dstPtr = newData.get();
        if (dim > _dim) {
            memcpy(dstPtr, _data, _dataSize);
            memset((char*)dstPtr + _dataSize, 0, newDataSize - _dataSize);
        } else {
            memcpy(dstPtr, _data, newDataSize);
        }
        _ownedData.swap(newData);
        _dim = dim;
        _dataSize = newDataSize;
        _data = _ownedData.get();
    }

    bool isValid() const {
        return _data != nullptr;
    }

    VectorView getView() const {
        return VectorView(*this);
    }

protected:
    std::unique_ptr<char[]> _ownedData;
};

} // namespace vector_index
} // namespace mongo