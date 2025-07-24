/**
 *    Copyright (C) 2024-present SequoiaDB Ltd.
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

#define MONGO_LOGV2_DEFAULT_COMPONENT ::mongo::logv2::LogComponent::kVectorIndex

#include "mongo/db/index/vector_index/vector_index_trainer.h"

#include "mongo/db/catalog/collection.h"
#include "mongo/db/index/vector_index_gen.h"
#include "mongo/db/index/vector_index/cluster/cluster_kmeans_trainer.h"
#include "mongo/db/index/vector_index/cluster/sliced_cluster_kmeans_trainer.h"
#include "mongo/db/index/vector_index/space/space.h"
#include "mongo/db/index/vector_index_interface.h"
#include "mongo/db/sorter/sorter.h"
#include "mongo/logv2/log.h"

#include <algorithm>
#include <random>

namespace mongo {
namespace {

std::string nextFileName() {
    static AtomicWord<unsigned> vectorIndexTrainFileCounter;
    return "vector-index-train." +
        std::to_string(vectorIndexTrainFileCounter.fetchAndAdd(1));
}

}
}

#include "mongo/db/sorter/sorter.cpp"

namespace mongo {
namespace vector_index {

namespace {
    static const int kMaxBatchSize = 1000;
}

bool TrainContext::sampleRecords(
    size_t expectedSampleSize,
    TrainContext::SampleProcessor processor
) {
    auto cursor = createRandomCursor(expectedSampleSize);
    uassert(ErrorCodes::InternalError, "Failed to create random cursor", cursor);
    while (auto res = cursor->getNext()) {
        if (!processor(res.get())) {
            break;
        }
    }
    return cursor->isAllSample();
}

bool TrainContext::sampleRecords(
    size_t expectedSampleSize,
    TrainContext::SampleCosumer cosumer
) {
    auto cursor = createRandomCursor(expectedSampleSize);
    uassert(ErrorCodes::InternalError, "Failed to create random cursor", cursor);
    while (cursor->moveNext()) {
        if (!cosumer(cursor->popCurrent())) {
            break;
        }
    }
    return cursor->isAllSample();
}

std::unique_ptr<TrainContext::Cursor>
FullTrainContext::createCursor() {
    auto res = std::make_unique<FullCursor>(
        _interface, _collection, _quantizeRecord, _opCtx);
    uassert(ErrorCodes::InternalError, "Failed to create cursor", res);
    return res;
}

std::unique_ptr<TrainContext::RandomCursor>
FullTrainContext::createRandomCursor(
    size_t sampleSize
) {
    auto res = std::make_unique<FullRandomCursor>(
        _interface, _collection, _quantizeRecord, sampleSize, _opCtx);
    uassert(ErrorCodes::InternalError, "Failed to create random cursor", res);
    return res;
}

FullTrainContext::FullCursorBase::FullCursorBase(
    const VectorIndexInterface& interface,
    const CollectionPtr& collection,
    bool quantizeRecord,
    OperationContext* opCtx,
    bool openCursor
) : _interface(interface),
    _collection(collection),
    _quantizeRecord(quantizeRecord),
    _opCtx(opCtx) {
    if (openCursor) {
        _cursor = collection->getCursor(opCtx);
        uassert(ErrorCodes::InternalError, "Failed to create cursor", _cursor);
    }
}

bool FullTrainContext::FullCursor::moveNext() {
    while (auto record = _cursor->next()) {
        auto vec = _interface.generateDenseVectorFromRecord(
            record->data.toBson(), true, _quantizeRecord);
        if (!vec.isOK()) {
            if (vec.getStatus().code() != ErrorCodes::TypeMismatch) {
                uassert(vec.getStatus().code(), vec.getStatus().reason(), false);
            }
            continue;
        }
        _record.setRecordID(std::move(record->id));
        _record.setData(std::move(vec.getValue()));
        return true;
    }
    return false;
}

FullTrainContext::FullRandomCursor::FullRandomCursor(
    const VectorIndexInterface& interface,
    const CollectionPtr& collection,
    bool quantizeRecord,
    size_t sampleSize,
    OperationContext* opCtx
) : RandomCursor(sampleSize, (size_t)(collection->getRecordStore()->numRecords(opCtx))),
    FullCursorBase(interface, collection, quantizeRecord, opCtx, false) {
    static const double kMaxSampleRatioForRandCursor = 0.05;
    static const long long kMinSampleRecords = 100;
    if (_sampleSize <= _fullSize * kMaxSampleRatioForRandCursor &&
        _fullSize > kMinSampleRecords) {
        _cursor = collection->getRecordStore()->getRandomCursor(opCtx);
    } else {
        _fillSamples();
    }
}

bool FullTrainContext::FullRandomCursor::_moveNext() {
    // try get from cursor
    if (_cursor) {
        static const int kRetry = 100;
        int tryCount = 0;
        while (auto record = _cursor->next()) {
            // check seen
            if (_seenSet.insert(record->id).second == false) {
                ++tryCount;
                if (tryCount >= kRetry) {
                    _fillSamples();
                    _cursor.release();
                    break;
                }
                continue;
            }
            tryCount = 0;
            auto vec = _interface.generateDenseVectorFromRecord(
                record->data.toBson(), true, _quantizeRecord);
            if (!vec.isOK()) {
                if (vec.getStatus().code() != ErrorCodes::TypeMismatch) {
                    uassert(vec.getStatus().code(), vec.getStatus().reason(), false);
                }
                continue;
            }
            _record.setRecordID(std::move(record->id));
            _record.setData(std::move(vec.getValue()));
            return true;
        }
    }
    // try get from samples
    if (!_samples.empty()) {
        const auto& sample = _samples.top();
        auto vec = _interface.generateDenseVectorFromRecord(
            std::get<2>(sample), true, _quantizeRecord);
        if (!vec.isOK()) {
            dassert(vec.getStatus().code() != ErrorCodes::TypeMismatch);
            uassert(vec.getStatus().code(), vec.getStatus().reason(), false);
        }
        _record.setRecordID(std::get<1>(sample));
        _record.setData(std::move(vec.getValue()));
        _samples.pop();
        return true;
    }
    return false;
}

void FullTrainContext::FullRandomCursor::_fillSamples() {
    PseudoRandom& prng = _opCtx->getClient()->getPrng();
    size_t sampleSize = _sampleSize - _sampled;
    auto cursor = _collection->getCursor(_opCtx);
    while (auto record = cursor->next()) {
        if (_seenSet.insert(record->id).second == false) {
            continue;
        }
        BSONObj data = record->data.toBson();
        auto res = _interface.checkVector(data);
        if (!res.isOK()) {
            if (res.code() != ErrorCodes::TypeMismatch) {
                uassert(res.code(), res.reason(), false);
            }
            continue;
        }
        double rand = prng.nextCanonicalDouble();
        if (_samples.size() < sampleSize) {
            _samples.push({rand, record->id, data.getOwned()});
        } else if (rand > std::get<0>(_samples.top())) {
            _samples.pop();
            _samples.push({rand, record->id, data.getOwned()});
        }
    }
}

SampleTrainContext::SampleTrainContext(
    const VectorIndexInterface& interface,
    const CollectionPtr& collection,
    bool quantizeRecord,
    size_t sampleSize,
    OperationContext* opCtx
) : TrainContext(interface, collection, quantizeRecord, opCtx) {
    FullTrainContext tx(_interface, _collection, quantizeRecord, _opCtx);
    tx.sampleRecords(
        sampleSize,
        [&](TrainRecord&& record) {
            if (_records.size() < sampleSize) {
                _records.push_back(std::move(record));
                return true;
            }
            return false;
        }
    );
    LOGV2_INFO(7000079,
               "Sampled records for train context",
               "index"_attr = interface.getDescriptor()->indexName(),
               "sampleSize"_attr = _records.size());
}

std::unique_ptr<TrainContext::Cursor>
SampleTrainContext::createCursor() {
    auto res = std::make_unique<SampleCursor>(_records, _opCtx);
    uassert(ErrorCodes::InternalError, "Failed to create cursor", res);
    return res;
}

std::unique_ptr<TrainContext::RandomCursor>
SampleTrainContext::createRandomCursor(
    size_t sampleSize
) {
    auto res = std::make_unique<SampleRandomCursor>(_records, sampleSize, _opCtx);
    uassert(ErrorCodes::InternalError, "Failed to create random cursor", res);
    return res;
}

bool SampleTrainContext::SampleCursor::moveNext() {
    if (_current < (int32_t)_records.size() - 1) {
        ++_current;
        return true;
    }
    return false;
}

SampleTrainContext::SampleRandomCursor::SampleRandomCursor(
    const std::vector<TrainRecord>& records,
    size_t sampleSize,
    OperationContext* opCtx
) : RandomCursor(sampleSize, records.size()),
    SampleCursorBase(records, opCtx, false) {
    if (_fullSize <= _sampleSize) {
        _current = -1;
    } else {
        PseudoRandom& prng = _opCtx->getClient()->getPrng();
        for (size_t i = 0; i < _fullSize; ++i) {
            double rand = prng.nextCanonicalDouble();
            if (_samples.size() < _sampleSize) {
                _samples.push({rand, i});
            } else if (rand > std::get<0>(_samples.top())) {
                _samples.pop();
                _samples.push({rand, i});
            }
        }
    }
}

bool SampleTrainContext::SampleRandomCursor::_moveNext() {
    if (_fullSize < _sampleSize) {
        if (_current < (int32_t)_records.size() - 1) {
            ++_current;
            return true;
        }
    } else {
        if (!_samples.empty()) {
            _current = _samples.top().second;
            _samples.pop();
            return true;
        }
    }
    return false;
}

namespace {

class FakeKey {
public:
    struct SorterDeserializeSettings {};

    void serializeForSorter(BufBuilder& buf) const {
    }

    void serializeForSorterWithExtraInfo(BufBuilder& buf) const {
        return serializeForSorter(buf);
    }

    static FakeKey deserializeForSorter(BufReader&, const SorterDeserializeSettings&) {
        return FakeKey();
    }
};

class TempDataSource : public Sorter<FakeKey, vector_index::DenseVectorView> {
public:
    TempDataSource(
        StringData dbName,
        size_t dim,
        ScalarType scalarType,
        size_t maxMemoryUsageBytes
    );

    virtual ~TempDataSource() = default;

    virtual void add(
        const FakeKey& key,
        const vector_index::DenseVectorView& val
    ) override;

    virtual Iterator* done() override;

protected:
    virtual void spill() override;
    void _shuffle();

     static SortOptions _makeOptions(
        size_t maxMemoryUsageBytes,
        StringData dbName
    ) {
        return SortOptions()
            .TempDir(storageGlobalParams.dbpath + "/_tmp")
            .ExtSortAllowed(true)
            .MaxMemoryUsageBytes(maxMemoryUsageBytes)
            .DBName(dbName.toString());
    }

    class InMemIterator : public Iterator {
    public:
        InMemIterator(std::vector<vector_index::DenseVector>& inMemData);
        virtual ~InMemIterator() = default;

        virtual bool more() override;
        virtual std::pair<FakeKey, vector_index::DenseVectorView> next() override;
        virtual const std::pair<FakeKey, vector_index::DenseVectorView>& current() override;
        virtual void shuffle() override;
        virtual void openSource() override;
        virtual void closeSource() override;

    protected:
        size_t _current = 0;
        std::pair<FakeKey, vector_index::DenseVectorView> _currentData;
        std::vector<vector_index::DenseVector>& _inMemData;
    };

    class FileIterator : public sorter::FileIterator<FakeKey, vector_index::DenseVectorView> {
    public:
        FileIterator(sorter::FileIterator<FakeKey, vector_index::DenseVectorView>& other);
        virtual ~FileIterator() = default;

        virtual void openSource() override;
    };

    class MergeIterator : public Iterator {
    public:
        MergeIterator(std::vector<std::shared_ptr<Iterator>>& iters);
        virtual ~MergeIterator() = default;

        virtual bool more() override;
        virtual std::pair<FakeKey, vector_index::DenseVectorView> next() override;
        virtual const std::pair<FakeKey, vector_index::DenseVectorView>& current() override;
        virtual void shuffle() override;
        virtual void openSource() override;
        virtual void closeSource() override;

    protected:
        size_t _current;
        std::vector<std::shared_ptr<Iterator>>& _iters;
    };

protected:
    typedef std::pair<
        typename FakeKey::SorterDeserializeSettings,
        typename vector_index::DenseVectorView::SorterDeserializeSettings
    > Settings;

    size_t _inMemUsed = 0;
    std::vector<vector_index::DenseVector> _inMemData;
    Settings _settings;
};

TempDataSource::TempDataSource(
    StringData dbName,
    size_t dim,
    ScalarType scalarType,
    size_t maxMemoryUsageBytes
) : Sorter<FakeKey, vector_index::DenseVectorView>(
    _makeOptions(maxMemoryUsageBytes, dbName)
) {
    _settings.second._dim = dim;
    _settings.second._type = scalarType;
}

void TempDataSource::add(const FakeKey& key, const vector_index::DenseVectorView& val) {
    _inMemData.emplace_back(val);
    _inMemUsed += val.getDataSize();
    if (_inMemUsed > _opts.maxMemoryUsageBytes) {
        spill();
    }
}

TempDataSource::Iterator* TempDataSource::done() {
    if (_iters.empty()) {
        if (_inMemData.empty()) {
            return nullptr;
        }
        _shuffle();
        Iterator* iter = new InMemIterator(_inMemData);
        uassert(ErrorCodes::InternalError, "Failed to allocate iterator", iter);
        return iter;
    }
    spill();
    if (_iters.empty()) {
        return nullptr;
    }
    Iterator* iter = new MergeIterator(_iters);
    uassert(ErrorCodes::InternalError, "Failed to allocate iterator", iter);
    return iter;
}

void TempDataSource::spill() {
    if (_inMemData.empty()) {
        return;
    }
    _shuffle();

    SortedFileWriter<FakeKey, vector_index::DenseVectorView> writer(
        _opts, _file, _settings
    );
    while (!_inMemData.empty()) {
        const auto& data = _inMemData.back();
        writer.addAlreadySorted(FakeKey(), vector_index::DenseVectorView(data));
        _inMemData.pop_back();
    }

    Iterator* iteratorPtr = writer.done();
    sorter::FileIterator<FakeKey, vector_index::DenseVectorView>* fileIterator =
        dynamic_cast<sorter::FileIterator<FakeKey, vector_index::DenseVectorView>*>(iteratorPtr);
    uassert(ErrorCodes::InternalError, "Failed to allocate file iterator", iteratorPtr);
    Iterator *iter = new FileIterator(*fileIterator);
    delete fileIterator;
    uassert(ErrorCodes::InternalError, "Failed to allocate iterator", iter);
    _iters.push_back(std::shared_ptr<Iterator>(iter));
    _inMemUsed = 0;
}

void TempDataSource::_shuffle() {
    auto rng = std::default_random_engine{};
    std::shuffle(_inMemData.begin(), _inMemData.end(), rng);
}

TempDataSource::InMemIterator::InMemIterator(
    std::vector<vector_index::DenseVector>& inMemData
) : _current(0),
    _inMemData(inMemData) {
}

bool TempDataSource::InMemIterator::more() {
    return _current < _inMemData.size();
}

std::pair<FakeKey, vector_index::DenseVectorView>
TempDataSource::InMemIterator::next() {
    _currentData.second = _inMemData.at(_current);
    ++_current;
    return _currentData;
}

const std::pair<FakeKey, vector_index::DenseVectorView>&
TempDataSource::InMemIterator::current() {
    return _currentData;
}

void TempDataSource::InMemIterator::shuffle() {
    if (_current == 0 && !_inMemData.empty()) {
        auto rng = std::default_random_engine{};
        std::shuffle(_inMemData.begin(), _inMemData.end(), rng);
    }
}

void TempDataSource::InMemIterator::openSource() {
    _current = 0;
}

void TempDataSource::InMemIterator::closeSource() {
    _current = _inMemData.size();
}

TempDataSource::FileIterator::FileIterator(
    sorter::FileIterator<FakeKey, vector_index::DenseVectorView>& other
) : sorter::FileIterator<FakeKey, vector_index::DenseVectorView>(
    other.getFile(),
    other.getFileStartOffset(),
    other.getFileEndOffset(),
    other.getSettings(),
    other.getDBName(),
    other.getChecksum()
) {
}

void TempDataSource::FileIterator::openSource() {
    _bufferReader.reset();
    _fileCurrentOffset = _fileStartOffset;
    _done = false;
    _afterReadChecksum = 0;
}

TempDataSource::MergeIterator::MergeIterator(
    std::vector<std::shared_ptr<Iterator>>& iters
) : _current(0),
    _iters(iters) {
}

bool TempDataSource::MergeIterator::more() {
    return _current < _iters.size();
}

std::pair<FakeKey, vector_index::DenseVectorView>
TempDataSource::MergeIterator::next() {
    auto& iter = _iters.at(_current);
    auto res = iter->next();
    if (!iter->more()) {
        ++ _current;
    }
    return res;
}

const std::pair<FakeKey, vector_index::DenseVectorView>&
TempDataSource::MergeIterator::current() {
    return _iters.at(_current)->current();
}

void TempDataSource::MergeIterator::shuffle() {
    if (_current < _iters.size() && !_iters.empty()) {
        auto iter = _iters.begin();
        while (!(*iter)->more() && iter != _iters.end()) {
            ++iter;
        }
        if (iter != _iters.end()) {
            auto rng = std::default_random_engine{};
            std::shuffle(iter, _iters.end(), rng);
        }
    }
}

void TempDataSource::MergeIterator::openSource() {
    for (auto& iter : _iters) {
        iter->openSource();
    }
    _current = 0;
}

void TempDataSource::MergeIterator::closeSource() {
    for (auto& iter : _iters) {
        iter->closeSource();
    }
    _current = _iters.size();
}

class TempTrainContext : public TrainContext {
public:
    TempTrainContext(
        const VectorIndexInterface& interface,
        const CollectionPtr& collection,
        size_t dimensions,
        ScalarType scalarType,
        bool quantizeRecord,
        size_t trainSize,
        OperationContext* opCtx
    );

    virtual ~TempTrainContext() = default;

    virtual std::unique_ptr<Cursor> createCursor() override;

    virtual std::unique_ptr<RandomCursor> createRandomCursor(size_t sampleSize) override;

protected:
    class TempCursorBase {
    public:
        TempCursorBase(
            std::unique_ptr<TempDataSource::Iterator>& iter
        ) : _iter(iter.get()) {
            if (_iter) {
                _iter->openSource();
            }
        }

        ~TempCursorBase() {
            if (_iter) {
                _iter->closeSource();
            }
        }

    protected:
        bool _hasMoved = false;
        TempDataSource::Iterator* _iter;
    };

    class TempCursor : public Cursor, TempCursorBase {
    public:
        TempCursor(
            std::unique_ptr<TempDataSource::Iterator>& iter
        ) : TempCursorBase(iter) {
        }

        virtual ~TempCursor() = default;

        virtual bool moveNext() override {
            return _iter && _iter->more();
        }

        virtual TrainRecord&& popCurrent() override {
            MONGO_UNIMPLEMENTED
        }

        virtual TrainRecordView getCurrent() override {
            if (_iter) {
                auto next = _iter->next();
                return TrainRecordView(RecordId(), next.second);
            }
            return TrainRecordView(RecordId(), DenseVectorView());
        }
    };

    class TempRandomCursor : public RandomCursor, TempCursorBase {
    public:
        TempRandomCursor(
            std::unique_ptr<TempDataSource::Iterator>& iter,
            size_t sampleSize,
            size_t fullSize
        ) : RandomCursor(sampleSize, fullSize),
            TempCursorBase(iter) {
        }

        virtual ~TempRandomCursor() = default;

        virtual TrainRecord&& popCurrent() override {
            MONGO_UNIMPLEMENTED
        }

        virtual TrainRecordView getCurrent() override {
            if (_iter) {
                _iter->shuffle();
                auto next = _iter->next();
                return TrainRecordView(RecordId(), next.second);
            }
            return TrainRecordView(RecordId(), DenseVectorView());
        }

    protected:
        virtual bool _moveNext() override {
            return _iter && _iter->more();
        }
    };

protected:
    size_t _count = 0;
    std::unique_ptr<TempDataSource> _container;
    std::unique_ptr<TempDataSource::Iterator> _iterator;
};

TempTrainContext::TempTrainContext(
    const VectorIndexInterface& interface,
    const CollectionPtr& collection,
    size_t dimensions,
    ScalarType scalarType,
    bool quantizeRecord,
    size_t trainSize,
    OperationContext* opCtx
) : TrainContext(interface, collection, quantizeRecord, opCtx) {
    _container = std::make_unique<TempDataSource>(
        collection->ns().db(),
        dimensions,
        scalarType,
        (size_t)(gVectorIndexTrainCacheMB.load()) * 1024 * 1024
    );
    uassert(ErrorCodes::InternalError, "Failed to create temp data container", _container);
    auto tx = VectorIndexTrainer::createTrainContext(
        interface,
        collection,
        quantizeRecord,
        trainSize,
        opCtx
    );
    size_t count = 0;
    auto cur = tx->createCursor();
    while (auto record = cur->getNext()) {
        // check interrupt
        ++count;
        ++_count;
        if (count % kMaxBatchSize == 0) {
            opCtx->checkForInterrupt();
            count = 0;
        }
        _container->add(FakeKey(), record->getData());
    }
    _iterator.reset(_container->done());
}

std::unique_ptr<TrainContext::Cursor> TempTrainContext::createCursor() {
    auto res = std::make_unique<TempCursor>(_iterator);
    uassert(ErrorCodes::InternalError, "Failed to create cursor", res);
    return res;
}

std::unique_ptr<TrainContext::RandomCursor> TempTrainContext::createRandomCursor(
    size_t sampleSize
) {
    auto res = std::make_unique<TempRandomCursor>(_iterator, sampleSize, _count);
    uassert(ErrorCodes::InternalError, "Failed to create random cursor", res);
    return res;
}

}

StatusWith<size_t> VectorIndexTrainer::trainCluster(
    const VectorIndexInterface& interface,
    const CollectionPtr& collection,
    Cluster& cluster,
    size_t trainSize,
    OperationContext* opCtx
) {
    dassert(!cluster.isReady());
    size_t nList = cluster.getNumClusters();
    if (trainSize > 0 && trainSize < nList) {
        trainSize = nList;
    }
    std::unique_ptr<TrainContext> tx = createTempTrainContext(
        interface,
        collection,
        cluster.getDim(),
        cluster.getType(),
        cluster.isQuantized(),
        trainSize,
        opCtx
    );
    dassert(tx);
    LOGV2_INFO(7000077,
               "Start train cluster",
               "index"_attr = interface.getDescriptor()->indexName(),
               "nList"_attr = nList,
               "trainSize"_attr = trainSize);

    // choose centroids
    size_t choosed = 0;
    bool isAllSampled = tx->sampleRecords(
        nList,
        [&](const vector_index::TrainRecordView& record) {
            if (choosed < nList) {
                cluster.setCentroid(choosed++, record.getData());
                return true;
            }
            return false;
        }
    );
    bool noNeedTrain = false;
    if (choosed == 0) {
        cluster.shrinkNumClusters(1);
        choosed = 1;
        noNeedTrain = true;
    } else if (choosed < nList) {
        cluster.shrinkNumClusters(choosed);
        noNeedTrain = true;
    } else if (isAllSampled) {
        noNeedTrain = true;
    }

    if (noNeedTrain) {
        cluster.setReady(true);
        LOGV2_INFO(7000075,
                   "End choose cluster centroids, no enough data to train centroids",
                   "index"_attr = interface.getDescriptor()->indexName(),
                   "nList"_attr = nList,
                   "choosed"_attr = choosed);
        return {choosed};
    }
    LOGV2_INFO(7000080,
               "End choose cluster centroids",
               "index"_attr = interface.getDescriptor()->indexName(),
               "nList"_attr = nList);

    // train centroids
    LOGV2_INFO(7000072,
               "Start training cluster centroids",
               "index"_attr = interface.getDescriptor()->indexName());
    ClusterKMeansTrainerOptions options;
    options._maxBatchSize = kMaxBatchSize;
    options._maxThreads = gVectorIndexBuildThreadCount.load();
    options._maxLoop = gInternalVectorTrainMaxLoop.load();
    options._name = "TrainCluster-" + interface.getDescriptor()->indexName();
    ClusterKMeansTrainer trainer(cluster, options);
    trainer.trainLoop(tx, options);
    cluster.setReady(true);
    LOGV2_INFO(7000074,
               "End training cluster",
               "index"_attr = interface.getDescriptor()->indexName());
    return {choosed};
}

StatusWith<size_t> VectorIndexTrainer::trainClusters(
    const VectorIndexInterface& interface,
    const CollectionPtr& collection,
    size_t nList,
    std::vector<std::unique_ptr<Cluster>>& clusters,
    VectorSlicer& slicer,
    size_t trainSize,
    OperationContext* opCtx
) {
    dassert(clusters.size() > 0);
    if (MONGO_unlikely(kDebugBuild)) {
        for (const auto& cluster : clusters) {
            dassert(!cluster->isReady());
            dassert(cluster->getNumClusters() == nList);
        }
    }
    if (trainSize > 0 && trainSize < nList) {
        trainSize = nList;
    }
    std::unique_ptr<TrainContext> tx = createTempTrainContext(
        interface,
        collection,
        slicer.getDim(),
        ScalarType::kFloat,
        false,
        trainSize,
        opCtx
    );
    dassert(tx);
    LOGV2_INFO(7000094,
               "Start train sliced clusters",
               "index"_attr = interface.getDescriptor()->indexName(),
               "nList"_attr = nList,
               "clusters"_attr = clusters.size(),
               "trainSize"_attr = trainSize);

    // choose centroids
    size_t choosed = 0;
    bool isAllSampled = tx->sampleRecords(
        nList,
        [&](const vector_index::TrainRecordView& record) {
            if (choosed < nList) {
                for (size_t i = 0; i < clusters.size(); ++i) {
                    auto subVec = slicer.getSlice(i, record.getData());
                    clusters[i]->setCentroid(choosed, subVec);
                }
                ++choosed;
                return true;
            }
            return false;
        }
    );
    bool noNeedTrain = false;
    if (choosed == 0) {
        for (auto& clusterPtr : clusters) {
            clusterPtr->shrinkNumClusters(1);
        }
        choosed = 1;
        noNeedTrain = true;
    } else if (choosed < nList) {
        for (auto& clusterPtr : clusters) {
            clusterPtr->shrinkNumClusters(choosed);
        }
        noNeedTrain = true;
    } else if (isAllSampled) {
        noNeedTrain = true;
    }

    if (noNeedTrain) {
        for (auto& clusterPtr : clusters) {
            clusterPtr->setReady(true);
        }
        LOGV2_INFO(7000095,
                   "End choose sliced cluster centroids, no enough data to train centroids",
                   "index"_attr = interface.getDescriptor()->indexName(),
                   "nList"_attr = nList,
                   "clusters"_attr = clusters.size(),
                   "choosed"_attr = choosed);
        return {choosed};
    }
    LOGV2_INFO(7000096,
               "End choose sliced cluster centroids",
               "index"_attr = interface.getDescriptor()->indexName(),
               "nList"_attr = nList,
               "clusters"_attr = clusters.size());

    // train centroids
    LOGV2_INFO(7000097,
               "Start training sliced clusters centroids",
               "index"_attr = interface.getDescriptor()->indexName(),
               "clusters"_attr = clusters.size());
    ClusterKMeansTrainerOptions options;
    options._maxBatchSize = kMaxBatchSize;
    options._maxThreads = gVectorIndexBuildThreadCount.load();
    options._maxLoop = gInternalVectorTrainMaxLoop.load();
    options._name = "TrainSlicedClusters-" + interface.getDescriptor()->indexName();
    SlicedClusterKMeansTrainer trainer(
        clusters,
        slicer,
        choosed,
        slicer.getDim(),
        options
    );
    trainer.trainLoop(tx, options);
    LOGV2_INFO(7000099,
               "End training sliced clusters",
               "index"_attr = interface.getDescriptor()->indexName(),
               "clusters"_attr = clusters.size());
    return {choosed};
}

std::unique_ptr<TrainContext> VectorIndexTrainer::createTrainContext(
    const VectorIndexInterface& interface,
    const CollectionPtr& collection,
    bool quantizeRecord,
    size_t trainSize,
    OperationContext* opCtx
) {
    std::unique_ptr<TrainContext> res;
    if (trainSize == 0) {
        res = std::make_unique<FullTrainContext>(
            interface, collection, quantizeRecord, opCtx);
    } else {
        res = std::make_unique<SampleTrainContext>(
            interface, collection, quantizeRecord, trainSize, opCtx);
    }
    uassert(ErrorCodes::InternalError, "Failed to create train context", res);
    return res;
}

std::unique_ptr<TrainContext> VectorIndexTrainer::createTempTrainContext(
    const VectorIndexInterface& interface,
    const CollectionPtr& collection,
    size_t dimensions,
    ScalarType scalarType,
    bool quantizeRecord,
    size_t trainSize,
    OperationContext* opCtx
) {
    std::unique_ptr<TrainContext> res;
    res = std::make_unique<TempTrainContext>(
        interface,
        collection,
        dimensions,
        scalarType,
        quantizeRecord,
        trainSize,
        opCtx
    );
    uassert(ErrorCodes::InternalError, "Failed to create train context", res);
    return res;
}

}  // namespace vector_index
}  // namespace mongo
