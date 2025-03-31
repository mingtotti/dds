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

#include "mongo/db/index/vector_index/quantizer/quantizer_interface.h"
#include "mongo/db/index/vector_index/space/space.h"
#include "mongo/db/index/vector_index/cluster/cluster.h"
#include "mongo/db/index/vector_index/util/vector_slicer.h"
#include "mongo/db/index/vector_index_interface.h"
#include <cmath>
#include <memory>

namespace mongo {
namespace vector_index {

template<typename TO_TYPE>
class QuantizerPQBase : public QuantizerInterface {
protected:
    typedef QuantizerInterface BASE;
public:
    QuantizerPQBase(
        VectorSimilarityEnum similarity,
        size_t dim,
        size_t segments,
        ScalarType quantizedType,
        bool isSymDistCalc,
        VectorHardwareSupport support
    ) : BASE(ScalarType::kFloat, dim, quantizedType, dim <= segments ? dim : segments),
        _segments(dim <= segments ? dim : segments),
        _isSymDistCalc(isSymDistCalc),
        _slicer(dim, dim <= segments ? dim : segments),
        _isReady(false),
        _distCache(ScalarType::kFloat) {
        dassert(getScalarSize(quantizedType) == sizeof(TO_TYPE));
        dassert(dim >= _segments);
        _setDefaultCentroids();
        _clusters.reserve(_segments);
        // create spaces
        size_t based = _dim / _segments;
        size_t remain = _dim % _segments;
        _spaceBased = SpaceFactory::createSpace(
            ScalarType::kFloat,
            similarity,
            based,
            support
        );
        if (remain > 0) {
            _spaceRemain = SpaceFactory::createSpace(
                ScalarType::kFloat,
                similarity,
                based + 1,
                support
            );
        }
        // create clusters
        size_t offset = 0;
        for (size_t i = 0; i < _segments; ++i) {
            size_t subDim = based;
            SpaceInterface* space = nullptr;
            if (remain > 0) {
                invariant(_spaceRemain);
                space = _spaceRemain.get();
                ++subDim;
                --remain;
            } else {
                invariant(_spaceBased);
                space = _spaceBased.get();
            }
            auto clusterPtr = std::make_unique<Cluster>(space, _centroids, false);
            uassert(ErrorCodes::InternalError, "Failed to allocate cluster", clusterPtr);
            _clusters.push_back(std::move(clusterPtr));

            _slicer.setSliceOffset(i, offset);
            offset += subDim;
        }
        dassert(offset == _dim);
        _slicer.setSliceOffset(_segments, offset);
    }

    virtual ~QuantizerPQBase() = default;

    virtual inline float fixup(float dist) override {
        return dist;
    }

    size_t getM() const {
        return _segments;
    }

    size_t getCentroids() const {
        return _centroids;
    }

    const Cluster& getCluster(size_t index) const {
        dassert(index < _segments);
        return *(_clusters[index]);
    }

    Cluster& getCluster(size_t index) {
        dassert(index < _segments);
        return *(_clusters[index]);
    }

    const std::vector<std::unique_ptr<Cluster>>& getClusters() const {
        return _clusters;
    }

    virtual Status train(
        const VectorIndexInterface& interface,
        const CollectionPtr& collection,
        size_t trainSize,
        OperationContext* opCtx
    ) override {
        auto res = VectorIndexTrainer::trainClusters(
            interface,
            collection,
            _centroids,
            _clusters,
            _slicer,
            trainSize,
            opCtx
        );
        if (!res.isOK()) {
            return res.getStatus();
        }
        if (res.getValue() == 0) {
            return {ErrorCodes::InternalError, "Invalid number of centroids"};
        }
        _setCentroids(res.getValue());
        _fillDistCache(gExpectedVectorHardwareSupport);
        _isReady = true;
        return Status::OK();
    }

    virtual Status initAsEmpty(
        const VectorIndexInterface& interface,
        const CollectionPtr& collection,
        OperationContext* opCtx
    ) override {
        for (auto& cluster : _clusters) {
            cluster->shrinkNumClusters(1);
            cluster->setReady(true);
        }
        _setCentroids(1);
        _fillDistCache(gExpectedVectorHardwareSupport);
        _isReady = true;
        return Status::OK();
    }

    virtual Status initFromMetadata(
        const VectorIndexMetadata& metadata,
        OperationContext* opCtx
    ) override {
        if (!metadata.getQuantizerMetadata()) {
            return {ErrorCodes::InternalError, "Missing quantizer metadata"};
        }
        const VectorIndexClusterMetadata& pqMetadata = metadata.getQuantizerMetadata().get();
        if (pqMetadata.getUsage() != VectorIndexClusterUsageEnum::QUANTIZER) {
            return {ErrorCodes::InternalError, "Invalid quantizer metadata usage"};
        }
        if (pqMetadata.getType() != VectorIndexClusterTypeEnum::PQ) {
            return {ErrorCodes::InternalError, "Invalid quantizer metadata type"};
        }
        int32_t nlist = pqMetadata.getNlist();
        for (std::unique_ptr<Cluster>& cluster : _clusters) {
            cluster->reset(nlist);
        }
        _setCentroids(nlist);
        return Status::OK();
    }

    virtual Status initFromMetadata(
        const VectorIndexCentroid& centroid,
        ClusterInitContext& context,
        OperationContext* opCtx
    ) override {
        if (centroid.getType() != VectorIndexClusterTypeEnum::PQ) {
            return {ErrorCodes::InternalError, "Invalid centroid type"};
        }
        int32_t id = centroid.getId();
        if (id < 0 || id >= static_cast<int32_t>(_centroids)) {
            return {ErrorCodes::InternalError, "Invalid centroid ID"};
        }
        const auto& centroidData = centroid.getVector();
        if (centroidData.index() != 0) {
            return {ErrorCodes::InternalError, "Invalid centroid data type"};
        }
        const std::vector<double>& data = stdx::get<std::vector<double>>(centroidData);
        if (data.size() != _dim) {
            return {ErrorCodes::InternalError, "Invalid centroid dimension"};
        }
        size_t i = 0;
        for (std::unique_ptr<Cluster>& cluster : _clusters) {
            DenseVectorView centroid = cluster->getCentroid(id);
            for (size_t j = 0; j < cluster->getDim(); ++j) {
                centroid.setScalarAs(j, static_cast<float>(data[i++]));
            }
        }
        ++context.initedCentroids;
        return Status::OK();
    }

    virtual Status initFromMetadataDone(
        const VectorIndexMetadata& metadata,
        const ClusterInitContext& context,
        OperationContext* opCtx
    ) override {
        if (context.initedCentroids != _centroids) {
            return {ErrorCodes::InternalError, "Invalid number of centroids"};
        }
        for (std::unique_ptr<Cluster>& cluster : _clusters) {
            cluster->setReady(true);
        }
        _fillDistCache(gExpectedVectorHardwareSupport);
        _isReady = true;
        return Status::OK();
    }

    virtual StatusWith<std::map<std::string, std::any>>
    saveMetadata(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface>& interface
    ) const override {
        WriteUnitOfWork wunit(opCtx);
        VectorIndexInterface::WriteContext writeContext(opCtx, interface);
        for (size_t i = 0; i < _centroids; ++i) {
            KeyString::PooledBuilder keyString(
                writeContext._pooledBuilder,
                KeyString::Version::kLatestVersion,
                Ordering::allAscending()
            );
            keyString.appendNumberInt(
                VectorIndexInterface::kQuantizerMetadataBegin + static_cast<int32_t>(i)
            );
            // fake record ID
            keyString.appendRecordId(RecordId(i + 1));
            for (auto& clusterPtr : _clusters) {
                keyString.appendExtraInfo(
                    clusterPtr->getCentroidRawData(i),
                    clusterPtr->getCentroidSize()
                );
            }
            Status status = writeContext._bulkBuilder->addKey(keyString.release());
            if (!status.isOK()) {
                return status;
            }
        }
        wunit.commit();
        std::map<std::string, std::any> info;
        info["segments"] = std::to_string(_segments);
        info["nlist"] = std::to_string(_centroids);
        return {info};
    }

    virtual Status loadMetadata(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface,
        const std::map<std::string, std::any>& info
    ) override {
        dassert(!_isReady);
        auto valueRes = VectorIndexInterface::getStringFromAnyMap(info, "segments");
        if (!valueRes.isOK()) {
            return valueRes.getStatus();
        }
        size_t segments = std::stoul(valueRes.getValue());
        if (segments != _segments) {
            return {ErrorCodes::InternalError, "Mismatched quantizer segments"};
        }
        valueRes = VectorIndexInterface::getStringFromAnyMap(info, "nlist");
        if (!valueRes.isOK()) {
            return valueRes.getStatus();
        }
        _setCentroids(std::stoul(valueRes.getValue()));
        BufBuilder keyBuffer;
        auto cursor = interface->newCursor(opCtx, true);
        cursor->setEndPosition(
            BSON("" << VectorIndexInterface::kQuantizerMetadataEnd), false
        );
        // move to first
        auto keyStringVersion = interface->getKeyStringVersion();
        KeyString::Builder firstKeyStringBuilder(
                keyStringVersion,
                BSON("" << VectorIndexInterface::kQuantizerMetadataBegin),
                Ordering::allAscending(),
                KeyString::Discriminator::kExclusiveBefore
        );
        auto firstKeyString = firstKeyStringBuilder.getValueCopy();
        size_t count = 0;
        auto res = cursor->seekForKeyString(firstKeyString);
        while (res) {
            bool knownKey = false;
            // check prefix and extract index of centroid
            auto checkRes = _checkCentroid(res->keyString, knownKey);
            if (!checkRes.isOK()) {
                return checkRes.getStatus();
            }
            int32_t index = checkRes.getValue().first;
            const void* extraInfo = checkRes.getValue().second;
            if (nullptr == extraInfo) {
                break;
            }
            DenseVectorView vec(_type, _dim, extraInfo);
            for (size_t i = 0; i < _clusters.size(); ++i) {
                _clusters[i]->setCentroid(index, _slicer.getSlice(i, vec));
            }
            ++count;
            res = cursor->nextKeyString();
        }
        if (count != _centroids) {
            return Status(
                ErrorCodes::InternalError,
                str::stream()
                    << "Invalid number of centroids " << count
                    << ", expecting " << _centroids
            );
        }
        for (auto& cluster : _clusters) {
            cluster->setReady(true);
        }
        _fillDistCache(gExpectedVectorHardwareSupport);
        _isReady = true;
        return Status::OK();
    }

    virtual void reset() override {
        _isReady = false;
        _setDefaultCentroids();
        for (auto& cluster : _clusters) {
            cluster->reset(_centroids);
            cluster->setReady(false);
        }
        _distCache.release();
    }

    virtual void getStats(
        OperationContext* opCtx,
        MutableDocument& res,
        bool diagnostic
    ) override {
        BSONObjBuilder builder;
        builder.append("segments", static_cast<int>(getM()));
        builder.append("nlist", static_cast<int>(_centroids));
        res["pqStats"] = Value(builder.obj());
    }

    virtual boost::optional<VectorIndexClusterMetadata> getClusterMetadata(
        OperationContext* opCtx
    ) override {
        VectorIndexClusterMetadata cluster;
        cluster.setUsage(VectorIndexClusterUsageEnum::QUANTIZER);
        cluster.setType(VectorIndexClusterTypeEnum::PQ);
        cluster.setNlist(_centroids);
        cluster.setNumDimensions(_dim);
        return {cluster};
    }

    virtual boost::optional<VectorIndexCentroid> getCentroidMetadata(
        OperationContext* opCtx,
        size_t index
    ) override {
        if (index >= _centroids) {
            return boost::none;
        }
        VectorIndexCentroid centroid;
        centroid.setId(static_cast<int>(index));
        centroid.setUsage(VectorIndexClusterUsageEnum::QUANTIZER);
        centroid.setType(VectorIndexClusterTypeEnum::PQ);
        std::vector<double> v(_dim);
        size_t i = 0;
        for (auto& clusterPtr : _clusters) {
            auto centroidRaw = clusterPtr->getCentroid(index);
            for (size_t j = 0; j < centroidRaw.getDim(); ++j) {
                v[i++] = static_cast<double>(centroidRaw.getScalarAs<float>(j));
            }
        }
        centroid.setVector(v);
        return {centroid};
    }

    virtual bool validateExtraKey(
        const KeyString::Value& keyString,
        bool firstPass,
        bool& knownKey
    ) const override {
        knownKey = false;
        auto checkRes = _checkCentroid(keyString, knownKey);
        if (!checkRes.isOK()) {
            return false;
        } else if (nullptr != checkRes.getValue().second) {
            return true;
        }
        return false;
    }

    virtual bool isSymDistCalc() const override {
        return _isSymDistCalc;
    }

    class SpacePQBase : public SpaceInterface {
    public:
        SpacePQBase(
            QuantizerPQBase<TO_TYPE>& quantizer,
            VectorSimilarityEnum similarity,
            VectorHardwareSupport support
        ) : SpaceInterface(quantizer.getQuantizedType(), quantizer.getQuantizedDim()),
            _quantizer(quantizer),
            _space(
                SpaceFactory::createSpace(
                    ScalarType::kFloat,
                    similarity,
                    quantizer.getDim(),
                    support
                )
            ) {
        }

        virtual ~SpacePQBase() = default;

        virtual VectorSimilarityEnum getSimilarity() const override {
            return _space->getSimilarity();
        }

        virtual inline float toScore(float dist) override {
            return _space->toScore(dist);
        }

        virtual inline float fixup(float dist) override {
            return _space->fixup(dist);
        }

        virtual inline bool needDequantize() const override {
            return false;
        }

    protected:
        QuantizerPQBase<TO_TYPE>& _quantizer;
        std::unique_ptr<SpaceInterface> _space;
    };

    class SpacePQSDC : public SpacePQBase {
    public:
        SpacePQSDC(
            QuantizerPQBase<TO_TYPE>& quantizer,
            VectorSimilarityEnum similarity,
            VectorHardwareSupport support,
            const Matrix& cache
        ) : SpacePQBase(quantizer, similarity, support),
            _cache(cache) {
        }

        virtual ~SpacePQSDC() = default;

    protected:
        using SpacePQBase::_quantizer;
        using SpacePQBase::_space;

        virtual float _calculateSimilarity(const void* pVect1, const void* pVect2) override {
            float dist = 0.0;
            if (_cache.isValid()) {
                const TO_TYPE* p1 = static_cast<const TO_TYPE*>(pVect1);
                const TO_TYPE* p2 = static_cast<const TO_TYPE*>(pVect2);
                if (_space->getSimilarity() == VectorSimilarityEnum::COSINE) {
                    float square = 0.0;
                    float norm1 = 0.0;
                    float norm2 = 0.0;
                    for (size_t i = 0; i < _quantizer.getM(); ++i) {
                        size_t i1 = p1[i];
                        size_t i2 = p2[i];
                        if (i1 < i2) {
                            std::swap(i1, i2);
                        }
                        size_t os = (i1 * (i1 + 1) / 2) + i2;
                        size_t o1 = (i1 * (i1 + 1) / 2) + i1;
                        size_t o2 = (i2 * (i2 + 1) / 2) + i2;
                        square += _cache.getScalarAs<float>(i, os);
                        norm1 += _cache.getScalarAs<float>(i, o1);
                        norm2 += _cache.getScalarAs<float>(i, o2);
                    }
                    dist = _normScalarProductResultFix(square, norm1, norm2);
                } else {
                    for (size_t i = 0; i < _quantizer.getM(); ++i) {
                        size_t i1 = p1[i];
                        size_t i2 = p2[i];
                        if (i1 < i2) {
                            std::swap(i1, i2);
                        }
                        size_t o = (i1 * (i1 + 1) / 2) + i2;
                        dist += _cache.getScalarAs<float>(i, o);
                    }
                }
            } else {
                const TO_TYPE* p1 = static_cast<const TO_TYPE*>(pVect1);
                const TO_TYPE* p2 = static_cast<const TO_TYPE*>(pVect2);
                auto pDecoded1 = std::make_unique<float[]>(_quantizer.getDim());
                auto pDecoded2 = std::make_unique<float[]>(_quantizer.getDim());
                size_t offset = 0;
                const auto& clusters = _quantizer.getClusters();
                for (size_t i = 0; i < clusters.size(); ++i) {
                    const auto& cluster = clusters[i];
                    memcpy(
                        pDecoded1.get() + offset,
                        cluster->getCentroidRawData(p1[i]),
                        cluster->getCentroidSize()
                    );
                    memcpy(
                        pDecoded2.get() + offset,
                        cluster->getCentroidRawData(p2[i]),
                        cluster->getCentroidSize()
                    );
                    offset += cluster->getDim();
                }
                dist = _space->calculateRawSimilarity(pDecoded1.get(), pDecoded2.get());
            }
            return dist;
        }

    protected:
        const Matrix& _cache;
    };

    class SpacePQADC : public SpacePQBase {
    public:
        SpacePQADC(
            QuantizerPQBase<TO_TYPE>& quantizer,
            VectorSimilarityEnum similarity,
            VectorHardwareSupport support
        ) : SpacePQBase(quantizer, similarity, support) {
        }

        virtual ~SpacePQADC() = default;

    protected:
        using SpacePQBase::_quantizer;
        using SpacePQBase::_space;

        virtual float _calculateSimilarity(const void* pVect1, const void* pVect2) override {
            const float* pDecoded1 = static_cast<const float*>(pVect1);
            const TO_TYPE* p2 = static_cast<const TO_TYPE*>(pVect2);
            auto pDecoded2 = std::make_unique<float[]>(_quantizer.getDim());
            size_t offset = 0;
            const auto& clusters = _quantizer.getClusters();
            for (size_t i = 0; i < clusters.size(); ++i) {
                const auto& cluster = clusters[i];
                memcpy(
                    pDecoded2.get() + offset,
                    cluster->getCentroidRawData(p2[i]),
                    cluster->getCentroidSize()
                );
                offset += cluster->getDim();
            }
            return _space->calculateRawSimilarity(pDecoded1, pDecoded2.get());
        }
    };

    virtual std::unique_ptr<SpaceInterface> createSpace(
        VectorSimilarityEnum similarity,
        VectorHardwareSupport support
    ) override {
        if (_isSymDistCalc) {
            return std::make_unique<SpacePQSDC>(*this, similarity, support, _distCache);
        }
        return std::make_unique<SpacePQADC>(*this, similarity, support);
    }

protected:
    virtual void _encode(const void *from, void *to) const override {
        const float* from_ptr = static_cast<const float*>(from);
        TO_TYPE* toPtr = static_cast<TO_TYPE*>(to);
        for (size_t i = 0; i < _segments; ++i) {
            size_t subDim = _clusters[i]->getDim();
            DenseVectorView vec(_type, subDim, from_ptr);
            auto [idx, _] = _clusters[i]->getNearest(vec);
            toPtr[i] = _calcQuantizedValue(idx);
            from_ptr += subDim;
        }
    }

    inline TO_TYPE _calcQuantizedValue(size_t value) const {
        if (value > _centroids) {
            value = _centroids;
        }
        return static_cast<TO_TYPE>(value);
    }

    virtual void _fillDistCache(VectorHardwareSupport support) {
    }

    void _setDefaultCentroids() {
        _setCentroids(1 << (getScalarSize(_quantizedType) * 8));
    }

    void _setCentroids(size_t centroids) {
        uassert(
            ErrorCodes::InternalError,
            "Invalid number of centroids",
            (
                centroids > 0 &&
                centroids <= (size_t)(1 << (getScalarSize(_quantizedType) * 8))
            )
        );
        _centroids = centroids;
    }

    typedef std::pair<int32_t, const void*> CentroidVector;
    StatusWith<CentroidVector>
    _checkCentroid(
        const KeyString::Value& keyString,
        bool& knownKey
    ) const {
        knownKey = false;
        BSONObjBuilder keyBuilder;
        KeyString::toBsonSafe(
            keyString.getBuffer(),
            keyString.getSize(),
            Ordering::allAscending(),
            keyString.getTypeBits(),
            keyBuilder
        );
        auto bsonKey = keyBuilder.done();
        int32_t index = bsonKey.firstElement().numberInt();
        if (index >= 0 || index < VectorIndexInterface::kQuantizerMetadataBegin) {
            return {std::make_pair(index, nullptr)};
        }
        index -= VectorIndexInterface::kQuantizerMetadataBegin;
        if (index >= (int32_t)(_centroids)) {
            return Status(
                ErrorCodes::InternalError,
                str::stream()
                    << "Invalid index of product quantizer centroids " << index
                    << ", expecting less than " << _centroids
            );
        }
        knownKey = true;
        // get value of centroid
        auto extraInfo = keyString.getExtraInfo();
        if (extraInfo.remaining() != BASE::_size) {
            return Status(
                ErrorCodes::InternalError,
                str::stream()
                    << "Invalid size of centroid " << extraInfo.remaining()
                    << ", expecting " << BASE::_size
            );
        }
        return {std::make_pair(index, extraInfo.pos())};
    }

protected:
    size_t _segments = 0;
    size_t _centroids = 0;
    bool _isSymDistCalc = false;
    std::unique_ptr<SpaceInterface> _spaceBased;
    std::unique_ptr<SpaceInterface> _spaceRemain;
    std::vector<std::unique_ptr<Cluster>> _clusters;
    VectorSlicer _slicer;
    bool _isReady;
    Matrix _distCache;
};

class QuantizerPQ8 : public QuantizerPQBase<uint8_t> {
public:
    QuantizerPQ8(
        VectorSimilarityEnum similarity,
        size_t dim,
        size_t segments,
        bool isSymDistCalc,
        VectorHardwareSupport support
    ) : QuantizerPQBase(
        similarity,
        dim,
        segments,
        ScalarType::kUint8,
        isSymDistCalc,
        support
    ) {
        dassert(_centroids == 256);
    }

    virtual ~QuantizerPQ8() = default;

protected:
    virtual void _fillDistCache(VectorHardwareSupport support) override {
        if (!_isSymDistCalc) {
            return;
        }
        _distCache.resize(_segments, _centroids * (_centroids + 1) / 2);
        if (_spaceBased->getSimilarity() == VectorSimilarityEnum::COSINE) {
            for (size_t i = 0; i < _segments; ++i) {
                auto& cluster = _clusters[i];
                InnerProductSpace space(cluster->getDim(), support);
                size_t col = 0;
                for (size_t j = 0; j < _centroids; ++j) {
                    for (size_t k = 0; k <= j; ++k) {
                        float dist = space.calculateRawSimilarity(
                            cluster->getCentroid(j),
                            cluster->getCentroid(k)
                        );
                        _distCache.setScalarAs<float>(i, col++, dist);
                    }
                }
            }
        } else {
            for (size_t i = 0; i < _segments; ++i) {
                auto& cluster = _clusters[i];
                size_t col = 0;
                for (size_t j = 0; j < _centroids; ++j) {
                    for (size_t k = 0; k <= j; ++k) {
                        float dist = cluster->getSpace()->calculateRawSimilarity(
                            cluster->getCentroid(j),
                            cluster->getCentroid(k)
                        );
                        _distCache.setScalarAs<float>(i, col++, dist);
                    }
                }
            }
        }
    }

    bool _canEncodeOnSelf() const override {
        return true;
    }
};

} // namespace vector_index
} // namespace mongo