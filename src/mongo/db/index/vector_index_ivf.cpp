/**
 *    Copyright (C) 2024-present SequoiaDB, Inc.
 *
 *    This program is free software: you can redistribute it and/or modify
 *    it under the terms of the Server Side Public License, version 1,
 *    as published by SequoiaDB, Inc.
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

#define MONGO_LOGV2_DEFAULT_COMPONENT ::mongo::logv2::LogComponent::kVectorIndex

#include "mongo/db/index/vector_index_ivf.h"

#include <boost/algorithm/hex.hpp>
#include <boost/filesystem/operations.hpp>
#include <iomanip>
#include <typeinfo>

#include "mongo/db/catalog/collection.h"
#include "mongo/db/index/vector_access_method.h"
#include "mongo/db/index/vector_index_gen.h"
#include "mongo/db/index/vector_index/cluster/cluster_kmeans_trainer.h"
#include "mongo/db/index/vector_index/space/space_interface.h"
#include "mongo/db/storage/kv/kv_engine.h"
#include "mongo/db/repl/replication_coordinator.h"
#include "mongo/logv2/log.h"


namespace mongo {

namespace {

static const long long kDefaultNProbe = 8;

static const std::string kIVFExtraInfoField = "ivf";
static const std::string kNList = "nlist";

MONGO_FAIL_POINT_DEFINE(crashAfterPrepareRebuildIVF);
MONGO_FAIL_POINT_DEFINE(crashDuringRebuildIVF);
MONGO_FAIL_POINT_DEFINE(crashDuringSaveIVFCentroids);

} // namespace

class VectorIndexIVF::VectorSearchContextIVF : public VectorIndexInterface::VectorSearchContext {
public:
    VectorSearchContextIVF(
        vector_index::Vector &&query,
        const std::vector<std::pair<int32_t, float>>&& centroids,
        const VectorSearchSpec& request,
        long long limit
    )
    : VectorIndexInterface::VectorSearchContext(
        std::move(query),
        request,
        limit
    ),
    _candidateClusters(std::move(centroids)) {
        if (request.getNprobe()) {
            _nProbe = request.getNprobe()->coerceToInt();
        }
    }

    virtual ~VectorSearchContextIVF() = default;

    int32_t getNProbe() const {
        return _nProbe;
    }

    void addFilterSet(const RecordId& loc) {
        if (_request.getFilter()) {
            _filterSet.insert(loc);
        }
    }

    bool isFiltered(const RecordId& loc) {
        if (_request.getFilter()) {
            return _filterSet.count(loc) > 0;
        }
        return false;
    }

    std::vector<int32_t> getFirstSearchBatch(int32_t nprobe, int32_t &probed) {
        probed = 0;
        std::vector<int32_t> res;
        for (size_t i = 0;
             i < _candidateClusters.size() && i < (size_t)nprobe;
             ++i) {
            ++probed;
            if (_candidateClusters[i].first != -1) {
                res.push_back(_candidateClusters[i].first);
            }
        }
        std::sort(res.begin(), res.end());
        return res;
    }

    boost::optional<int32_t> getNextSearch(int32_t &probed) {
        if ((size_t)probed >= _candidateClusters.size()) {
            return boost::none;
        }
        for(size_t i = probed; i < _candidateClusters.size(); ++i) {
            ++probed;
            if (_candidateClusters[i].first != -1) {
                return _candidateClusters[i].first;
            }
        }
        return boost::none;
    }

    void setClusterDone(int32_t index) {
        for (size_t i = 0; i < _candidateClusters.size(); ++i) {
            if (_candidateClusters[i].first == index) {
                _candidateClusters[i].first = -1;
                break;
            }
        }
    }

protected:
    int32_t _nProbe = kDefaultNProbe;
    RecordIdSet _filterSet;
    std::vector<std::pair<int32_t, float>> _candidateClusters;
};

class VectorIndexIVF::IndexExtraValidateResultIVF : public IndexExtraValidateResult {
public:
    IndexExtraValidateResultIVF(size_t numClusters) {
        _stats = std::make_unique<vector_index::ClusterStats[]>(numClusters);
        uassert(ErrorCodes::InternalError, "Failed to allocate cluster stats", _stats);
    }

    virtual ~IndexExtraValidateResultIVF() = default;

    void onInsert(size_t index) {
        _stats[index].numPoints++;
    }

    void onDelete(size_t index) {
        _stats[index].numPoints--;
    }

public:
    std::unique_ptr<vector_index::ClusterStats[]> _stats;
};

VectorIndexIVF::VectorIndexIVF(const IndexCatalogEntry* entry,
                               const VectorSearchDefinition& definition)
    : VectorIndexInterface(entry, definition),
      _quantizeCentroids(true) {
    IVFOptions options;
    if (definition.getIvfOptions()) {
        options = definition.getIvfOptions().get();
    }
    _nList = options.getNlist();
    if (_definition.getType() == VectorIndexTypeEnum::IVF_PQ8) {
        _quantizeCentroids = false;
    } else if (
        options.getQuantizeCentroids() &&
        _definition.getType() == VectorIndexTypeEnum::IVF_SQ8
    ) {
        _quantizeCentroids = options.getQuantizeCentroids().get();
    }
    if (_quantizeCentroids) {
        _cluster = std::make_unique<vector_index::Cluster>(
            _space.get(),
            _nList,
            true
        );
    } else {
        dassert(_definition.getNumDimensions());
        _cluster = std::make_unique<vector_index::Cluster>(
            getSimilarityType(
                _definition.getSimilarity().get_value_or(
                    getDefaultSimilarity(_indexType))),
            _definition.getNumDimensions().get_value_or(1),
            _nList,
            gExpectedVectorHardwareSupport,
            true
        );
    }
    uassert(ErrorCodes::InternalError, "failed to create cluster", _cluster);
}

VectorIndexIVF::~VectorIndexIVF() {
}

Status VectorIndexIVF::insert(
    OperationContext* opCtx,
    const CollectionPtr& collection,
    const vector_index::Vector &vec,
    const RecordId& loc,
    const InsertDeleteOptions& options,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    MONGO_UNIMPLEMENTED
}

Status VectorIndexIVF::insertForRebuild(
    OperationContext* opCtx,
    const vector_index::Vector &vec,
    const RecordId& loc,
    bool replaceOnDuplicated,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    MONGO_UNIMPLEMENTED
}

Status VectorIndexIVF::optimizeForRebuild(OperationContext* opCtx) {
    MONGO_UNIMPLEMENTED
}

Status VectorIndexIVF::commitRebuild(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    MONGO_UNIMPLEMENTED
}

void VectorIndexIVF::remove(
    OperationContext* opCtx,
    const CollectionPtr& collection,
    const RecordId& loc,
    const InsertDeleteOptions& options,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    MONGO_UNIMPLEMENTED
}

Status VectorIndexIVF::update(
    OperationContext* opCtx,
    const CollectionPtr& collection,
    const vector_index::Vector &vec,
    const RecordId& loc,
    const InsertDeleteOptions& options,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    MONGO_UNIMPLEMENTED
}

std::unique_ptr<VectorIndexInterface::VectorSearchContext>
VectorIndexIVF::createSearchContext(
    vector_index::Vector &&query,
    const VectorSearchSpec& request,
    long long limit
) {
    std::unique_ptr<VectorSearchContext> res;
    std::vector<std::pair<int32_t, float>> centroids;
    dassert(_definition.getNumDimensions());
    vector_index::DenseVector denseQuery(
        std::move(query), _definition.getNumDimensions().get_value_or(1));
    if (_quantizer) {
        if (_quantizeCentroids) {
            _quantizer->encode(denseQuery);
            centroids = _cluster->getClustersByDist(denseQuery);
        } else {
            centroids = _cluster->getClustersByDist(denseQuery);
            if (_quantizer->isSymDistCalc()) {
                _quantizer->encode(denseQuery);
            }
        }
    } else {
        centroids = _cluster->getClustersByDist(denseQuery);
    }
    res = std::make_unique<VectorSearchContextIVF>(
        std::move(denseQuery), std::move(centroids), request, limit);
    uassert(ErrorCodes::InternalError,
            str::stream() << "Out of memory while creating IVF search context",
            res);
    return res;
}

VectorIndexInterface::SearchResult
VectorIndexIVF::search(
    OperationContext* opCtx,
    VectorIndexInterface::VectorSearchContext& context,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    auto& ivfContext = dynamic_cast<VectorSearchContextIVF&>(context);
    size_t limit = ivfContext.getRuntimeLimit();
    int32_t nprobe = ivfContext.getNProbe();
    int32_t probed = 0;
    // extract mode
    if (context.isExtract()) {
        nprobe = _nList;
    }
    auto firstBatch = ivfContext.getFirstSearchBatch(nprobe, probed);
    std::priority_queue<std::pair<float, RecordId>> res;
    if (!firstBatch.empty()) {
        for (auto centroid : firstBatch) {
            size_t searched = _searchCluster(
                opCtx,
                ivfContext,
                centroid,
                limit,
                res,
                interface
            );
            if (searched == 0) {
                ivfContext.setClusterDone(centroid);
            }
        }
    }
    while (res.size() < limit) {
        auto next = ivfContext.getNextSearch(probed);
        if (!next) {
            break;
        }
        auto centroid = *next;
        size_t searched = _searchCluster(
            opCtx,
            ivfContext,
            centroid,
            limit,
            res,
            interface
        );
        if (searched == 0) {
            ivfContext.setClusterDone(centroid);
        }
    }

    VectorIndexInterface::SearchResult result;
    while (res.size() > 0) {
        auto r = res.top();
        float dist = r.first;
        // normalize distance to score
        result.push({_space->toScore(dist), r.second});
        ivfContext.addFilterSet(r.second);
        res.pop();
    }

    return result;
}

void VectorIndexIVF::doGetKeys(
    OperationContext* opCtx,
    const CollectionPtr& collection,
    SharedBufferFragmentBuilder& pooledBufferBuilder,
    const BSONObj& obj,
    SortedDataIndexAccessMethod::GetKeysContext context,
    KeyStringSet* keys,
    KeyStringSet* multikeyMetadataKeys,
    MultikeyPaths* multikeyPaths,
    boost::optional<RecordId> id
) {
    auto vec = generateDenseVectorFromRecord(obj, true, _cluster->isQuantized());
    if (!vec.isOK()) {
        if (vec.getStatus().code() == ErrorCodes::TypeMismatch) {
            return;
        }
        uassert(
            vec.getStatus().code(),
            str::stream() << "Failed to get vector from BSON object: " << vec.getStatus().reason(),
            false
        );
    }
    auto& data = vec.getValue();
    auto res = _cluster->getNearest(data);
    size_t idx = res.first;
    float dist = res.second;
    if (!_cluster->isQuantized() && _quantizer) {
        _quantizer->encode(data);
    }
    KeyString::PooledBuilder keyString(
        pooledBufferBuilder,
        KeyString::Version::kLatestVersion,
        Ordering::allAscending()
    );
    keyString.appendNumberInt(idx);
    if (id) {
        keyString.appendRecordId(*id);
    } else {
        keyString.appendRecordId(RecordId::minLong());
    }
    // only adding keys requires extra info
    if (context == SortedDataIndexAccessMethod::GetKeysContext::kAddingKeys) {
        keyString.appendExtraInfo(data.getRawData(), data.getDataSize());
        if (opCtx->recoveryUnit()->inUnitOfWork()) {
            // register rollback action
            opCtx->recoveryUnit()->onRollback(
                [this, idx, dist] {
                    _cluster->onDelete(idx, dist);
                    ++_innerVersion;
                }
            );
        }
        _cluster->onInsert(idx, dist);
        ++_innerVersion;
    } else if (context == SortedDataIndexAccessMethod::GetKeysContext::kRemovingKeys) {
        if (opCtx->recoveryUnit()->inUnitOfWork()) {
            // register rollback action
            opCtx->recoveryUnit()->onRollback(
                [this, idx, dist] {
                    _cluster->onInsert(idx, dist);
                    ++_innerVersion;
                }
            );
        }
        _cluster->onDelete(idx, dist);
        ++_innerVersion;
    }
    keys->insert(keyString.release());
    if (MONGO_unlikely(crashDuringRebuildIVF.shouldFail())) {
        invariant(false, "crashDuringRebuildIVF fail point");
    }
}

bool VectorIndexIVF::flushCache(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface,
    bool isMonitorClient,
    size_t batchSize,
    IndexCacheFlushStats& flushStats
) {
    (void)_updateCentroids(opCtx, interface, flushStats);
    return true;
}

StatusWith<VectorIndexInterface::VectorIndexMetadataDigest>
VectorIndexIVF::_loadMetadataImpl(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface,
    std::map<std::string, std::any>& quantizerInfo
) {
    auto engine = opCtx->getServiceContext()->getStorageEngine();
    auto ident = _entry->getIdent();
    auto res = engine->getEngine()->getExtraInfoFromIdentMetadata(opCtx, ident, kVectorIndexField);
    if (!res.isOK()) {
        return res.getStatus();
    }
    auto& ivfAny = res.getValue()[kIVFExtraInfoField];
    if (ivfAny.type() != typeid(std::map<std::string, std::any>)) {
        return Status(ErrorCodes::InternalError,
                      str::stream() << "Invalid type of " << kIVFExtraInfoField);
    }
    auto ivfExtraInfo = std::any_cast<std::map<std::string, std::any>>(ivfAny);
    auto valueRes = getStringFromAnyMap(ivfExtraInfo, kNList);
    if (!valueRes.isOK()) {
        return valueRes.getStatus();
    }
    size_t nlist = std::stoul(valueRes.getValue());

    // quantizer info
    if (res.getValue().count(kQuantizerField) > 0) {
        auto& quantizerAny = res.getValue()[kQuantizerField];
        if (quantizerAny.type() != typeid(std::map<std::string, std::any>)){
            return Status(
                ErrorCodes::InternalError,
                str::stream() << "Invalid type of " << kQuantizerField
            );
        }
        quantizerInfo = std::any_cast<std::map<std::string, std::any>>(quantizerAny);
    }

    _cluster->reset(nlist);
    Status status = _loadCentroids(opCtx, interface);
    if (!status.isOK()) {
        return status;
    }
    LOGV2_INFO(7000070,
               "Finished to load IVF index metadata",
               "index"_attr = _entry->descriptor()->indexName(),
               "nlist"_attr = nlist);
    VectorIndexMetadataDigest digest;
    digest._hasDurability = true;
    return {digest};
}

Status VectorIndexIVF::loadCache(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    return Status::OK();
}

void VectorIndexIVF::_truncateImpl(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    _cluster->reset(_nList);
}

Status VectorIndexIVF::_prepareAsEmptyImpl(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface>& interface,
    const CollectionPtr& collection
) {
    _cluster->shrinkNumClusters(1);
    _cluster->setReady(true);
    LOGV2_INFO(7000093,
               "Prepare IVF index as empty",
               "index"_attr = _entry->descriptor()->indexName());
    return Status::OK();
}

Status VectorIndexIVF::_prepareRebuildImpl(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface,
    const CollectionPtr& collection
) {
    LOGV2_INFO(7000071,
               "Start prepare IVF index rebuild",
               "index"_attr = _entry->descriptor()->indexName());
    // reset cluster
    _cluster->reset(_nList);

    size_t trainSize = 0;
    if (_definition.getIvfOptions() &&
        _definition.getIvfOptions()->getTrainSize() > 0) {
        trainSize = _definition.getIvfOptions()->getTrainSize();
    }
    auto res = vector_index::VectorIndexTrainer::trainCluster(
        *this, collection, *_cluster, trainSize, opCtx);
    if (!res.isOK()) {
        return res.getStatus();
    }
    LOGV2_INFO(7000076,
               "End prepare IVF index rebuild",
               "index"_attr = _entry->descriptor()->indexName());
    return Status::OK();
}

Status VectorIndexIVF::_prepareFromMetadataImpl(
    OperationContext* opCtx,
    const VectorIndexMetadata& metadata
) {
    if (!metadata.getIndexMetadata()) {
        return Status(ErrorCodes::InternalError, "IVF metadata is missing");
    }
    const VectorIndexClusterMetadata& ivfMetadata = metadata.getIndexMetadata().get();
    if (ivfMetadata.getUsage() != VectorIndexClusterUsageEnum::INDEX) {
        return Status(ErrorCodes::InternalError, "Invalid IVF metadata usage");
    }
    if (ivfMetadata.getType() != VectorIndexClusterTypeEnum::IVF) {
        return Status(ErrorCodes::InternalError, "Invalid IVF metadata type");
    }
    size_t nlist = ivfMetadata.getNlist();
    _cluster->reset(nlist);
    return Status::OK();
}

Status VectorIndexIVF::_prepareFromMetadataImpl(
    OperationContext* opCtx,
    const VectorIndexCentroid& centroid,
    vector_index::ClusterInitContext& context
) {
    if (centroid.getType() != VectorIndexClusterTypeEnum::IVF) {
        return {ErrorCodes::InternalError, "Invalid centroid type"};
    }
    int32_t id = centroid.getId();
    if (id < 0 || id >= static_cast<int32_t>(_cluster->getNumClusters())) {
        return {ErrorCodes::InternalError, "Invalid centroid ID"};
    }
    const auto& centroidData = centroid.getVector();
    switch (_cluster->getType()) {
        case vector_index::ScalarType::kFloat:
        {
            if (centroidData.index() != 0) {
                return {ErrorCodes::InternalError, "Invalid centroid data type"};
            }
            const std::vector<double>& data = stdx::get<std::vector<double>>(centroidData);
            if (data.size() != _cluster->getDim()) {
                return {ErrorCodes::InternalError, "Invalid centroid dimension"};
            }
            vector_index::DenseVectorView centroid = _cluster->getCentroid(id);
            for (size_t i = 0; i < _cluster->getDim(); ++i) {
                centroid.setScalarAs(i, static_cast<float>(data[i]));
            }
            break;
        }
        case vector_index::ScalarType::kInt8:
        {
            if (centroidData.index() != 1) {
                return {ErrorCodes::InternalError, "Invalid centroid data type"};
            }
            const std::vector<int32_t>& data = stdx::get<std::vector<int32_t>>(centroidData);
            if (data.size() != _cluster->getDim()) {
                return {ErrorCodes::InternalError, "Invalid centroid dimension"};
            }
            vector_index::DenseVectorView centroid = _cluster->getCentroid(id);
            for (size_t i = 0; i < _cluster->getDim(); ++i) {
                centroid.setScalarAs(i, static_cast<int8_t>(data[i]));
            }
            break;
        }
        default:
            invariant(false, "Unsupported scalar type");
            break;
    }
    ++context.initedCentroids;
    return Status::OK();
}

Status VectorIndexIVF::_prepareFromMetadataImplDone(
    OperationContext* opCtx,
    const VectorIndexMetadata& metadata,
    const vector_index::ClusterInitContext& context
) {
    if (context.initedCentroids != _cluster->getNumClusters()) {
        return Status(ErrorCodes::InternalError, "Invalid number of centroids");
    }
    _cluster->setReady(true);
    return Status::OK();
}

Status VectorIndexIVF::_saveMetadataImpl(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface>& interface,
    const CollectionPtr& collection,
    const std::map<std::string, std::any>& quantizerInfo
) {
    auto res = _saveCentroids(opCtx, interface);
    if (!res.isOK()) {
        return res;
    }
    _saveIndexMetadata(opCtx, quantizerInfo);
    return Status::OK();
}

bool VectorIndexIVF::isCacheEmpty() const {
    return false;
}

void VectorIndexIVF::_getStatsImpl(
    OperationContext* opCtx,
    MutableDocument& res,
    bool diagnostic
) {
    try {
        BSONObjBuilder builder;
        _cluster->dumpStats(builder);
        res["ivfStats"] = Value(builder.obj());
    } catch (std::exception &e) {
        LOGV2_ERROR(7000086,
                    "Failed to get IVF index stats, unexpected error: {exception}",
                    "exception"_attr = e.what());
    }
}

boost::optional<VectorIndexClusterMetadata> VectorIndexIVF::_getIndexMetadataImpl(
    OperationContext* opCtx
) {
    VectorIndexClusterMetadata cluster;
    cluster.setUsage(VectorIndexClusterUsageEnum::INDEX);
    cluster.setType(VectorIndexClusterTypeEnum::IVF);
    cluster.setNlist(_cluster->getNumClusters());
    cluster.setNumDimensions(_cluster->getDim());
    return {cluster};
}

boost::optional<VectorIndexCentroid> VectorIndexIVF::_getIndexCentroidImpl(
    OperationContext* opCtx,
    size_t index
) {
    if (index >= _cluster->getNumClusters()) {
        return boost::none;
    }
    VectorIndexCentroid centroid;
    centroid.setId(static_cast<int>(index));
    centroid.setUsage(VectorIndexClusterUsageEnum::INDEX);
    centroid.setType(VectorIndexClusterTypeEnum::IVF);
    auto vectorRaw = _cluster->getCentroid(index);
    switch (_cluster->getType()) {
        case vector_index::ScalarType::kFloat:
        {
            std::vector<double> v(vectorRaw.getDim());
            for (size_t i = 0; i < vectorRaw.getDim(); ++i) {
                v[i] = static_cast<double>(vectorRaw.getScalarAs<float>(i));
            }
            centroid.setVector(v);
            break;
        }
        case vector_index::ScalarType::kInt8:
        {
            std::vector<int32_t> v(vectorRaw.getDim());
            for (size_t i = 0; i < vectorRaw.getDim(); ++i) {
                v[i] = static_cast<int32_t>(vectorRaw.getScalarAs<int8_t>(i));
            }
            centroid.setVector(v);
            break;
        }
        default:
            invariant(false, "Unsupported scalar type");
            break;
    }
    return {centroid};
}

bool VectorIndexIVF::_validateExtraKeyImpl(
    const KeyString::Value& keyString,
    IndexExtraValidateResult* result,
    bool firstPass
) const {
    auto checkRes = _checkCentroid(keyString);
    if (!checkRes.isOK()) {
        LOGV2_INFO(7000081,
                   "Invalid centroid key string",
                   "index"_attr = _entry->descriptor()->indexName(),
                   "keyString"_attr = keyString.toString(),
                   "status"_attr = checkRes.getStatus());
        return false;
    }
    if (nullptr != checkRes.getValue().second) {
        return true;
    }
    auto validateResult = dynamic_cast<IndexExtraValidateResultIVF*>(result);
    if (validateResult) {
        size_t index = checkRes.getValue().first;
        if (firstPass) {
            validateResult->onInsert(index);
        } else {
            validateResult->onDelete(index);
        }
    }
    return false;
}

void VectorIndexIVF::repairExtraKey(
    OperationContext* opCtx,
    IndexExtraValidateResult* result
) {
    auto validateResult = dynamic_cast<IndexExtraValidateResultIVF*>(result);
    if (!validateResult) {
        return;
    }
    for (size_t i = 0; i < _cluster->getNumClusters(); ++i) {
        _cluster->onRepair(i, validateResult->_stats[i]);
    }
    ++_innerVersion;
    LOGV2_INFO(7000091,
               "Repaired IVF index centroids stats",
               "index"_attr = _entry->descriptor()->indexName());
}

std::unique_ptr<IndexExtraValidateResult>
VectorIndexIVF::createExtraValidateResult() const {
    auto res = std::make_unique<IndexExtraValidateResultIVF>(_cluster->getNumClusters());
    uassert(ErrorCodes::InternalError, "Failed to create extra validate result", res);
    return res;
}

void VectorIndexIVF::_saveIndexMetadata(
    OperationContext* opCtx,
    const std::map<std::string, std::any>& quantizerInfo
) {
    std::map<std::string, std::any> extraInfoMap;
    std::map<std::string, std::any> ivfExtraInfo;
    ivfExtraInfo[kNList] = std::to_string(_cluster->getNumClusters());
    extraInfoMap[kIVFExtraInfoField] = ivfExtraInfo;
    if (!quantizerInfo.empty()) {
        extraInfoMap[kQuantizerField] = quantizerInfo;
    }

    auto engine = opCtx->getServiceContext()->getStorageEngine();
    auto ident = _entry->getIdent();
    engine->getEngine()->alterIdentMetadata(opCtx, ident, _entry->descriptor(), kVectorIndexField, extraInfoMap, false);
}

Status VectorIndexIVF::_saveCentroids(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    WriteUnitOfWork wuow(opCtx);
    WriteContext writeContext(opCtx, interface);
    for (size_t i = 0; i < _cluster->getNumClusters(); ++i) {
        if (MONGO_unlikely(crashDuringSaveIVFCentroids.shouldFail())) {
            invariant(false, "crashDuringSaveIVFCentroids fail point");
        }
        KeyString::PooledBuilder keyString(
            writeContext._pooledBuilder,
            KeyString::Version::kLatestVersion,
            Ordering::allAscending()
        );
        keyString.appendNumberInt(kIndexMetadataBegin + static_cast<int32_t>(i));
        // fake record ID
        keyString.appendRecordId(RecordId(i + 1));
        keyString.appendExtraInfo(
            _cluster->getCentroidRawData(i),
            _cluster->getCentroidSize()
        );
        uint64_t numPoints = _cluster->getStats(i).numPoints.load();
        keyString.appendExtraInfo(&numPoints, sizeof(numPoints));
        Status status = writeContext._bulkBuilder->addKey(keyString.release());
        if (!status.isOK()) {
            return status;
        }
    }
    wuow.commit();
    LOGV2_INFO(7000087,
               "Saved IVF index centroids",
               "index"_attr = _entry->descriptor()->indexName(),
               "nList"_attr = _nList,
               "numClusters"_attr = _cluster->getNumClusters());
    if (MONGO_unlikely(crashAfterPrepareRebuildIVF.shouldFail())) {
        invariant(false, "crashAfterPrepareRebuildIVF fail point");
    }
    return Status::OK();
}

Status VectorIndexIVF::_updateCentroids(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface,
    IndexCacheFlushStats& flushStats
) {
    if (!(_cluster->isReady())) {
        return Status::OK();
    }
    uint64_t savingVersion = _innerVersion.load();
    if (_savedVersion == savingVersion) {
        LOGV2_DEBUG(7000090,
                    2,
                    "Skipped update IVF index centroids stats",
                    "index"_attr = _entry->descriptor()->indexName(),
                    "version"_attr = savingVersion);
        return Status::OK();
    }
    std::unique_lock<std::mutex> lock(_clusterMutex);
    // recheck
    savingVersion = _innerVersion.load();
    if (_savedVersion == savingVersion) {
        LOGV2_DEBUG(7000092,
                    2,
                    "Skipped update IVF index centroids stats",
                    "index"_attr = _entry->descriptor()->indexName(),
                    "version"_attr = savingVersion);
        return Status::OK();
    }
    WriteUnitOfWork wunit(opCtx);
    WriteContext writeContext(opCtx, interface);
    size_t saved = 0;
    for (size_t i = 0; i < _cluster->getNumClusters(); ++i) {
        vector_index::ClusterVersionedStats& stats = _cluster->getStats(i);
        uint32_t saving = stats.version.load();
        if (stats.savedVersion == saving) {
            continue;
        }
        KeyString::PooledBuilder keyString(
            writeContext._pooledBuilder,
            KeyString::Version::kLatestVersion,
            Ordering::allAscending()
        );
        keyString.appendNumberInt(kIndexMetadataBegin + static_cast<int32_t>(i));
        // fake record ID
        keyString.appendRecordId(RecordId(i + 1));
        keyString.appendExtraInfo(
            _cluster->getCentroidRawData(i),
            _cluster->getCentroidSize()
        );
        uint64_t numPoints = stats.numPoints.load();
        keyString.appendExtraInfo(&numPoints, sizeof(numPoints));

        Status status = writeContext._bulkBuilder->updateKey(keyString.release());
        if (!status.isOK()) {
            return status;
        }
        stats.savedVersion = saving;
        ++saved;
        flushStats._flushedCounter.increment();
    }
    wunit.commit();
    LOGV2_DEBUG(7000089,
                2,
                "Updated IVF index centroids stats",
                "index"_attr = _entry->descriptor()->indexName(),
                "version"_attr = savingVersion,
                "savedCentroids"_attr = saved);
    _savedVersion = savingVersion;
    return Status::OK();
}

Status VectorIndexIVF::_loadCentroids(
    OperationContext* opCtx,
    const std::unique_ptr<SortedDataInterface> &interface
) {
    dassert(!(_cluster->isReady()));
    BufBuilder keyBuffer;
    auto cursor = interface->newCursor(opCtx, true);
    cursor->setEndPosition(BSON("" << kIndexMetadataEnd), false);
    // move to first
    auto keyStringVersion = interface->getKeyStringVersion();
    KeyString::Builder firstKeyStringBuilder(
            keyStringVersion,
            BSON("" << kIndexMetadataBegin),
            Ordering::allAscending(),
            KeyString::Discriminator::kExclusiveBefore
    );
    auto firstKeyString = firstKeyStringBuilder.getValueCopy();
    size_t count = 0;
    auto res = cursor->seekForKeyString(firstKeyString);
    while (res) {
        // check prefix and extract index of centroid
        auto checkRes = _checkCentroid(res->keyString);
        if (!checkRes.isOK()) {
            return checkRes.getStatus();
        }
        int32_t index = checkRes.getValue().first;
        const void* extraInfo = checkRes.getValue().second;
        if (nullptr == extraInfo) {
            break;
        }
        _cluster->setCentroidRawData(index, extraInfo);
        uint64_t numPoints = *((const uint64_t*)((const char*)extraInfo + _cluster->getCentroidSize()));
        _cluster->getStats(index).numPoints.store(numPoints);
        ++count;
        res = cursor->nextKeyString();
    }
    if (count != _cluster->getNumClusters()) {
        return Status(
            ErrorCodes::InternalError,
            str::stream() << "Invalid number of centroids " << count
                          << ", expecting " << _cluster->getNumClusters()
        );
    }
    _cluster->setReady(true);
    LOGV2_INFO(7000088,
               "Loaded IVF index centroids",
               "index"_attr = _entry->descriptor()->indexName(),
               "nList"_attr = _nList,
               "numClusters"_attr = _cluster->getNumClusters());
    return Status::OK();
}

StatusWith<VectorIndexIVF::CentroidVector>
VectorIndexIVF::_checkCentroid(const KeyString::Value& keyString) const {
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
    if (index >= 0) {
        return {std::make_pair(index, nullptr)};
    }
    index -= kIndexMetadataBegin;
    if (index >= (int32_t)(_cluster->getNumClusters())) {
        return Status(
            ErrorCodes::InternalError,
            str::stream() << "Invalid index of centroids " << index
                          << ", expecting less than " << _cluster->getNumClusters()
        );
    }
    // get value of centroid
    auto extraInfo = keyString.getExtraInfo();
    if (extraInfo.remaining() != _cluster->getCentroidSize() + sizeof(uint64_t)) {
        return Status(
            ErrorCodes::InternalError,
            str::stream() << "Invalid size of centroid " << extraInfo.remaining()
                          << ", expecting " << (_cluster->getCentroidSize() + sizeof(uint64_t))
        );
    }
    return {std::make_pair(index, extraInfo.pos())};
}

size_t VectorIndexIVF::_searchCluster(
    OperationContext* opCtx,
    VectorSearchContextIVF& context,
    int32_t index,
    size_t limit,
    std::priority_queue<std::pair<float, RecordId>>& res,
    const std::unique_ptr<SortedDataInterface> &interface
) const {
    size_t searched = 0;
    auto cursor = interface->newCursor(opCtx, true);
    cursor->setEndPosition(BSON("" << index + 1), false);
    // move to first
    auto keyStringVersion = interface->getKeyStringVersion();
    KeyString::Builder firstKeyStringBuilder(
        keyStringVersion,
        BSON("" << index),
        Ordering::allAscending(),
        KeyString::Discriminator::kExclusiveBefore
    );
    auto firstKeyString = firstKeyStringBuilder.getValueCopy();
    float lowBound = std::numeric_limits<float>::max();
    BufBuilder keyBuffer;
    auto ks = cursor->seekForKeyString(firstKeyString);
    while (ks) {
        auto& keyString = ks->keyString;
        if (!context.isFiltered(ks->loc)) {
            auto extraInfo = keyString.getExtraInfo();
            float dist = _space->calculateSimilarity(
                context.getQueryVector().getRawData(),
                extraInfo.pos()
            );
            if (dist < lowBound) {
                res.push({dist, ks->loc});
                if (res.size() > limit) {
                    res.pop();
                    lowBound = res.top().first;
                }
            }
            ++searched;
        }
        // move to next
        ks = cursor->nextKeyString();
    }
    return searched;
}

}  // namespace mongo
