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

#pragma once

#include "mongo/base/status.h"
#include "mongo/bson/bsonobj.h"
#include "mongo/db/catalog/index_catalog_entry.h"
#include "mongo/db/index/vector_index/cluster/cluster.h"
#include "mongo/db/index/vector_index/util/vector.h"
#include "mongo/db/index/vector_index/util/vector_slicer.h"
#include "mongo/db/operation_context.h"
#include "mongo/db/record_id.h"

#include <queue>

namespace mongo {

class VectorIndexInterface;

namespace vector_index {

typedef stdx::unordered_set<RecordId, RecordId::Hasher> RecordIdSet;

class TrainRecordView {
public:
    TrainRecordView(
        const RecordId& recordID,
        const vector_index::DenseVector& data
    ) : _recordID(recordID),
        _data(data) {
    }

    TrainRecordView(
        const RecordId& recordID,
        const vector_index::DenseVectorView& data
    ) : _recordID(recordID),
        _data(data) {
    }

    ~TrainRecordView() = default;

    const RecordId& getRecordID() const {
        return _recordID;
    }

    const vector_index::DenseVectorView& getData() const {
        return _data;
    }

protected:
    const RecordId& _recordID;
    vector_index::DenseVectorView _data;
};

class TrainRecord {
public:
    TrainRecord() = default;
    ~TrainRecord() = default;

    TrainRecord(RecordId&& recordId, vector_index::DenseVector&& data)
    : _recordID(std::move(recordId)),
        _data(std::move(data)) {
    }

    TrainRecord(const TrainRecord& other)
    : _recordID(other._recordID),
        _data(other._data) {
    }

    const RecordId& getRecordID() const {
        return _recordID;
    }

    const vector_index::DenseVectorView& getData() const {
        return _data;
    }

    void setRecordID(RecordId&& recordId) {
        _recordID = std::move(recordId);
    }

    void setRecordID(const RecordId& recordId) {
        _recordID = recordId;
    }

    void setData(vector_index::DenseVector&& data) {
        _data = std::move(data);
    }

    void setData(const vector_index::DenseVectorView& data) {
        _data = data;
    }

    TrainRecordView getView() const {
        return TrainRecordView(_recordID, _data);
    }

protected:
    RecordId _recordID;
    vector_index::DenseVector _data;
};

// train context
class TrainContext {
public:
    TrainContext(
        const VectorIndexInterface& interface,
        const CollectionPtr& collection,
        bool quantizeRecord,
        OperationContext* opCtx
    ) : _interface(interface),
        _collection(collection),
        _quantizeRecord(quantizeRecord),
        _opCtx(opCtx) {
    }

    virtual ~TrainContext() = default;

    OperationContext* getOpCtx() {
        return _opCtx;
    }

protected:
    class Cursor {
    public:
        Cursor() = default;
        virtual ~Cursor() = default;

        virtual bool moveNext() = 0;
        virtual TrainRecord&& popCurrent() = 0;
        virtual TrainRecordView getCurrent() = 0;

        boost::optional<TrainRecordView> getNext() {
            if (moveNext()) {
                return {getCurrent()};
            }
            return boost::none;
        }
    };

    class RandomCursor : public Cursor {
    public:
        RandomCursor(size_t sampleSize, size_t fullSize)
        : _sampleSize(sampleSize),
            _fullSize(fullSize),
            _sampled(0) {
        }

        virtual ~RandomCursor() = default;

        virtual bool moveNext() final {
            if (_sampled < _sampleSize) {
                if (_moveNext()) {
                    ++_sampled;
                    return true;
                }
            }
            return false;
        }

        bool isAllSample() const {
            return _fullSize <= _sampleSize;
        }

    protected:
        virtual bool _moveNext() = 0;

    protected:
        size_t _sampleSize;
        size_t _fullSize;
        size_t _sampled;
    };

public:
    virtual std::unique_ptr<Cursor> createCursor() = 0;
    virtual std::unique_ptr<RandomCursor> createRandomCursor(size_t sampleSize) = 0;

    using SampleProcessor = unique_function<bool(const TrainRecordView&)>;
    bool sampleRecords(
        size_t expectedSampleSize,
        SampleProcessor processor
    );

    using SampleCosumer = unique_function<bool(TrainRecord&&)>;
    bool sampleRecords(
        size_t expectedSampleSize,
        SampleCosumer cosumer
    );

protected:
    const VectorIndexInterface& _interface;
    const CollectionPtr& _collection;
    bool _quantizeRecord;
    OperationContext* _opCtx;
};

class FullTrainContext : public TrainContext {
public:
    FullTrainContext(
        const VectorIndexInterface& interface,
        const CollectionPtr& collection,
        bool quantizeRecord,
        OperationContext* opCtx
    ) : TrainContext(interface, collection, quantizeRecord, opCtx) {
    }

    virtual ~FullTrainContext() = default;

    virtual std::unique_ptr<Cursor> createCursor() override;
    virtual std::unique_ptr<RandomCursor> createRandomCursor(size_t sampleSize) override;

protected:
    class FullCursorBase {
    protected:
        FullCursorBase(
            const VectorIndexInterface& interface,
            const CollectionPtr& collection,
            bool quantizeRecord,
            OperationContext* opCtx,
            bool openCursor
        );

        ~FullCursorBase() = default;

    protected:
        const VectorIndexInterface& _interface;
        const CollectionPtr& _collection;
        bool _quantizeRecord;
        OperationContext* _opCtx;
        std::unique_ptr<RecordCursor> _cursor;
        TrainRecord _record;
    };

    class FullCursor : public Cursor, FullCursorBase {
    public:
        FullCursor(
            const VectorIndexInterface& interface,
            const CollectionPtr& collection,
            bool quantizeRecord,
            OperationContext* opCtx
        ) : FullCursorBase(interface, collection, quantizeRecord, opCtx, true) {
        }

        virtual ~FullCursor() = default;

        virtual bool moveNext() override;

        virtual TrainRecord&& popCurrent() override {
            return std::move(_record);
        }

        virtual TrainRecordView getCurrent() override {
            return _record.getView();
        }
    };

    class FullRandomCursor : public RandomCursor, FullCursorBase {
    public:
        FullRandomCursor(
            const VectorIndexInterface& interface,
            const CollectionPtr& collection,
            bool quantizeRecord,
            size_t sampleSize,
            OperationContext* opCtx
        );

        virtual ~FullRandomCursor() = default;

        virtual TrainRecord&& popCurrent() override {
            return std::move(_record);
        }

        virtual TrainRecordView getCurrent() override {
            return _record.getView();
        }

    protected:
        virtual bool _moveNext() override;
        void _fillSamples();

    protected:
        RecordIdSet _seenSet;
        struct CompareByRand {
            constexpr bool operator()(
                std::tuple<double, RecordId, BSONObj> const& a,
                std::tuple<double, RecordId, BSONObj> const& b
            ) const noexcept {
                return std::get<0>(a) < std::get<0>(b);
            }
        };
        typedef std::priority_queue<
            std::tuple<double, RecordId, BSONObj>,
            std::vector<std::tuple<double, RecordId, BSONObj>>,
            CompareByRand
        > SampleQueue;
        SampleQueue _samples;
    };
};

class SampleTrainContext : public TrainContext {
public:
    SampleTrainContext(
        const VectorIndexInterface& interface,
        const CollectionPtr& collection,
        bool quantizeRecord,
        size_t sampleSize,
        OperationContext* opCtx
    );

    virtual ~SampleTrainContext() = default;

    virtual std::unique_ptr<Cursor> createCursor() override;
    virtual std::unique_ptr<RandomCursor> createRandomCursor(size_t sampleSize) override;

protected:
    class SampleCursorBase {
    protected:
        SampleCursorBase(
            const std::vector<TrainRecord>& records,
            OperationContext* opCtx,
            bool openCursor
        ) : _records(records),
            _opCtx(opCtx) {
            if (openCursor) {
                _current = -1;
            }
        }

        ~SampleCursorBase() = default;

    protected:
        int32_t _current = std::numeric_limits<int32_t>::max();
        const std::vector<TrainRecord>& _records;
        OperationContext* _opCtx;
    };

    class SampleCursor : public Cursor, SampleCursorBase {
    public:
        SampleCursor(
            const std::vector<TrainRecord>& records,
            OperationContext* opCtx
        ) : SampleCursorBase(records, opCtx, true) {
        }

        virtual ~SampleCursor() = default;

        virtual bool moveNext() override;

        virtual TrainRecord&& popCurrent() override {
            MONGO_UNIMPLEMENTED
        }

        virtual TrainRecordView getCurrent() override {
            dassert(_current < (int32_t)_records.size());
            return _records[_current].getView();
        }
    };

    class SampleRandomCursor : public RandomCursor, SampleCursorBase {
    public:
        SampleRandomCursor(
            const std::vector<TrainRecord>& records,
            size_t sampleSize,
            OperationContext* opCtx
        );
        ~SampleRandomCursor() = default;

        virtual TrainRecord&& popCurrent() override {
            MONGO_UNIMPLEMENTED
        }

        virtual TrainRecordView getCurrent() override {
            dassert(_current < (int32_t)_records.size());
            return _records[_current].getView();
        }

    protected:
        virtual bool _moveNext() override;

    protected:
        typedef std::priority_queue<std::pair<double, size_t>> SampleQueue;
        SampleQueue _samples;
    };

protected:
    std::vector<TrainRecord> _records;
};

class VectorIndexTrainer {
public:
    static StatusWith<size_t> trainCluster(
        const VectorIndexInterface& interface,
        const CollectionPtr& collection,
        Cluster& cluster,
        size_t trainSize,
        OperationContext* opCtx
    );

    static StatusWith<size_t> trainClusters(
        const VectorIndexInterface& interface,
        const CollectionPtr& collection,
        size_t nList,
        std::vector<std::unique_ptr<Cluster>>& clusters,
        VectorSlicer& slicer,
        size_t trainSize,
        OperationContext* opCtx
    );

    static std::unique_ptr<TrainContext> createTrainContext(
        const VectorIndexInterface& interface,
        const CollectionPtr& collection,
        bool quantizeRecord,
        size_t trainSize,
        OperationContext* opCtx
    );

    static std::unique_ptr<TrainContext> createTempTrainContext(
        const VectorIndexInterface& interface,
        const CollectionPtr& collection,
        size_t dimensions,
        ScalarType scalarType,
        bool quantizeRecord,
        size_t trainSize,
        OperationContext* opCtx
    );
};

}  // namespace vector_index
}  // namespace mongo
