/**
 *    Copyright (C) 2018-present MongoDB, Inc.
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

#include <any>
#include <boost/optional/optional.hpp>
#include <memory>

#include "mongo/base/status.h"
#include "mongo/bson/bsonobj.h"
#include "mongo/db/catalog/index_catalog_entry.h"
#include "mongo/db/create_indexes_gen.h"
#include "mongo/db/index/index_access_method.h"
#include "mongo/db/index/index_descriptor.h"
#include "mongo/db/index/multikey_paths.h"
#include "mongo/db/index/vector_index/quantizer/quantizer_interface.h"
#include "mongo/db/index/vector_index/space/space_interface.h"
#include "mongo/db/index/vector_index/util/normalizer.h"
#include "mongo/db/operation_context.h"
#include "mongo/db/query/vector_search/document_source_vector_search_gen.h"
#include "mongo/db/record_id.h"
#include "mongo/db/storage/key_string.h"

namespace mongo {

extern vector_index::VectorHardwareSupport gExpectedVectorHardwareSupport;

class VectorIndexInterface {
public:
    typedef std::priority_queue<std::pair<double, RecordId>> SearchResult;
    typedef stdx::unordered_set<RecordId, RecordId::Hasher> RecordIdSet;

    class VectorSearchContextBase {
    public:
        VectorSearchContextBase(
            vector_index::Vector &&query,
            const VectorSearchSpec& request,
            long long limit
        )
        : _query(std::move(query)),
          _request(request),
          _limit(limit) {
        }

        virtual ~VectorSearchContextBase() = default;

        const VectorSearchSpec& getRequest() const { return _request; }

        const vector_index::Vector& getQueryVector() const {
            return _query;
        }

        vector_index::VectorView getQueryVectorView() const {
            return vector_index::VectorView(_query);
        }

        bool needFetch() const { return _fetched < _limit; }
        void markFetched(long long fetched) { _fetched += fetched; }
        void markFiltered(long long filtered) { _filtered += filtered; }

        long long getRemaining() const { return _limit - _fetched; }
        long long getLimit() const { return _limit; }
        long long getFetched() const { return _fetched; }
        long long getFiltered() const { return _filtered; }
        long long getRuntimeLimit() const {
            long long remaining = getRemaining();
            if (remaining < _limit) {
                return remaining;
            }
            return _limit;
        }

        bool isExtract() const {
            return _request.getBruteForce() || _request.getExact();
        }

    protected:
        vector_index::Vector _query;
        const VectorSearchSpec& _request;
        long long _limit = 0;
        long long _fetched = 0;
        long long _filtered = 0;
    };

    typedef class VectorSearchContextBase VectorSearchContext;

public:
    VectorIndexInterface(const IndexCatalogEntry* entry,
                         const VectorSearchDefinition& definition);
    virtual ~VectorIndexInterface() = default;

    virtual Status insert(
        OperationContext* opCtx,
        const CollectionPtr& collection,
        const vector_index::Vector& vec,
        const RecordId& loc,
        const InsertDeleteOptions& options
    ) = 0;
    virtual Status insertForRebuild(
        OperationContext* opCtx,
        const vector_index::Vector &vec,
        const RecordId& loc,
        bool replaceOnDuplicated
    ) = 0;
    virtual Status optimizeForRebuild(OperationContext* opCtx) = 0;
    virtual void remove(
        OperationContext* opCtx,
        const CollectionPtr& collection,
        const RecordId& loc,
        const InsertDeleteOptions& options
    ) = 0;
    virtual Status update(
        OperationContext* opCtx,
        const CollectionPtr& collection,
        const vector_index::Vector &vec,
        const RecordId& loc,
        const InsertDeleteOptions& options
    ) = 0;

    virtual std::unique_ptr<VectorSearchContext>
    createSearchContext(
        vector_index::Vector &&query,
        const VectorSearchSpec& request,
        long long limit
    ) = 0;
    virtual SearchResult search(
        OperationContext* opCtx,
        VectorSearchContext& context,
        const std::unique_ptr<SortedDataInterface> &interface
    ) = 0;

    virtual void doGetKeys(
        OperationContext* opCtx,
        const CollectionPtr& collection,
        SharedBufferFragmentBuilder& pooledBufferBuilder,
        const BSONObj& obj,
        SortedDataIndexAccessMethod::GetKeysContext context,
        KeyStringSet* keys,
        KeyStringSet* multikeyMetadataKeys,
        MultikeyPaths* multikeyPaths,
        boost::optional<RecordId> id
    ) = 0;

    virtual void save(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface
    ) = 0;
    virtual void saveStats(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface
    ) = 0;
    virtual bool needRecoveryCache() = 0;
    virtual Status loadMetadata(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface
    ) = 0;
    virtual Status loadCache(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface
    ) = 0;

    virtual void truncate(
        OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface> &interface
    ) = 0;

    virtual Status prepareRebuild
        (OperationContext* opCtx,
        const std::unique_ptr<SortedDataInterface>& interface,
        const CollectionPtr& collection
    ) = 0;

    virtual Timestamp getLoadedTimestamp() = 0;

    virtual bool needCacheConsist() const = 0;
    virtual bool isCacheEmpty() const = 0;
    virtual void getStats(OperationContext* opCtx, MutableDocument& res) = 0;
    virtual bool validateExtraKey(
        const KeyString::Value& keyString,
        IndexExtraValidateResult* result,
        bool firstPass
    ) const = 0;
    virtual void repairExtraKey(
        OperationContext* opCtx,
        IndexExtraValidateResult* result
    ) {}
    virtual bool keyHasExtraInfo() const {
        return false;
    }

    virtual std::unique_ptr<IndexExtraValidateResult>
    createExtraValidateResult() const {
        return nullptr;
    }

    StatusWith<vector_index::Vector>
    generateVector(
        const std::vector<double>& vector,
        bool normalize = true,
        bool quantize = true
    ) const;
    StatusWith<vector_index::Vector>
    generateVector(
        const BSONObj& doc,
        const std::string& keyPath,
        bool normalize = true,
        bool quantize = true
    ) const;
    StatusWith<vector_index::Vector>
    generateVector(
        const BSONObj& doc,
        bool normalize = true,
        bool quantize = true
    ) const {
        return generateVector(doc, _keyPath, normalize, quantize);
    }
    Status checkVector(const BSONObj& doc, const std::string& keyPath) const;
    Status checkVector(const BSONObj& doc) const {
        return checkVector(doc, _keyPath);
    }

protected:
    static StatusWith<std::string>
    _getStringFromAnyMap(
        const std::map<std::string, std::any>& map,
        const std::string& key
    );

    class TrainRecordView {
    public:
        TrainRecordView(
            const RecordId& recordID,
            const vector_index::Vector& data
        ) : _recordID(recordID),
          _data(data) {
        }

        ~TrainRecordView() = default;

        const RecordId& getRecordID() const {
            return _recordID;
        }

        const vector_index::VectorView& getData() const {
            return _data;
        }

    protected:
        const RecordId& _recordID;
        vector_index::VectorView _data;
    };

    class TrainRecord {
    public:
        TrainRecord() = default;
        ~TrainRecord() = default;

        TrainRecord(RecordId&& recordId, vector_index::Vector&& data)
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

        const vector_index::VectorView& getData() const {
            return _data;
        }

        void setRecordID(RecordId&& recordId) {
            _recordID = std::move(recordId);
        }

        void setRecordID(const RecordId& recordId) {
            _recordID = recordId;
        }

        void setData(vector_index::Vector&& data) {
            _data = std::move(data);
        }

        void setData(const vector_index::VectorView& data) {
            _data = data;
        }

        TrainRecordView getView() const {
            return TrainRecordView(_recordID, _data);
        }

    protected:
        RecordId _recordID;
        vector_index::Vector _data;
    };

    // train context
    class TrainContext {
    public:
        TrainContext(
            const VectorIndexInterface& interface,
            const CollectionPtr& collection,
            OperationContext* opCtx
        ) : _interface(interface),
            _collection(collection),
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
        OperationContext* _opCtx;
    };

    class FullTrainContext : public TrainContext {
    public:
        FullTrainContext(
            const VectorIndexInterface& interface,
            const CollectionPtr& collection,
            OperationContext* opCtx
        ) : TrainContext(interface, collection, opCtx) {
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
                OperationContext* opCtx,
                bool openCursor
            );

            ~FullCursorBase() = default;

        protected:
            const VectorIndexInterface& _interface;
            const CollectionPtr& _collection;
            OperationContext* _opCtx;
            std::unique_ptr<RecordCursor> _cursor;
            TrainRecord _record;
        };

        class FullCursor : public Cursor, FullCursorBase {
        public:
            FullCursor(
                const VectorIndexInterface& interface,
                const CollectionPtr& collection,
                OperationContext* opCtx
            ) : FullCursorBase(interface, collection, opCtx, true) {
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

    std::unique_ptr<FullTrainContext> _createFullTrainContext(
        const CollectionPtr& collection,
        OperationContext* opCtx
    );

    std::unique_ptr<SampleTrainContext> _createSampleTrainContext(
        const CollectionPtr& collection,
        size_t sampleSize,
        OperationContext* opCtx
    );

protected:
    const IndexCatalogEntry* const _entry;
    const IndexDescriptor* const _descriptor;
    const VectorSearchDefinition& _definition;
    std::string _keyPath;

    std::unique_ptr<vector_index::Normalizer> _normalizer;
    std::unique_ptr<vector_index::SpaceInterface> _space;
    std::unique_ptr<vector_index::QuantizerInterface> _quantizer;
};

}  // namespace mongo
