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

#include "mongo/db/exec/document_value/document.h"
#include "mongo/db/index/vector_index/util/hardware.h"
#include "mongo/db/index/vector_index/util/vector.h"
#include "mongo/db/index/vector_index/space/space.h"
#include "mongo/db/index/vector_index/vector_index_trainer.h"
#include "mongo/db/storage/sorted_data_interface.h"
#include <any>

namespace mongo {
namespace vector_index {

class QuantizerInterface {
public:
    QuantizerInterface(
        ScalarType type,
        size_t dim,
        ScalarType quantizedType,
        size_t quantizedDim
    ) : _type(type),
        _quantizedType(quantizedType),
        _dim(dim),
        _size(dim * getScalarSize(type)),
        _quantizedDim(quantizedDim),
        _quantizedSize(quantizedDim * getScalarSize(quantizedType)) {
    };

    virtual ~QuantizerInterface() = default;

    ScalarType getType() const {
        return _type;
    }

    size_t getDim() const {
        return _dim;
    }

    size_t getSize() const {
        return _size;
    }

    ScalarType getQuantizedType() const {
        return _quantizedType;
    }

    size_t getQuantizedDim() const {
        return _quantizedDim;
    }

    size_t getQuantizedSize() const {
        return _quantizedSize;
    }

    void encode(DenseVector& vector) const {
        dassert(vector.getType() == _type);
        dassert(vector.getDim() == _dim);
        if (_canEncodeOnSelf()) {
            _encode(vector.getRawData(), vector.getRawData());
            vector.force(_quantizedType, _quantizedDim);
        } else {
            DenseVector quantized(_quantizedType, _quantizedDim);
            _encode(vector.getRawData(), quantized.getRawData());
            vector = std::move(quantized);
        }
    }

    void encode(DenseVector& vector, DenseVector& quantized) const {
        dassert(vector.getType() == _type);
        dassert(vector.getDim() == _dim);
        dassert(quantized.getType() == _quantizedType);
        dassert(quantized.getDim() == _quantizedDim);
        _encode(vector.getRawData(), quantized.getRawData());
    }

    virtual float fixup(float dist) {
        return dist;
    }

    virtual Status train(
        const VectorIndexInterface& interface,
        const CollectionPtr& collection,
        size_t trainSize,
        OperationContext* opCtx
    ) {
        return Status::OK();
    }

    virtual Status initAsEmpty(
        const VectorIndexInterface& interface,
        const CollectionPtr& collection,
        OperationContext* opCtx
    ) {
        return Status::OK();
    }

    virtual Status initFromMetadata(
        const VectorIndexMetadata& metadata,
        OperationContext* opCtx
    ) {
        if (metadata.getQuantizerMetadata()) {
            return {ErrorCodes::InternalError, "Quantizer metadata is not empty"};
        }
        return Status::OK();
    }

    virtual Status initFromMetadata(
        const VectorIndexCentroid& centroid,
        ClusterInitContext& context,
        OperationContext* opCtx
    ) {
        return {ErrorCodes::InternalError, "Quantizer does not support centroid data"};
    }

    virtual Status initFromMetadataDone(
        const VectorIndexMetadata& metadata,
        const ClusterInitContext& context,
        OperationContext* opCtx
    ) {
        if (context.initedCentroids > 0) {
            return {ErrorCodes::InternalError, "Quantizer does not support centroid data"};
        }
        return Status::OK();
    }

    virtual StatusWith<std::map<std::string, std::any>>
    saveMetadata(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface>& interface
    ) const {
        static const std::map<std::string, std::any> empty;
        return empty;
    }

    virtual Status loadMetadata(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface,
        const std::map<std::string, std::any>& info
    ) {
        return Status::OK();
    }

    virtual void reset() {
    }

    virtual void getStats(
        OperationContext* opCtx,
        MutableDocument& res,
        bool diagnostic
    ) {
    }

    virtual boost::optional<VectorIndexClusterMetadata> getClusterMetadata(
        OperationContext* opCtx
    ) {
        return boost::none;
    }

    virtual boost::optional<VectorIndexCentroid> getCentroidMetadata(
        OperationContext* opCtx,
        size_t index
    ) {
        return boost::none;
    }

    virtual bool validateExtraKey(
        const KeyString::Value& keyString,
        bool firstPass,
        bool& knownKey
    ) const {
        knownKey = false;
        return false;
    }

    virtual bool isSymDistCalc() const {
        return true;
    }

    typedef float (*FIXUP_FUNC)(
        std::unique_ptr<SpaceInterface>&,
        QuantizerInterface&,
        float
    );

    static inline float fixupWithDequantize(
        std::unique_ptr<SpaceInterface>& space,
        QuantizerInterface& quantizer,
        float dist
    ) {
        return space->fixup(quantizer.fixup(dist));
    }

    static inline float fixupWithoutDequantize(
        std::unique_ptr<SpaceInterface>& space,
        QuantizerInterface& quantizer,
        float dist
    ) {
        return space->fixup(dist);
    }

    class SpaceQuantized : public SpaceInterface {
    public:
        SpaceQuantized(
            QuantizerInterface& quantizer,
            VectorSimilarityEnum similarity,
            VectorHardwareSupport support
        ) : SpaceInterface(quantizer.getQuantizedType(), quantizer.getQuantizedDim()),
            _quantizer(quantizer),
            _space(SpaceFactory::createSpace(
                quantizer.getQuantizedType(),
                similarity,
                quantizer.getQuantizedDim(),
                support
            )) {
            if (_space->needDequantize()) {
                _fixupFunc = fixupWithDequantize;
            } else {
                _fixupFunc = fixupWithoutDequantize;
            }
        }

        virtual ~SpaceQuantized() = default;

        virtual VectorSimilarityEnum getSimilarity() const override {
            return _space->getSimilarity();
        }

        virtual inline float toScore(float dist) override {
            return _space->toScore(dist);
        }

        virtual inline float fixup(float dist) override {
            return _fixupFunc(_space, _quantizer, dist);
        }

        virtual inline bool needDequantize() const override {
            return false;
        }

    protected:
        virtual inline float _calculateSimilarity(const void* pVect1, const void* pVect2) override {
            return _space->calculateRawSimilarity(pVect1, pVect2);
        }

    protected:
        QuantizerInterface& _quantizer;
        std::unique_ptr<SpaceInterface> _space;
        FIXUP_FUNC _fixupFunc;
    };

    virtual std::unique_ptr<SpaceInterface> createSpace(
        VectorSimilarityEnum similarity,
        VectorHardwareSupport support
    ) {
        return std::make_unique<SpaceQuantized>(*this, similarity, support);
    }

protected:
    virtual bool _canEncodeOnSelf() const = 0;
    virtual void _encode(const void *from, void *to) const = 0;

protected:
    ScalarType _type;
    ScalarType _quantizedType;
    size_t _dim;
    size_t _size;
    size_t _quantizedDim;
    size_t _quantizedSize;
};

} // namespace vector_index
} // namespace mongo