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
      _data(nullptr),
      _dataSize(0) {
    }

    VectorView(ScalarType type, void* data, size_t dataSize)
    : _type(type),
      _data(data),
      _dataSize(dataSize) {
    }

    VectorView(ScalarType type, const void* data, size_t dataSize)
    : _type(type),
      _data(const_cast<void*>(data)),
      _dataSize(dataSize) {
    }

    VectorView(const VectorView& other)
    : _type(other._type),
      _data(other._data),
      _dataSize(other._dataSize) {
    }

    VectorView& operator=(const VectorView& other) {
        _type = other._type;
        _data = other._data;
        _dataSize = other._dataSize;
        return *this;
    }

    inline ScalarType getType() const {
        return _type;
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

    void copyRawData(const void* data) {
        memcpy(_data, data, _dataSize);
    }

    void setRawData(const void* data) {
        _data = const_cast<void*>(data);
    }

    void reset() {
        _data = nullptr;
        _dataSize = 0;
    }

protected:
    VectorView(ScalarType type, size_t dataSize = 0)
    : _type(type),
      _data(nullptr),
      _dataSize(dataSize) {
    }

protected:
    ScalarType _type;
    void* _data;
    size_t _dataSize;
};

class Vector : public virtual VectorView {
public:
    Vector()
    : VectorView(),
      _ownedData(nullptr) {
    }

    Vector(ScalarType type, size_t dataSize)
    : VectorView(type, dataSize) {
      _ownedData = std::make_unique<char[]>(_dataSize);
      uassert(ErrorCodes::InternalError, "Failed to allocate vector", _ownedData);
      _data = _ownedData.get();
    }

    Vector(const VectorView& other)
    : VectorView(other.getType(), other.getDataSize()) {
        _ownedData = std::make_unique<char[]>(_dataSize);
        uassert(ErrorCodes::InternalError, "Failed to allocate vector", _ownedData);
        _data = _ownedData.get();
        memcpy(_data, other.getRawData(), _dataSize);
    }

    Vector(const Vector& other)
    : VectorView(other._type, other._dataSize) {
        _ownedData = std::make_unique<char[]>(_dataSize);
        uassert(ErrorCodes::InternalError, "Failed to allocate vector", _ownedData);
        _data = _ownedData.get();
        memcpy(_data, other.getRawData(), _dataSize);
    }

    Vector(Vector&& other)
    : VectorView(other._type, other._dataSize) {
        _ownedData = std::move(other._ownedData);
        _data = _ownedData.get();
        other._dataSize = 0;
        other._data = nullptr;
    }

    ~Vector() = default;

    Vector& operator=(const VectorView& other) {
        _type = other.getType();
        _dataSize = other.getDataSize();
        _ownedData = std::make_unique<char[]>(_dataSize);
        uassert(ErrorCodes::InternalError, "Failed to allocate vector", _ownedData);
        _data = _ownedData.get();
        memcpy(_data, other.getRawData(), _dataSize);
        return *this;
    }

    Vector& operator=(const Vector& other) {
        _type = other._type;
        _dataSize = other._dataSize;
        _ownedData = std::make_unique<char[]>(_dataSize);
        uassert(ErrorCodes::InternalError, "Failed to allocate vector", _ownedData);
        _data = _ownedData.get();
        memcpy(_data, other.getRawData(), _dataSize);
        return *this;
    }

    Vector& operator=(Vector&& other) {
        std::swap(_type, other._type);
        std::swap(_ownedData, other._ownedData);
        std::swap(_dataSize, other._dataSize);
        _data = _ownedData.get();
        other._data = other._ownedData.get();
        return *this;
    }

    bool isValid() const {
        return _data != nullptr;
    }

    VectorView getVectorView() const {
        return VectorView(*this);
    }

    std::unique_ptr<char[]> release() {
        VectorView::reset();
        return std::move(_ownedData);
    }

protected:
    void _resize(size_t dataSize) {
        if (dataSize == _dataSize) {
            return;
        }
        std::unique_ptr<char[]> newData(new char[dataSize]);
        uassert(ErrorCodes::InternalError, "Failed to allocate vector", newData);
        if (dataSize > _dataSize) {
            memcpy(newData.get(), _data, _dataSize);
            memset(newData.get() + _dataSize, 0, dataSize - _dataSize);
        } else {
            memcpy(newData.get(), _data, dataSize);
        }
        _ownedData.swap(newData);
        _data = _ownedData.get();
        _dataSize = dataSize;
    }

protected:
    std::unique_ptr<char[]> _ownedData;
};

class DenseVectorView : public virtual VectorView {
public:
    DenseVectorView()
    : VectorView(),
      _dim(0) {
    }

    DenseVectorView(ScalarType type, size_t dim, void* data)
    : VectorView(type, data, dim * getScalarSize(type)),
      _dim(dim) {
    }

    DenseVectorView(ScalarType type, size_t dim, const void* data)
    : VectorView(type, data, dim * getScalarSize(type)),
      _dim(dim) {
    }

    DenseVectorView(const DenseVectorView& other)
    : VectorView(other),
      _dim(other._dim) {
    }

    DenseVectorView(const VectorView& other, size_t dim)
    : VectorView(other),
      _dim(dim) {
    }

    DenseVectorView& operator =(const DenseVectorView& other) {
        (void)VectorView::operator =(other);
        _dim = other._dim;
        return *this;
    }

    inline size_t getDim() const {
        return _dim;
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

public:
    struct SorterDeserializeSettings {
        size_t _dim;
        ScalarType _type;
    };

    void serializeForSorter(BufBuilder& buf) const {
        buf.appendBuf(_data, _dataSize);
    }

    static DenseVectorView deserializeForSorter(
        BufReader& reader,
        const SorterDeserializeSettings& settings
    ) {
        DenseVectorView res(settings._type, settings._dim);
        res.setRawData(reader.skip(res.getDataSize()));
        return res;
    }

protected:
    DenseVectorView(ScalarType type, size_t dim)
    : VectorView(type, dim * getScalarSize(type)),
      _dim(dim) {
    }

protected:
    size_t _dim;
};

class DenseVector : public Vector, public DenseVectorView {
public:
    DenseVector()
    : VectorView(),
      Vector(),
      DenseVectorView() {
    }

    DenseVector(ScalarType type, size_t dim)
    : VectorView(type, dim * getScalarSize(type)),
      Vector(type, dim * getScalarSize(type)),
      DenseVectorView(type, dim) {
    }

    DenseVector(const DenseVectorView& other)
    : VectorView(other),
      Vector(other),
      DenseVectorView(other) {
    }

    DenseVector(const DenseVector& other)
    : VectorView(other),
      Vector(other),
      DenseVectorView(other) {
    }

    DenseVector(DenseVector&& other)
    : VectorView(std::move(other)),
      Vector(std::move(other)),
      DenseVectorView(std::move(other)) {
    }

    DenseVector(Vector&& other, size_t dim)
    : VectorView(std::move(other)),
      Vector(std::move(other)),
      DenseVectorView(other.getType(), dim) {
    }

    ~DenseVector() = default;

    DenseVector& operator=(const DenseVectorView& other) {
        (void)Vector::operator =(other);
        _dim = other.getDim();
        return *this;
    }

    DenseVector& operator=(const DenseVector& other) {
        (void)Vector::operator =(other);
        _dim = other._dim;
        return *this;
    }

    DenseVector& operator=(DenseVector&& other) {
        (void)Vector::operator =(std::move(other));
        std::swap(_dim, other._dim);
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
        _resize(dim * getScalarSize(_type));
        _dim = dim;
    }

    DenseVectorView getDenseVectorView() const {
        return DenseVectorView(*this);
    }
};

class SparseVectorView : public virtual VectorView {
public:
    SparseVectorView()
    : VectorView() {
    }

    SparseVectorView(ScalarType type, void* data)
    : VectorView(type, data, calcDataSize(type, getNonZeroDim(data))) {
    }

    SparseVectorView(ScalarType type, const void* data)
    : VectorView(type, data, calcDataSize(type, getNonZeroDim(data))) {
    }

    SparseVectorView(const SparseVectorView& other)
    : VectorView(other) {
    }

    SparseVectorView(const VectorView& other)
    : VectorView(other) {
    }

    SparseVectorView& operator=(const SparseVectorView& other) {
        (void)VectorView::operator =(other);
        return *this;
    }

    inline uint32_t getNonZeroDim() const {
        return getNonZeroDim(_data);
    }

    inline uint32_t getMaxDim() const {
        uint32_t nonZeroDim = getNonZeroDim();
        if (nonZeroDim > 0) {
            return *(uint32_t*)(
                (char*)(_data) +
                sizeof(uint32_t) +
                getSparseScalarSize(_type) * (nonZeroDim - 1)
            );
        }
        return 0;
    }

    template<typename T>
    inline SparseScalar<T>& getSparseScalarRefAs(size_t index) {
        dassert(index < getNonZeroDim());
        return *(_getSparseDataAs<T>(_data) + index);
    }

    template<typename T>
    inline const SparseScalar<T>& getSparseScalarRefAs(size_t index) const {
        dassert(index < getNonZeroDim());
        return *(_getSparseDataAs<T>(_data) + index);
    }

    inline static uint32_t getNonZeroDim(const void* data) {
        return data ? *(uint32_t*)(data) : 0;
    }

    inline static size_t calcDataSize(ScalarType type, uint32_t nonZeroDim) {
        return sizeof(uint32_t) + nonZeroDim * getSparseScalarSize(type);
    }

    template<typename T>
    inline static size_t calcDataSize(uint32_t nonZeroDim) {
        return sizeof(uint32_t) + nonZeroDim * (sizeof(SparseScalar<T>));
    }

    inline static size_t calcDataSize(ScalarType type, const void* data) {
        return sizeof(uint32_t) + getNonZeroDim(data) * getSparseScalarSize(type);
    }

    template<typename T>
    inline static size_t calcDataSize(const void* data) {
        return sizeof(uint32_t) + getNonZeroDim(data) * (sizeof(SparseScalar<T>));
    }

protected:
    SparseVectorView(ScalarType type, uint32_t nonZeroDim)
    : VectorView(type, calcDataSize(type, nonZeroDim)) {
    }

    template<typename T>
    inline static SparseScalar<T>* _getSparseDataAs(void* data) {
        return ((SparseVectorData<T>*)(data))->data;
    }

    template<typename T>
    inline static const SparseScalar<T>* _getSparseDataAs(const void* data) {
        return ((const SparseVectorData<T>*)(data))->data;
    }

    template<typename T>
    SparseScalar<T>& _getSparseScalarRefAs(uint32_t index) {
        return *(_getSparseDataAs<T>(_data) + index);
    }
};

class SparseVector : public Vector, public SparseVectorView {
public:
    SparseVector()
    : VectorView(),
      Vector(),
      SparseVectorView() {
    }

    SparseVector(ScalarType type, uint32_t nonZeroDim = 0)
    : VectorView(type, calcDataSize(type, nonZeroDim)),
      Vector(type, calcDataSize(type, nonZeroDim)),
      SparseVectorView(type, nonZeroDim) {
    }

    SparseVector(const SparseVectorView& other)
    : VectorView(other),
      Vector(other),
      SparseVectorView(other) {
    }

    SparseVector(const SparseVector& other)
    : VectorView(other),
      Vector(other),
      SparseVectorView(other) {
    }

    SparseVector(SparseVector&& other)
    : VectorView(std::move(other)),
      Vector(std::move(other)),
      SparseVectorView(std::move(other)) {
    }

    ~SparseVector() = default;

    SparseVector& operator=(const SparseVectorView& other) {
        (void)Vector::operator =(other);
        return *this;
    }

    SparseVector& operator=(const SparseVector& other) {
        (void)Vector::operator =(other);
        return *this;
    }

    SparseVector& operator=(SparseVector&& other) {
        (void)Vector::operator =(std::move(other));
        return *this;
    }

    SparseVectorView getSparseVectorView() const {
        return SparseVectorView(*this);
    }

    template<typename T>
    void appendScalarAs(ScalarIndexType index, T value) {
        uint32_t curNonZeroDim = getNonZeroDim();
        uint32_t newNonZeroDim = curNonZeroDim + 1;
        size_t newDataSize = calcDataSize<T>(newNonZeroDim);
        if (newDataSize > _dataSize) {
            _expand(curNonZeroDim + _kExpandStep);
        }
        SparseScalar<T>& ref = _getSparseScalarRefAs<T>(curNonZeroDim);
        ref.index = index;
        ref.value = value;
        _setNonZeroDim(newNonZeroDim);
    }

    template<typename T>
    Status doneAppendAs(bool needSort) {
        uint32_t nonZeroDim = getNonZeroDim();
        // sort if needed
        if (needSort) {
            if (nonZeroDim > 1) {
                std::sort(_getSparseDataAs<T>(_data),
                          _getSparseDataAs<T>(_data) + nonZeroDim);
                for (uint32_t i = 1; i < nonZeroDim; ++i) {
                    if (_getSparseDataAs<T>(_data)[i - 1].index >=
                        _getSparseDataAs<T>(_data)[i].index) {
                        return Status(
                            ErrorCodes::TypeMismatch,
                            str::stream()
                                << "Sparse vector index contains duplicate index "
                                << _getSparseDataAs<T>(_data)[i].index
                        );
                    }
                }
            }
        }
        // shrink to fit
        _dataSize = calcDataSize<T>(nonZeroDim);
        return Status::OK();
    }

protected:
    static const uint32_t _kExpandStep = 16;

    void _expand(uint32_t newCapacity) {
        if (newCapacity == getNonZeroDim()) {
            return;
        }
        _resize(calcDataSize(_type, newCapacity));
    }

    void _setNonZeroDim(uint32_t nonZeroDim) {
        *(uint32_t*)(_data) = nonZeroDim;
    }
};

} // namespace vector_index
} // namespace mongo