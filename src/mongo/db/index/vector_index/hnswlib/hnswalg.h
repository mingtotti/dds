#pragma once

#include "mongo/db/index/vector_index/hnswlib/hnswlib.h"
#include "mongo/db/index/vector_index/util/vector.h"
#include "mongo/db/index/vector_index/roaring/roaring.hh"
#include "mongo/db/index/vector_index/vector_index_memory_manager.h"
#include <atomic>
#include <cstddef>
#include <ctime>
#include <fstream>
#include <random>
#include <cstdlib>
#include <cassert>
#include <unordered_set>
#include <map>
#include <list>
#include <memory>
#include <vector>

namespace hnswlib {

using namespace mongo::vector_index;

typedef unsigned int linklistsizeint;
typedef VectorIndexAllocError AllocError;
typedef VectorIndexMemoryContext MemoryContext;

class HierarchicalNSW {
 protected:
    class DataSegments {
    public:
        // resize step 32*1024
        static const size_t kStartSize = 16;
        static const size_t kResizeStepLog2 = 15;
        static const size_t kResizeStep = 1 << kResizeStepLog2;
        static const size_t kResizeStepMask = kResizeStep - 1;

        char **data_{nullptr};
        size_t element_size_{0};
        size_t capacity_{0};
        size_t segment_num_{0};
        size_t allocated_segment_num_{0};

        MemoryContext& mem_ctx_;

        DataSegments(MemoryContext& memory_context)
        : mem_ctx_(memory_context) {}

        ~DataSegments() {
            clear();
        }

        void clear() {
            if (data_) {
                for (size_t i = 0; i < segment_num_; ++i) {
                    if (data_[i]) {
                        free(data_[i]);
                    }
                }
                free(data_);
                data_ = nullptr;
                mem_ctx_.releaseMemory(element_size_ * capacity_);
                mem_ctx_.releaseMemory(sizeof(char*) * segment_num_);
            }
            element_size_ = 0;
            capacity_ = 0;
            segment_num_ = 0;
            allocated_segment_num_ = 0;
        }

        void reset(size_t segment_size) {
            clear();
            element_size_ = segment_size;
        }

        bool reserve(size_t new_size, bool setZero = false) {
            if (new_size <= capacity_) {
                return true;
            }
            if (nullptr == data_) {
                return _allocate(new_size, setZero);
            }
            return _realloc(new_size, setZero);
        }

        size_t calcMinSize(size_t required_element_size) const {
            size_t new_element_size = 0;
            if (required_element_size >= kResizeStep) {
                size_t seg = (required_element_size + kResizeStepMask) >> kResizeStepLog2;
                new_element_size = seg << kResizeStepLog2;
            } else {
                new_element_size = kStartSize;
                while (new_element_size < required_element_size) {
                    new_element_size <<= 1;
                }
            }
            return new_element_size;
        }

        size_t calcNewSize(size_t old_element_size) const {
            size_t new_element_size = 0;
            if (old_element_size >= kResizeStep) {
                size_t seg = old_element_size >> kResizeStepLog2;
                new_element_size = (seg + 1) << kResizeStepLog2;
            } else {
                new_element_size = old_element_size << 1;
                if (new_element_size > kResizeStep) {
                    new_element_size = kResizeStep;
                }
            }
            return new_element_size;
        }

        inline size_t getMemoryUsed() const {
            return
                (capacity_ > kResizeStep) ?
                (segment_num_ * sizeof(char*) + allocated_segment_num_ * element_size_ * kResizeStep) :
                (sizeof(char*) + element_size_ * kResizeStep);
        }

        inline char* getElement(size_t idx) {
            size_t seg = idx >> kResizeStepLog2;
            size_t offset = idx & kResizeStepMask;
            return data_[seg] + element_size_ * offset;
        }

        inline const char* getElement(size_t idx) const {
            size_t seg = idx >> kResizeStepLog2;
            size_t offset = idx & kResizeStepMask;
            return data_[seg] + element_size_ * offset;
        }

    protected:
        bool _allocate(size_t new_size, bool setZero = false) {
            segment_num_ = 0;
            allocated_segment_num_ = 0;
            capacity_ = 0;
            if (new_size > kResizeStep) {
                size_t seg = new_size >> kResizeStepLog2;
                data_ = (char**)mem_ctx_.allocate(sizeof(char*) * seg, true);
                if (data_ == nullptr) {
                    return false;
                }
                segment_num_ = seg;
                for (size_t i = 0; i < seg; ++i) {
                    data_[i] = (char *)mem_ctx_.allocate(element_size_ * kResizeStep, setZero);
                    if (data_[i] == nullptr) {
                        return false;
                    }
                    ++allocated_segment_num_;
                    capacity_ += kResizeStep;
                }
            } else {
                data_ = (char**)mem_ctx_.allocate(sizeof(char*), true);
                if (data_ == nullptr) {
                    return false;
                }
                segment_num_ = 1;
                data_[0] = (char *)mem_ctx_.allocate(element_size_ * new_size, setZero);
                if (data_[0] == nullptr) {
                    return false;
                }
                allocated_segment_num_ = 1;
                capacity_ = new_size;
            }
            return true;
        }

        bool _realloc(size_t new_size, bool setZero = false) {
            if (new_size <= kResizeStep) {
                if (nullptr == data_[0]) {
                    data_[0] = (char *)mem_ctx_.allocate(element_size_ * new_size, setZero);
                    if (data_[0] == nullptr) {
                        return false;
                    }
                    allocated_segment_num_ = 1;
                    capacity_ = new_size;
                } else {
                    char* new_data = (char *)mem_ctx_.reallocate(
                        data_[0], element_size_ * capacity_, element_size_ * new_size, setZero);
                    if (new_data == nullptr) {
                        return false;
                    }
                    data_[0] = new_data;
                    capacity_ = new_size;
                }
                return true;
            }
            if (capacity_ < kResizeStep) {
                if (nullptr == data_[0]) {
                    data_[0] = (char*)mem_ctx_.allocate(element_size_ * kResizeStep, setZero);
                    if (data_[0] == nullptr) {
                        return false;
                    }
                    allocated_segment_num_ = 1;
                    capacity_ = kResizeStep;
                } else {
                    char* new_data = (char*)mem_ctx_.reallocate(
                        data_[0], element_size_ * capacity_, element_size_ * kResizeStep, setZero);
                    if (new_data == nullptr) {
                        return false;
                    }
                    data_[0] = new_data;
                    capacity_ = kResizeStep;
                }
            }
            if (new_size > kResizeStep) {
                size_t seg = new_size >> kResizeStepLog2;
                if (seg > segment_num_) {
                    char** new_data = (char**)mem_ctx_.reallocate(
                        data_, sizeof(char*) * segment_num_, sizeof(char*) * seg, true);
                    if (new_data == nullptr) {
                        return false;
                    }
                    data_ = new_data;
                    segment_num_ = seg;
                }
                for (size_t i = allocated_segment_num_; i < seg; ++i) {
                    data_[i] = (char*)mem_ctx_.allocate(element_size_ * kResizeStep, setZero);
                    if (data_[i] == nullptr) {
                        return false;
                    }
                    ++allocated_segment_num_;
                    capacity_ += kResizeStep;
                }
            }
            return true;
        }
    };

 public:
    static const unsigned char DELETE_MARK = 0x01;
    static const unsigned char ROLLBACK_MARK = 0x02;

    static const uint32_t kStorageV0 = 0;
    static const uint32_t kStorageV1 = 1;
    static const uint32_t kStorageCurVer = kStorageV1;

    VectorIndexMemoryContext mem_ctx_;
    HNSWLabelManager label_manager_;

    size_t max_elements_{0};
    mutable std::atomic<size_t> cur_element_count_{0};  // current number of elements
    size_t size_vector_per_element_{0};
    size_t size_data_per_element_{0};
    size_t size_links_per_element_{0};
    mutable std::atomic<size_t> num_deleted_{0};  // number of deleted elements
    size_t M_{0};
    size_t maxM_{0};
    size_t maxM0_{0};
    size_t ef_construction_{0};
    size_t ef_{ 0 };

    double mult_{0.0}, revSize_{0.0};
    int maxlevel_{0};

    std::mutex global_lock_;
    std::vector<std::mutex> link_list_locks_;

    tableint enterpoint_node_{0};

    size_t size_links_level0_{0};
    size_t data_offset_{0}, level0_offset_{0}, label_offset_{ 0 };
    size_t create_ts_offset_{0}, deleted_ts_offset_{0};
    size_t version_offset_{0};
    size_t level_offset_{0};
    size_t flag_offset_{0};

    size_t links_level0_with_version_size_{0};
    size_t links_level0_with_version_offset_{0};

    DataSegments data_level0_segments_;
    char **linkLists_{nullptr};
    size_t linkLists_capacity_{0};
    std::vector<uint16_t> element_levels_;  // keeps level of each element
    std::vector<size_t> level_counts_;

    bool sparse_{false};  // whether the vector is sparse
    std::atomic<size_t> allocated_sparse_memory_{0};

    size_t data_size_{0};

    SpaceInterface *space_;

    std::default_random_engine level_generator_;
    std::default_random_engine update_probability_generator_;

    mutable std::atomic<long> metric_distance_computations{0};
    mutable std::atomic<long> metric_hops{0};

    bool allow_replace_deleted_ = false;  // flag to replace deleted elements (marked as deleted) during insertions

    std::mutex deleted_elements_lock_;  // lock for deleted_elements
    std::unordered_set<tableint> deleted_elements_;  // contains internal ids of deleted elements

    uint32_t storage_format_{kStorageV0};
    tableint duration_version_{0};
    tableint duration_count_{0};
    tableint current_version_{0};
    std::atomic<tableint> dirty_count_{0};

    HierarchicalNSW(
        SpaceInterface *space,
        bool isSparse,
        size_t max_elements,
        size_t M = 16,
        size_t ef_construction = 200,
        uint32_t storageFormat = kStorageCurVer,
        size_t random_seed = 100,
        bool allow_replace_deleted = false
    ) : mem_ctx_(),
        label_manager_(),
        data_level0_segments_(mem_ctx_) {
        space_ = space;
        allow_replace_deleted_ = allow_replace_deleted;
        num_deleted_ = 0;
        sparse_ = isSparse;
        if (sparse_) {
            data_size_ = sizeof(void*);
        } else {
            data_size_ = space->getDataSize();
        }
        if ( M <= 10000 ) {
            M_ = M;
        } else {
            HNSWERR << "warning: M parameter exceeds 10000 which may lead to adverse effects." << std::endl;
            HNSWERR << "         Cap to 10000 will be applied for the rest of the processing." << std::endl;
            M_ = 10000;
        }
        ef_construction_ = std::max(ef_construction, M_);
        ef_ = 10;

        storage_format_ = storageFormat;
        duration_version_ = 0;
        duration_count_ = 0;
        current_version_ = 1;
        dirty_count_ = 0;

        prepareMetadata();
        max_elements = data_level0_segments_.calcMinSize(max_elements);
        _allocMemory(max_elements);

        level_generator_.seed(random_seed);
        update_probability_generator_.seed(random_seed + 1);

        cur_element_count_ = 0;

        // initializations for special treatment of the first node
        enterpoint_node_ = -1;
        maxlevel_ = -1;
    }


    ~HierarchicalNSW() {
        clear();
    }

    void clear() {
        if (linkLists_) {
            for (tableint i = 0; i < cur_element_count_; i++) {
                if (getLevel(i) > 0) {
                    if (linkLists_[i]) {
                        free(linkLists_[i]);
                    }
                }
            }
            free(linkLists_);
        }
        linkLists_ = nullptr;
        linkLists_capacity_ = 0;
        element_levels_.clear();
        if (sparse_) {
            for (tableint i = 0; i < cur_element_count_; i++) {
                char* res = *(char**)(get_internal_data(i) + data_offset_);
                if (res) {
                    free(res);
                }
            }
        }
        data_level0_segments_.clear();
        cur_element_count_ = 0;
        current_version_ = 1;
        dirty_count_ = 0;
        allocated_sparse_memory_ = 0;
        mem_ctx_.releaseAllMemory();
    }


    struct CompareByFirst {
        constexpr bool operator()(std::pair<float, tableint> const& a,
            std::pair<float, tableint> const& b) const noexcept {
            return a.first < b.first;
        }
    };


    void setEf(size_t ef) {
        ef_ = ef;
    }


    inline HNSWLabelManager& getLabelManager() {
        return label_manager_;
    }


    inline const HNSWLabelManager& getLabelManager() const {
        return label_manager_;
    }


    inline std::mutex& getLabelOpMutex(labeltype label) const {
        return label_manager_.getLabelOpMutex(label);
    }


    inline std::mutex& getLabelLookupLock() const {
        return label_manager_.getLabelLookupLock();
    }


    inline std::unordered_map<labeltype, tableint>& getLabelLookup() {
        return label_manager_.getLabelLookup();
    }


    inline const std::unordered_map<labeltype, tableint>& getLabelLookup() const {
        return label_manager_.getLabelLookup();
    }


    inline labeltype getExternalLabel(tableint internal_id) const {
        labeltype return_label;
        memcpy(&return_label, (get_internal_data(internal_id) + label_offset_), sizeof(labeltype));
        return return_label;
    }


    inline void setExternalLabel(tableint internal_id, labeltype label) {
        memcpy((get_internal_data(internal_id) + label_offset_), &label, sizeof(labeltype));
    }


    inline labeltype *getExternalLabeLp(tableint internal_id) const {
        return (labeltype *) (get_internal_data(internal_id) + label_offset_);
    }


    inline timestamp *getCreateTS(tableint internal_id) const {
        return (timestamp *) (get_internal_data(internal_id) + create_ts_offset_);
    }

    inline timestamp *getDeletedTS(tableint internal_id) const {
        return (timestamp *) (get_internal_data(internal_id) + deleted_ts_offset_);
    }

    inline uint8_t getFlag(tableint internal_id) const {
        return *(uint8_t*)(get_internal_data(internal_id) + flag_offset_);
    }

    inline void resetFlag(tableint internal_id, uint8_t flag) {
        *(uint8_t*)(get_internal_data(internal_id) + flag_offset_) = flag;
    }

    inline void setFlag(tableint internal_id, uint8_t flag) {
        *(uint8_t*)(get_internal_data(internal_id) + flag_offset_) |= flag;
    }

    inline void unsetFlag(tableint internal_id, uint8_t flag) {
        *(uint8_t*)(get_internal_data(internal_id) + flag_offset_) &= ~flag;
    }

    inline bool testFlag(tableint internal_id, uint8_t flag) const {
        return (*(uint8_t*)(get_internal_data(internal_id) + flag_offset_) & flag) != 0;
    }

    inline tableint getLinkVersion(tableint internal_id) const {
        return get_link_ver_func_(this, internal_id);
    }

    inline void setLinkVersion(tableint internal_id, tableint version) {
        set_link_ver_func_(this, internal_id, version);
    }

    inline void initLinkVersion(tableint internal_id) {
        init_link_ver_func_(this, internal_id);
    }

    inline uint16_t getLevel(tableint internal_id) const {
        return get_level_func_(this, internal_id);
    }

    inline void setLevel(tableint internal_id, uint16_t level) {
        set_level_func_(this, internal_id, level);
    }

    inline char *getDataByInternalId(tableint internal_id) {
        if (sparse_) {
            char* res = *(char**)(get_internal_data(internal_id) + data_offset_);
            if (res) {
                return res;
            }
            static const uint32_t _empty = 0;
            return (char*)(&_empty);
        }
        return (get_internal_data(internal_id) + data_offset_);
    }

    inline const char *getDataByInternalId(tableint internal_id) const {
        if (sparse_) {
            const char* res = *(const char**)(get_internal_data(internal_id) + data_offset_);
            if (res) {
                return res;
            }
            static const uint32_t _empty = 0;
            return (const char*)(&_empty);
        }
        return (get_internal_data(internal_id) + data_offset_);
    }

    int getRandomLevel(double reverse_size) {
        std::uniform_real_distribution<double> distribution(0.0, 1.0);
        double r = -log(distribution(level_generator_)) * reverse_size;
        return (int) r;
    }

    size_t getMaxElements() {
        return max_elements_;
    }

    size_t getCurrentElementCount() {
        return cur_element_count_;
    }

    size_t getDeletedCount() {
        return num_deleted_;
    }

    int getMaxLevel() {
        return maxlevel_;
    }

    size_t getElementMemorySize() {
        return size_data_per_element_;
    }

    size_t getLevel0MemorySize() {
        return max_elements_ * size_data_per_element_;
    }

    size_t getSparseVectorMemorySize() {
        return allocated_sparse_memory_;
    }

    size_t getLevelCounts(size_t level) {
        std::unique_lock<std::mutex> lock(global_lock_);
        if (level_counts_.empty())
            return 0;
        size_t res = 0;
        for (int i = level_counts_.size() - 1; i >= (int)level; --i) {
            res += level_counts_[i];
        }
        return res;
    }


    tableint getDurationVersion() const {
        return duration_version_;
    }

    void setDurationVersion(tableint version) {
        duration_version_ = version;
    }

    tableint getDurationCount() const {
        return duration_count_;
    }

    void setDurationCount(tableint count) {
        duration_count_ = count;
    }

    tableint getCurrentVersion() const {
        return current_version_;
    }

    void setCurrentVersion(tableint version) {
        current_version_ = version;
    }

    tableint getDirtyCount() const {
        return dirty_count_;
    }

    std::priority_queue<std::pair<float, tableint>, std::vector<std::pair<float, tableint>>, CompareByFirst>
    searchBaseLayer(
        tableint ep_id,
        const VectorView& vector,
        int layer
    ) {
        roaring::Roaring vistedSet;

        std::priority_queue<std::pair<float, tableint>, std::vector<std::pair<float, tableint>>, CompareByFirst> top_candidates;
        std::priority_queue<std::pair<float, tableint>, std::vector<std::pair<float, tableint>>, CompareByFirst> candidateSet;

        float lowerBound;
        if (!isDeletedTSSet(ep_id)) {
            float dist = space_->calcDist(
                vector.getRawData(),
                getDataByInternalId(ep_id)
            );
            top_candidates.emplace(dist, ep_id);
            lowerBound = dist;
            candidateSet.emplace(-dist, ep_id);
        } else {
            lowerBound = std::numeric_limits<float>::max();
            candidateSet.emplace(-lowerBound, ep_id);
        }
        vistedSet.add(ep_id);

        while (!candidateSet.empty()) {
            std::pair<float, tableint> curr_el_pair = candidateSet.top();
            if ((-curr_el_pair.first) > lowerBound && top_candidates.size() == ef_construction_) {
                break;
            }
            candidateSet.pop();

            tableint curNodeNum = curr_el_pair.second;

            std::unique_lock <std::mutex> lock(link_list_locks_[curNodeNum]);

            int *data;  // = (int *)(linkList0_ + curNodeNum * size_links_per_element0_);
            if (layer == 0) {
                data = (int*)get_linklist0(curNodeNum);
            } else {
                data = (int*)get_linklist(curNodeNum, layer);
//                    data = (int *) (linkLists_[curNodeNum] + (layer - 1) * size_links_per_element_);
            }
            size_t size = getListCount((linklistsizeint*)data);
            tableint *datal = (tableint *) (data + 1);

#ifdef USE_SSE
            for (size_t j = 0; j < size; ++j) {
                _mm_prefetch(getDataByInternalId(*(datal + j)), _MM_HINT_T0);
            }
#endif

            for (size_t j = 0; j < size; ++j) {
                tableint candidate_id = *(datal + j);
//                    if (candidate_id == 0) continue;
                if (vistedSet.contains(candidate_id)) continue;
                vistedSet.add(candidate_id);
                char *currObj1 = (getDataByInternalId(candidate_id));

                float dist1 = space_->calcDist(
                    vector.getRawData(),
                    currObj1
                );
                if (top_candidates.size() < ef_construction_ ||
                    lowerBound > dist1 ||
                    (sparse_ && lowerBound >= dist1)) {
                    candidateSet.emplace(-dist1, candidate_id);
#ifdef USE_SSE
                    _mm_prefetch(getDataByInternalId(candidateSet.top().second), _MM_HINT_T0);
#endif

                    if (!isDeletedTSSet(candidate_id))
                        top_candidates.emplace(dist1, candidate_id);

                    if (top_candidates.size() > ef_construction_)
                        top_candidates.pop();

                    if (!top_candidates.empty())
                        lowerBound = top_candidates.top().first;
                }
            }
        }

        return top_candidates;
    }

    // Check visiblity for current index item
    bool isVisible(timestamp trans_ts,
                   tableint internal_id,
                   const std::set<tableint>& createdNodeIDSet,
                   const std::set<tableint>& deletedNodeIDSet) const {
        timestamp *create_ts_ptr = getCreateTS(internal_id);
        timestamp *deleted_ts_ptr = getDeletedTS(internal_id);
        assert(create_ts_ptr && deleted_ts_ptr);

        // Visibility for index item inserted by current transaction
        // but not deleted by current transaction
        if (!createdNodeIDSet.empty() &&
            createdNodeIDSet.find(internal_id) != createdNodeIDSet.end()) {
            if (deletedNodeIDSet.empty() ||
                deletedNodeIDSet.find(internal_id) == deletedNodeIDSet.end()) {
                return true;
            }
        }

        // Visibility for index item deleted by current transaction
        if ( !deletedNodeIDSet.empty() &&
             deletedNodeIDSet.find(internal_id) != deletedNodeIDSet.end()) {
            return false;
        }

        if ((*create_ts_ptr) > 0 && trans_ts >= (*create_ts_ptr) &&
            ((*deleted_ts_ptr) == 0 || (trans_ts < (*deleted_ts_ptr)))) {
            return true;
        }
        return false;
    }

    // bare_bone_search means there is no check for deletions and stop condition is ignored in return of extra performance
    template <bool bare_bone_search = true, bool collect_metrics = false>
    std::priority_queue<std::pair<float, tableint>, std::vector<std::pair<float, tableint>>, CompareByFirst>
    searchBaseLayerST(
        tableint ep_id,
        const VectorView& vector,
        size_t ef,
        const std::set<tableint>& createdNodeIDSet,
        const std::set<tableint>& deletedNodeIDSet,
        timestamp trans_ts,
        BaseFilterFunctor* isIdAllowed = nullptr,
        BaseSearchStopCondition* stop_condition = nullptr) const {
        roaring::Roaring vistedSet;

        std::priority_queue<std::pair<float, tableint>, std::vector<std::pair<float, tableint>>, CompareByFirst> top_candidates;
        std::priority_queue<std::pair<float, tableint>, std::vector<std::pair<float, tableint>>, CompareByFirst> candidate_set;

        float lowerBound;
        if (((bare_bone_search) ||
             ((!isDeletedTSSet(ep_id)) &&
              ((!isIdAllowed) || ((*isIdAllowed)(getExternalLabel(ep_id)))))) &&
            (isVisible(trans_ts, ep_id, createdNodeIDSet, deletedNodeIDSet))) { // Check visiblility
            const char* ep_data = getDataByInternalId(ep_id);
            float dist = space_->calcDist(
                vector.getRawData(),
                ep_data
            );
            lowerBound = dist;
            top_candidates.emplace(dist, ep_id);
            if (!bare_bone_search && stop_condition) {
                stop_condition->add_point_to_result(getExternalLabel(ep_id), ep_data, dist);
            }
            candidate_set.emplace(-dist, ep_id);
        } else {
            lowerBound = std::numeric_limits<float>::max();
            candidate_set.emplace(-lowerBound, ep_id);
        }

        vistedSet.add(ep_id);

        while (!candidate_set.empty()) {
            std::pair<float, tableint> current_node_pair = candidate_set.top();
            float candidate_dist = -current_node_pair.first;
            bool flag_stop_search = false;
            if (stop_condition) {
                flag_stop_search = stop_condition->should_stop_search(candidate_dist, lowerBound);
            } else {
                flag_stop_search = candidate_dist > lowerBound && top_candidates.size() == ef;
            }
            if (flag_stop_search) {
                break;
            }
            candidate_set.pop();

            tableint current_node_id = current_node_pair.second;
            int *data = (int *) get_linklist0(current_node_id);
            size_t size = getListCount((linklistsizeint*)data);
//                bool cur_node_deleted = isMarkedDeleted(current_node_id);
            if (collect_metrics) {
                metric_hops++;
                metric_distance_computations+=size;
            }

#ifdef USE_SSE
            for (size_t j = 1; j <= size; j++) {
                _mm_prefetch(getDataByInternalId(*(data + j)), _MM_HINT_T0);  ////////////
            }
#endif

            for (size_t j = 1; j <= size; j++) {
                int candidate_id = *(data + j);
//                    if (candidate_id == 0) continue;
                if (!(vistedSet.contains(candidate_id))) {
                    vistedSet.add(candidate_id);

                    const char *currObj1 = (getDataByInternalId(candidate_id));
                    float dist = space_->calcDist(
                        vector.getRawData(),
                        currObj1
                    );

                    bool flag_consider_candidate;
                    if (!bare_bone_search && stop_condition) {
                        flag_consider_candidate = stop_condition->should_consider_candidate(dist, lowerBound);
                    } else {
                        flag_consider_candidate =
                            (top_candidates.size() < ef ||
                             lowerBound > dist ||
                             (sparse_ && lowerBound >= dist));
                    }

                    if (flag_consider_candidate) {
                        candidate_set.emplace(-dist, candidate_id);
#ifdef USE_SSE
                        _mm_prefetch(get_internal_data(candidate_set.top().second) +
                                        level0_offset_,  ///////////
                                        _MM_HINT_T0);  ////////////////////////
#endif
                        if (((bare_bone_search) ||
                             ((!isDeletedTSSet(candidate_id)) &&
                              ((!isIdAllowed) || (*isIdAllowed)(getExternalLabel(candidate_id))))) &&
                            isVisible(trans_ts, candidate_id, createdNodeIDSet, deletedNodeIDSet)) {
                            top_candidates.emplace(dist, candidate_id);
                            if (!bare_bone_search && stop_condition) {
                                stop_condition->add_point_to_result(getExternalLabel(candidate_id), currObj1, dist);
                            }
                        }

                        bool flag_remove_extra = false;
                        if (!bare_bone_search && stop_condition) {
                            flag_remove_extra = stop_condition->should_remove_extra();
                        } else {
                            flag_remove_extra = top_candidates.size() > ef;
                        }
                        while (flag_remove_extra) {
                            tableint id = top_candidates.top().second;
                            top_candidates.pop();
                            if (!bare_bone_search && stop_condition) {
                                stop_condition->remove_point_from_result(getExternalLabel(id), getDataByInternalId(id), dist);
                                flag_remove_extra = stop_condition->should_remove_extra();
                            } else {
                                flag_remove_extra = top_candidates.size() > ef;
                            }
                        }

                        if (!top_candidates.empty())
                            lowerBound = top_candidates.top().first;
                    }
                }
            }
        }

        return top_candidates;
    }


    void getNeighborsByHeuristic2(
        std::priority_queue<std::pair<float, tableint>, std::vector<std::pair<float, tableint>>, CompareByFirst> &top_candidates,
        const size_t M) {
        if (top_candidates.size() < M) {
            return;
        }

        std::priority_queue<std::pair<float, tableint>> queue_closest;
        std::vector<std::pair<float, tableint>> return_list;
        while (top_candidates.size() > 0) {
            queue_closest.emplace(-top_candidates.top().first, top_candidates.top().second);
            top_candidates.pop();
        }

        while (queue_closest.size()) {
            std::pair<float, tableint> curent_pair = queue_closest.top();
            float dist_to_query = -curent_pair.first;
            queue_closest.pop();
            bool good = true;

            for (std::pair<float, tableint> second_pair : return_list) {
                float curdist =
                        space_->calcDist(
                            getDataByInternalId(second_pair.second),
                            getDataByInternalId(curent_pair.second)
                        );
                if (curdist < dist_to_query) {
                    good = false;
                    break;
                }
            }
            if (good) {
                return_list.push_back(curent_pair);
                if (return_list.size() >= M)
                    break;
            }
        }

        for (std::pair<float, tableint> curent_pair : return_list) {
            top_candidates.emplace(-curent_pair.first, curent_pair.second);
        }
    }


    linklistsizeint *get_linklist0(tableint internal_id) const {
        return (linklistsizeint *) (get_internal_data(internal_id) + level0_offset_);
    }


    linklistsizeint *get_linklist(tableint internal_id, int level) const {
        return (linklistsizeint *) (linkLists_[internal_id] + (level - 1) * size_links_per_element_);
    }


    linklistsizeint *get_linklist_at_level(tableint internal_id, int level) const {
        return level == 0 ? get_linklist0(internal_id) : get_linklist(internal_id, level);
    }


    inline const char *get_internal_data(tableint internal_id) const {
        return data_level0_segments_.getElement(internal_id);
    }

    inline char *get_internal_data(tableint internal_id) {
        return data_level0_segments_.getElement(internal_id);
    }


    inline unsigned int get_internal_links_size(tableint internal_id) const {
        return getLevel(internal_id) > 0 ?
                size_links_per_element_ * getLevel(internal_id) : 0;
    }


    inline const char *get_internal_links(tableint internal_id) const {
        return linkLists_[internal_id];
    }

    tableint mutuallyConnectNewElement(
        const VectorView& vector,
        tableint cur_c,
        std::priority_queue<std::pair<float, tableint>, std::vector<std::pair<float, tableint>>, CompareByFirst> &top_candidates,
        int level,
        bool isUpdate) {
        size_t Mcurmax = level ? maxM_ : maxM0_;
        getNeighborsByHeuristic2(top_candidates, M_);
        if (top_candidates.size() > M_)
            throw std::runtime_error("Should be not be more than M_ candidates returned by the heuristic");

        std::vector<tableint> selectedNeighbors;
        selectedNeighbors.reserve(M_);
        while (top_candidates.size() > 0) {
            selectedNeighbors.push_back(top_candidates.top().second);
            top_candidates.pop();
        }

        tableint next_closest_entry_point = selectedNeighbors.back();

        {
            // lock only during the update
            // because during the addition the lock for cur_c is already acquired
            std::unique_lock <std::mutex> lock(link_list_locks_[cur_c], std::defer_lock);
            if (isUpdate) {
                lock.lock();
            }
            linklistsizeint *ll_cur;
            if (level == 0)
                ll_cur = get_linklist0(cur_c);
            else
                ll_cur = get_linklist(cur_c, level);

            if (*ll_cur && !isUpdate) {
                throw std::runtime_error("The newly inserted element should have blank link list");
            }
            setListCount(ll_cur, selectedNeighbors.size());
            tableint *data = (tableint *) (ll_cur + 1);
            for (size_t idx = 0; idx < selectedNeighbors.size(); idx++) {
                tableint selectedNeighbor = selectedNeighbors[idx];
                if (data[idx] && !isUpdate)
                    throw std::runtime_error("Possible memory corruption");
                if (level > getLevel(selectedNeighbor))
                    throw std::runtime_error("Trying to make a link on a non-existent level");

                data[idx] = selectedNeighbor;
            }
            setLinkVersion(cur_c, current_version_);
        }

        for (size_t idx = 0; idx < selectedNeighbors.size(); idx++) {
            tableint selectedNeighbor = selectedNeighbors[idx];
            std::unique_lock <std::mutex> lock(link_list_locks_[selectedNeighbor]);

            linklistsizeint *ll_other;
            if (level == 0)
                ll_other = get_linklist0(selectedNeighbor);
            else
                ll_other = get_linklist(selectedNeighbor, level);

            size_t sz_link_list_other = getListCount(ll_other);

            if (sz_link_list_other > Mcurmax)
                throw std::runtime_error("Bad value of sz_link_list_other");
            if (selectedNeighbor == cur_c)
                throw std::runtime_error("Trying to connect an element to itself");
            if (level > getLevel(selectedNeighbor))
                throw std::runtime_error("Trying to make a link on a non-existent level");

            tableint *data = (tableint *) (ll_other + 1);

            bool is_cur_c_present = false;
            if (isUpdate) {
                for (size_t j = 0; j < sz_link_list_other; j++) {
                    if (data[j] == cur_c) {
                        is_cur_c_present = true;
                        break;
                    }
                }
            }

            // If cur_c is already present in the neighboring connections of `selectedNeighbor` then no need to modify any connections or run the heuristics.
            if (!is_cur_c_present) {
                if (sz_link_list_other < Mcurmax) {
                    data[sz_link_list_other] = cur_c;
                    setListCount(ll_other, sz_link_list_other + 1);
                } else {
                    // finding the "weakest" element to replace it with the new one
                    float d_max = space_->calcDist(
                        vector.getRawData(),
                        getDataByInternalId(selectedNeighbor)
                    );
                    // Heuristic:
                    std::priority_queue<std::pair<float, tableint>, std::vector<std::pair<float, tableint>>, CompareByFirst> candidates;
                    candidates.emplace(d_max, cur_c);

                    for (size_t j = 0; j < sz_link_list_other; j++) {
                        candidates.emplace(
                            space_->calcDist(
                                getDataByInternalId(data[j]),
                                getDataByInternalId(selectedNeighbor)
                            ),
                            data[j]
                        );
                    }

                    getNeighborsByHeuristic2(candidates, Mcurmax);

                    int indx = 0;
                    while (candidates.size() > 0) {
                        data[indx] = candidates.top().second;
                        candidates.pop();
                        indx++;
                    }

                    setListCount(ll_other, indx);
                    // Nearest K:
                    /*int indx = -1;
                    for (int j = 0; j < sz_link_list_other; j++) {
                        float d = quantizer_->calcDist(
                            getDataByInternalId(data[j]),
                            getDataByInternalId(rez[idx])
                        );
                        if (d > d_max) {
                            indx = j;
                            d_max = d;
                        }
                    }
                    if (indx >= 0) {
                        data[indx] = cur_c;
                    } */
                }
                setLinkVersion(selectedNeighbor, current_version_);
            }
        }

        return next_closest_entry_point;
    }


    void resizeIndex() {
        size_t new_max_elements = data_level0_segments_.calcNewSize(max_elements_);
        if (new_max_elements < cur_element_count_) {
            throw std::runtime_error("Cannot resize, max element is less than the current number of elements");
        }
        _allocMemory(new_max_elements);
    }


    void prepareMetadata() {
        maxM_ = M_;
        maxM0_ = M_ * 2;
        mult_ = 1 / log(1.0 * M_);
        revSize_ = 1.0 / mult_;
        size_links_level0_ = maxM0_ * sizeof(tableint) + sizeof(linklistsizeint);
        size_links_per_element_ = maxM_ * sizeof(tableint) + sizeof(linklistsizeint);
        if (kStorageV0 == storage_format_) {
            data_offset_ = 0;
            size_vector_per_element_ =
                data_size_ +
                sizeof(labeltype) +
                2 * sizeof(timestamp);
            links_level0_with_version_size_ = size_links_level0_;
            size_data_per_element_ =
                links_level0_with_version_size_ +
                size_vector_per_element_;
            level0_offset_ = 0;
            flag_offset_ = level0_offset_ + 2;
            data_offset_ = size_links_level0_;
            label_offset_ = size_links_level0_ + data_size_;
            create_ts_offset_ = label_offset_ + sizeof(labeltype);
            deleted_ts_offset_ = create_ts_offset_ + sizeof(timestamp);
            version_offset_ = 0;
            links_level0_with_version_offset_ = level0_offset_;
            get_link_ver_func_ = getLinkVersionV0;
            set_link_ver_func_ = setLinkVersionV0;
            init_link_ver_func_ = initLinkVersionV0;
            get_level_func_ = getLevelV0;
            set_level_func_ = setLevelV0;
        } else {
            data_offset_ = sizeof(uint32_t) + sizeof(labeltype);
            size_vector_per_element_ =
                data_offset_ +
                data_size_;
            links_level0_with_version_size_ =
                sizeof(tableint) +
                2 * sizeof(timestamp) +
                size_links_level0_;
            size_data_per_element_ =
                size_vector_per_element_ +
                links_level0_with_version_size_;
            level_offset_ = 0;
            flag_offset_ = level_offset_ + 2;
            label_offset_ = level_offset_ + sizeof(uint32_t);
            data_offset_ = label_offset_ + sizeof(labeltype);
            version_offset_ = data_offset_ + data_size_;
            create_ts_offset_ = version_offset_ + sizeof(tableint);
            deleted_ts_offset_ = create_ts_offset_ + sizeof(timestamp);
            level0_offset_ = deleted_ts_offset_ + sizeof(timestamp);
            links_level0_with_version_offset_ = version_offset_;
            get_link_ver_func_ = getLinkVersionV1;
            set_link_ver_func_ = setLinkVersionV1;
            init_link_ver_func_ = initLinkVersionV1;
            get_level_func_ = getLevelV1;
            set_level_func_ = setLevelV1;
            current_version_ = duration_version_ + 1;
        }
        data_level0_segments_.reset(size_data_per_element_);
    }


    // post process after loading index metadata
    void postLoadMetadata() {
        prepareMetadata();
    }


    void prepareLoadData() {
        size_t max_elements = data_level0_segments_.calcMinSize(cur_element_count_);
        _allocMemory(max_elements, true);
    }


    void postLoadData() {
        for (size_t i = 0; i < cur_element_count_; i++) {
            if (isDeletedTSSet(i)) {
                num_deleted_ += 1;
                if (allow_replace_deleted_) deleted_elements_.insert(i);
            } else {
                getLabelLookup()[getExternalLabel(i)] = i;
            }
        }
    }


    void loadDataWithLevel0V0(tableint i, const void *data) {
        memcpy(get_internal_data(i), data, size_data_per_element_);
    }


    void loadLevelLinksV0(tableint i, const void *data, unsigned int size) {
        size_t curlevel = 0;
        if (0 == size) {
            setLevel(i, 0);
            linkLists_[i] = nullptr;
            if (level_counts_.empty()) {
                level_counts_.emplace_back(0);
            }
            ++level_counts_[0];
        } else {
            curlevel = size / size_links_per_element_;
            setLevel(i, curlevel);
            linkLists_[i] = (char*)mem_ctx_.allocate(size);
            if (linkLists_[i] == nullptr) {
                throw std::runtime_error("Not enough memory for link list of loading node");
            }
            memcpy(linkLists_[i], data, size);
            while (level_counts_.size() <= curlevel) {
                level_counts_.emplace_back(0);
            }
            ++level_counts_[curlevel];
        }
        if ((int)curlevel > maxlevel_) {
            maxlevel_ = curlevel;
        }
    }


    void loadDataV1(tableint i, const void* data) {
        if (sparse_) {
            const char* src = (const char*)data;
            char* ptr = get_internal_data(i);
            memcpy(ptr, data, data_offset_);
            src += data_offset_;
            ptr += data_offset_;
            uint32_t nonZeroDim = *(uint32_t*)src;
            if (nonZeroDim > 0) {
                size_t dataSize = SparseVectorView::calcDataSize(space_->getType(), nonZeroDim);
                void *dataPtr = mem_ctx_.allocate(dataSize);
                if (dataPtr == nullptr) {
                    throw std::runtime_error("Not enough memory for sparse vector");
                }
                memcpy(dataPtr, src, dataSize);
                *(void**)ptr = dataPtr;
                allocated_sparse_memory_ += dataSize;
            } else {
                *(void**)ptr = nullptr;
            }
        } else {
            memcpy(get_internal_data(i), data, size_vector_per_element_);
        }
    }


    void loadLinkL0V1(tableint i, const void* data) {
        memcpy(
            get_internal_data(i) + links_level0_with_version_offset_,
            data,
            links_level0_with_version_size_
        );
    }

    void loadLevelLinksV1(tableint i, const void* data) {
        uint16_t level = getLevel(i);
        if (0 == level) {
            linkLists_[i] = nullptr;
            if (level_counts_.empty()) {
                level_counts_.emplace_back(0);
            }
            ++level_counts_[0];
        } else {
            size_t size = size_links_per_element_ * level;
            linkLists_[i] = (char*)mem_ctx_.allocate(size);
            if (linkLists_[i] == nullptr) {
                throw std::runtime_error("Not enough memory for link list of loading node");
            }
            memcpy(linkLists_[i], data, size);
            while (level_counts_.size() <= level) {
                level_counts_.emplace_back(0);
            }
            ++level_counts_[level];
        }
        if ((int)level > maxlevel_) {
            maxlevel_ = level;
        }
    }


    template<typename data_t>
    std::vector<data_t> getDataByLabel(labeltype label) const {
        // lock all operations with element by label
        std::unique_lock <std::mutex> lock_label(getLabelOpMutex(label));

        std::unique_lock <std::mutex> lock_table(getLabelLookupLock());
        auto search = getLabelLookup().find(label);
        if (search == getLabelLookup().end()) {
        // We use deleted_ts to check visibility instead of deleted mark
        // if (search == label_lookup_.end() || isDeletedTSSet(search->second)) {
            throw std::runtime_error("Label not found");
        }
        tableint internalId = search->second;
        lock_table.unlock();

        const char* data_ptrv = getDataByInternalId(internalId);
        std::vector<data_t> data;
        data_t* data_ptr = (data_t*) data_ptrv;
        for (size_t i = 0; i < space_->getDim(); i++) {
            data.push_back(*data_ptr);
            data_ptr += 1;
        }
        return data;
    }


    void setDeletedTS(tableint internalId, timestamp deleted_ts) {
        assert(internalId < cur_element_count_);
        std::unique_lock <std::mutex> lock(link_list_locks_[internalId]);
        _setDeletedTS(internalId, deleted_ts);
        setLinkVersion(internalId, current_version_);
    }


    bool isDeletedTSSet(tableint internalId) const {
        timestamp *ts = getDeletedTS(internalId);
        return (*ts) > 0;
    }

    void setCreatedTS(tableint internalId, timestamp created_ts) {
        assert(internalId < cur_element_count_);
        std::unique_lock <std::mutex> lock(link_list_locks_[internalId]);
        _setCreatedTS(internalId, created_ts);
        setLinkVersion(internalId, current_version_);
    }

    /*
    * Uses the last 16 bits of the memory for the linked list size to store the mark,
    * whereas maxM0_ has to be limited to the lower 16 bits, however, still large enough in almost all cases.
    */
    void markDeleted(tableint internalId) {
        assert(internalId < cur_element_count_);
        if (!isMarkedDeleted(internalId)) {
            setFlag(internalId, DELETE_MARK);
        } else {
            throw std::runtime_error("The requested to delete element is already deleted");
        }
    }


    /*
    * Remove the deleted mark of the node.
    */
    void unmarkDeleted(tableint internalId) {
        assert(internalId < cur_element_count_);
        if (isMarkedDeleted(internalId)) {
            unsetFlag(internalId, DELETE_MARK);
        } else {
            throw std::runtime_error("The requested to undelete element is not deleted");
        }
    }


    /*
    * Checks the first 16 bits of the memory to see if the element is marked deleted.
    */
    bool isMarkedDeleted(tableint internalId) const {
        return testFlag(internalId, DELETE_MARK);
    }


    void markRolledback(tableint internalId) {
        assert(internalId < cur_element_count_);
        if (!isMarkedRolledback(internalId)) {
            setFlag(internalId, ROLLBACK_MARK);
        } else {
            throw std::runtime_error("The requested to rollback element is already rolledback");
        }
    }


    void unmarkRolledback(tableint internalId) {
        assert(internalId < cur_element_count_);
        if (isMarkedRolledback(internalId)) {
            unsetFlag(internalId, ROLLBACK_MARK);
        } else {
            throw std::runtime_error("The requested to unrollback element is not rolledback");
        }
    }


    bool isMarkedRolledback(tableint internalId) const {
        return testFlag(internalId, ROLLBACK_MARK);
    }


    unsigned short int getListCount(linklistsizeint * ptr) const {
        return *((unsigned short int *)ptr);
    }


    void setListCount(linklistsizeint * ptr, unsigned short int size) const {
        *((unsigned short int*)(ptr))=*((unsigned short int *)&size);
    }


    /*
    * Adds point. Updates the point if it is already in the index.
    * If replacement of deleted elements is enabled: replaces previously deleted point if any, updating it with new point
    */
    tableint addPoint(
        const VectorView& vector,
        labeltype label,
        bool replace_deleted = false,
        bool replace_on_duplicated = false,
        timestamp created_ts = kInvalidTimestamp
    ) {
        return _addPoint(vector, label, replace_deleted, replace_on_duplicated, created_ts);
    }

    tableint _addPoint(
        const VectorView& vector,
        labeltype label,
        bool replace_deleted = false,
        bool replace_on_duplicated = false,
        timestamp created_ts = kInvalidTimestamp
    ) {
        if ((allow_replace_deleted_ == false) && (replace_deleted == true)) {
            throw std::runtime_error("Replacement of deleted elements is disabled in constructor");
        }

        // lock all operations with element by label
        std::unique_lock <std::mutex> lock_label(getLabelOpMutex(label));
        if (!replace_deleted) {
            return addPointToLevel(vector, label, -1, replace_on_duplicated, created_ts);
        }
        // check if there is vacant place
        tableint internal_id_replaced;
        std::unique_lock <std::mutex> lock_deleted_elements(deleted_elements_lock_);
        bool is_vacant_place = !deleted_elements_.empty();
        if (is_vacant_place) {
            internal_id_replaced = *deleted_elements_.begin();
            deleted_elements_.erase(internal_id_replaced);
        }
        lock_deleted_elements.unlock();

        // if there is no vacant place then add or update point
        // else add point to vacant place
        if (!is_vacant_place) {
            internal_id_replaced = addPointToLevel(vector, label, -1, replace_on_duplicated, created_ts);
        } else {
            // we assume that there are no concurrent operations on deleted element
            labeltype label_replaced = getExternalLabel(internal_id_replaced);
            setExternalLabel(internal_id_replaced, label);

            std::unique_lock <std::mutex> lock_table(getLabelLookupLock());
            getLabelLookup().erase(label_replaced);
            getLabelLookup()[label] = internal_id_replaced;
            lock_table.unlock();
            updatePoint(vector, internal_id_replaced, 1.0, created_ts);
        }
        return internal_id_replaced;
    }

    bool replacePoint(const VectorView& vector, labeltype label, timestamp created_ts = kInvalidTimestamp) {
        // lock all operations with element by label
        std::unique_lock <std::mutex> lock_label(getLabelOpMutex(label));

        std::unique_lock <std::mutex> lock_table(getLabelLookupLock());
        auto search = getLabelLookup().find(label);
        if (search != getLabelLookup().end()) {
            tableint existingInternalId = search->second;
            lock_table.unlock();

            updatePoint(vector, existingInternalId, 1.0, created_ts);
            return true;
        }

        return false;
    }

    void updatePoint(
        const VectorView& vector,
        tableint internalId,
        float updateNeighborProbability,
        timestamp created_ts,
        timestamp deleted_ts = kInvalidTimestamp,
        uint8_t flag = 0
    ) {
        // update the feature vector associated with existing point with new vector
        {
            std::unique_lock <std::mutex> lock(link_list_locks_[internalId]);
            if (sparse_) {
                size_t newDataSize = vector.getDataSize();
                void* sparsePtr = mem_ctx_.allocate(newDataSize);
                if (sparsePtr == nullptr) {
                    throw std::runtime_error("Not enough memory for sparse vector");
                }
                memcpy(sparsePtr, vector.getRawData(), newDataSize);
                void* ptr = *(void**)(get_internal_data(internalId) + data_offset_);
                *(void**)(get_internal_data(internalId) + data_offset_) = sparsePtr;
                allocated_sparse_memory_ += newDataSize;
                if (ptr) {
                    size_t oldDataSize = SparseVectorView::calcDataSize(space_->getType(), ptr);
                    free(ptr);
                    mem_ctx_.releaseMemory(oldDataSize);
                    allocated_sparse_memory_ -= oldDataSize;
                }
            } else {
                memcpy(
                    getDataByInternalId(internalId),
                    vector.getRawData(),
                    data_size_
                );
            }
            _setDeletedTS(internalId, deleted_ts);
            _setCreatedTS(internalId, created_ts);
            resetFlag(internalId, flag);
        }

        int maxLevelCopy = maxlevel_;
        tableint entryPointCopy = enterpoint_node_;
        // If point to be updated is entry point and graph just contains single element then just return.
        if (entryPointCopy == internalId && cur_element_count_ == 1)
            return;

        int elemLevel = getLevel(internalId);
        std::uniform_real_distribution<float> distribution(0.0, 1.0);
        for (int layer = 0; layer <= elemLevel; layer++) {
            std::unordered_set<tableint> sCand;
            std::unordered_set<tableint> sNeigh;
            std::vector<tableint> listOneHop = getConnectionsWithLock(internalId, layer);
            if (listOneHop.size() == 0)
                continue;

            sCand.insert(internalId);

            for (auto&& elOneHop : listOneHop) {
                sCand.insert(elOneHop);

                if (distribution(update_probability_generator_) > updateNeighborProbability)
                    continue;

                sNeigh.insert(elOneHop);

                std::vector<tableint> listTwoHop = getConnectionsWithLock(elOneHop, layer);
                for (auto&& elTwoHop : listTwoHop) {
                    sCand.insert(elTwoHop);
                }
            }

            for (auto&& neigh : sNeigh) {
                // if (neigh == internalId)
                //     continue;

                std::priority_queue<std::pair<float, tableint>, std::vector<std::pair<float, tableint>>, CompareByFirst> candidates;
                size_t size = sCand.find(neigh) == sCand.end() ? sCand.size() : sCand.size() - 1;  // sCand guaranteed to have size >= 1
                size_t elementsToKeep = std::min(ef_construction_, size);
                for (auto&& cand : sCand) {
                    if (cand == neigh)
                        continue;

                    float distance = space_->calcDist(
                        getDataByInternalId(neigh),
                        getDataByInternalId(cand)
                    );
                    if (candidates.size() < elementsToKeep) {
                        candidates.emplace(distance, cand);
                    } else {
                        if (distance < candidates.top().first) {
                            candidates.pop();
                            candidates.emplace(distance, cand);
                        }
                    }
                }

                // Retrieve neighbours using heuristic and set connections.
                getNeighborsByHeuristic2(candidates, layer == 0 ? maxM0_ : maxM_);

                {
                    std::unique_lock <std::mutex> lock(link_list_locks_[neigh]);
                    linklistsizeint *ll_cur;
                    ll_cur = get_linklist_at_level(neigh, layer);
                    size_t candSize = candidates.size();
                    setListCount(ll_cur, candSize);
                    tableint *data = (tableint *) (ll_cur + 1);
                    for (size_t idx = 0; idx < candSize; idx++) {
                        data[idx] = candidates.top().second;
                        candidates.pop();
                    }
                }
            }
        }

        repairConnectionsForUpdate(vector, entryPointCopy, internalId, elemLevel, maxLevelCopy);
    }


    void repairConnectionsForUpdate(
        const VectorView& vector,
        tableint entryPointInternalId,
        tableint dataPointInternalId,
        int dataPointLevel,
        int maxLevel) {
        tableint currObj = entryPointInternalId;
        if (dataPointLevel < maxLevel) {
            float curdist = space_->calcDist(
                vector.getRawData(),
                getDataByInternalId(currObj)
            );
            for (int level = maxLevel; level > dataPointLevel; level--) {
                bool changed = true;
                while (changed) {
                    changed = false;
                    unsigned int *data;
                    std::unique_lock <std::mutex> lock(link_list_locks_[currObj]);
                    data = get_linklist_at_level(currObj, level);
                    int size = getListCount(data);
                    tableint *datal = (tableint *) (data + 1);
#ifdef USE_SSE
                    for (int i = 0; i < size; ++i) {
                        _mm_prefetch(getDataByInternalId(*(datal + i)), _MM_HINT_T0);
                    }
#endif
                    for (int i = 0; i < size; ++i) {
                        tableint cand = datal[i];
                        float d = space_->calcDist(
                            vector.getRawData(),
                            getDataByInternalId(cand)
                        );
                        if (d < curdist) {
                            curdist = d;
                            currObj = cand;
                            changed = true;
                        }
                    }
                }
            }
        }

        if (dataPointLevel > maxLevel)
            throw std::runtime_error("Level of item to be updated cannot be bigger than max level");

        for (int level = dataPointLevel; level >= 0; level--) {
            std::priority_queue<std::pair<float, tableint>, std::vector<std::pair<float, tableint>>, CompareByFirst> topCandidates = searchBaseLayer(
                    currObj, vector, level);

            std::priority_queue<std::pair<float, tableint>, std::vector<std::pair<float, tableint>>, CompareByFirst> filteredTopCandidates;
            while (topCandidates.size() > 0) {
                if (topCandidates.top().second != dataPointInternalId)
                    filteredTopCandidates.push(topCandidates.top());

                topCandidates.pop();
            }

            // Since element_levels_ is being used to get `dataPointLevel`, there could be cases where `topCandidates` could just contains entry point itself.
            // To prevent self loops, the `topCandidates` is filtered and thus can be empty.
            if (filteredTopCandidates.size() > 0) {
                bool epDeleted = isDeletedTSSet(entryPointInternalId);
                if (epDeleted) {
                    filteredTopCandidates.emplace(
                        space_->calcDist(
                            vector.getRawData(),
                            getDataByInternalId(entryPointInternalId)
                        ),
                        entryPointInternalId
                    );
                    if (filteredTopCandidates.size() > ef_construction_)
                        filteredTopCandidates.pop();
                }

                currObj = mutuallyConnectNewElement(vector, dataPointInternalId, filteredTopCandidates, level, true);
            }
        }
    }


    void removePoint(tableint nodeID, timestamp deleted_ts) {
        std::unique_lock <std::mutex> lock(link_list_locks_[nodeID]);
        markDeleted(nodeID);
        if (deleted_ts != kInvalidTimestamp) {
            _setDeletedTS(nodeID, deleted_ts);
            setLinkVersion(nodeID, current_version_);
        }
    }


    std::vector<tableint> getConnectionsWithLock(tableint internalId, int level) {
        std::unique_lock <std::mutex> lock(link_list_locks_[internalId]);
        unsigned int *data = get_linklist_at_level(internalId, level);
        int size = getListCount(data);
        std::vector<tableint> result(size);
        tableint *ll = (tableint *) (data + 1);
        memcpy(result.data(), ll, size * sizeof(tableint));
        return result;
    }


    class resize_error : public std::exception {
    public:
        resize_error(size_t cur_max_elements)
            : std::exception(), cur_max_elements_(cur_max_elements) {}

    public:
        size_t cur_max_elements_ = 0;
    };

    tableint addPointToLevel(
        const VectorView& vector,
        labeltype label,
        int level,
        bool replace_on_duplicated,
        timestamp created_ts,
        timestamp deleted_ts = kInvalidTimestamp,
        uint8_t flag = 0
    ) {
        tableint cur_c = 0;
        {
            // Checking if the element with the same label already exists
            // if so, updating it *instead* of creating a new element.
            std::unique_lock <std::mutex> lock_table(getLabelLookupLock());
            if (replace_on_duplicated) {
                auto search = getLabelLookup().find(label);
                if (search != getLabelLookup().end()) {
                    tableint existingInternalId = search->second;
                    bool needUpdate = false;
                    if (sparse_) {
                        SparseVectorView curVector(space_->getType(), getDataByInternalId(existingInternalId));
                        SparseVectorView inputVector(vector);
                        if (curVector.getNonZeroDim() == inputVector.getNonZeroDim()) {
                            size_t dataSize = inputVector.getDataSize();
                            needUpdate = 0 != memcmp(
                                curVector.getRawData(),
                                inputVector.getRawData(),
                                dataSize
                            );
                        } else {
                            needUpdate = true;
                        }
                    } else {
                        needUpdate = 0 != memcmp(
                            getDataByInternalId(existingInternalId),
                            vector.getRawData(),
                            data_size_
                        );
                    }
                    lock_table.unlock();
                    if (needUpdate) {
                        updatePoint(vector, existingInternalId, 1.0, created_ts);
                    }
                    return existingInternalId;
                }
            }

            if (cur_element_count_ >= max_elements_) {
                throw resize_error(max_elements_);
            }

            cur_c = cur_element_count_;
            cur_element_count_++;
            getLabelLookup()[label] = cur_c;
        }

        std::unique_lock <std::mutex> lock_el(link_list_locks_[cur_c]);
        int curlevel = 0;
        if (level >= 0) {
            curlevel = level;
        } else {
            curlevel = getRandomLevel(mult_);
        }

        std::unique_lock <std::mutex> templock(global_lock_);
        int maxlevelcopy = maxlevel_;
        while (level_counts_.size() <= (size_t)curlevel) {
            level_counts_.emplace_back(0);
        }
        level_counts_[curlevel] ++;
        if (curlevel <= maxlevelcopy) {
            templock.unlock();
        }
        tableint currObj = enterpoint_node_;
        tableint enterpoint_copy = enterpoint_node_;

        setLevel(cur_c, 0);
        resetFlag(cur_c, flag);

        // Initialisation of the data and label
        memcpy(getExternalLabeLp(cur_c), &label, sizeof(labeltype));
        // Initialisation of the create_ts and deleted_ts
        memcpy(getCreateTS(cur_c), &created_ts, sizeof(timestamp));
        memcpy(getDeletedTS(cur_c), &deleted_ts, sizeof(timestamp));
        // Initialization of the version
        initLinkVersion(cur_c);
        memset(get_linklist0(cur_c), 0, size_links_level0_);
        if (sparse_) {
            size_t newDataSize = vector.getDataSize();
            void** dstPtr = (void**)(get_internal_data(cur_c) + data_offset_);
            *dstPtr = nullptr;
            void* sparsePtr = mem_ctx_.allocate(newDataSize);
            if (sparsePtr == nullptr) {
                throw std::runtime_error("Not enough memory for sparse vector");
            }
            memcpy(sparsePtr, vector.getRawData(), newDataSize);
            *dstPtr = sparsePtr;
            allocated_sparse_memory_ += newDataSize;
        } else {
            memcpy(getDataByInternalId(cur_c), vector.getRawData(), data_size_);
        }

        if (curlevel) {
            linkLists_[cur_c] = (char*)mem_ctx_.allocate(size_links_per_element_ * curlevel + 1, true);
            if (linkLists_[cur_c] == nullptr)
                throw std::runtime_error("Not enough memory for link list of new node");
        }
        setLevel(cur_c, curlevel);

        if ((signed)currObj != -1) {
            if (curlevel < maxlevelcopy) {
                float curdist = space_->calcDist(
                    vector.getRawData(),
                    getDataByInternalId(currObj)
                );
                for (int level = maxlevelcopy; level > curlevel; level--) {
                    bool changed = true;
                    while (changed) {
                        changed = false;
                        unsigned int *data;
                        std::unique_lock <std::mutex> lock(link_list_locks_[currObj]);
                        data = get_linklist(currObj, level);
                        int size = getListCount(data);

                        tableint *datal = (tableint *) (data + 1);
                        for (int i = 0; i < size; i++) {
                            tableint cand = datal[i];
                            if (cand < 0 || cand > max_elements_)
                                throw std::runtime_error("cand error");
                            float d = space_->calcDist(
                                vector.getRawData(),
                                getDataByInternalId(cand)
                            );
                            if (d < curdist) {
                                curdist = d;
                                currObj = cand;
                                changed = true;
                            }
                        }
                    }
                }
            }

            bool epDeleted = isDeletedTSSet(enterpoint_copy);
            for (int level = std::min(curlevel, maxlevelcopy); level >= 0; level--) {
                if (level > maxlevelcopy || level < 0)  // possible?
                    throw std::runtime_error("Level error");

                std::priority_queue<std::pair<float, tableint>, std::vector<std::pair<float, tableint>>, CompareByFirst> top_candidates = searchBaseLayer(
                        currObj, vector, level);
                if (epDeleted) {
                    top_candidates.emplace(
                        space_->calcDist(
                            vector.getRawData(),
                            getDataByInternalId(enterpoint_copy)
                        ),
                        enterpoint_copy
                    );
                    if (top_candidates.size() > ef_construction_)
                        top_candidates.pop();
                }
                currObj = mutuallyConnectNewElement(vector, cur_c, top_candidates, level, false);
            }
        } else {
            // Do nothing for the first element
            enterpoint_node_ = 0;
            maxlevel_ = curlevel;
        }

        // Releasing lock for the maximum level
        if (curlevel > maxlevelcopy) {
            enterpoint_node_ = cur_c;
            maxlevel_ = curlevel;
        }

        return cur_c;
    }


    tableint reservePoint(uint8_t flag) {
        tableint cur_c = 0;
        {
            std::unique_lock <std::mutex> lock_table(getLabelLookupLock());
            if (cur_element_count_ >= max_elements_) {
                throw resize_error(max_elements_);
            }
            cur_c = cur_element_count_;
            cur_element_count_++;
        }

        std::unique_lock <std::mutex> lock_el(link_list_locks_[cur_c]);
        int curlevel = 0;
        {
            std::unique_lock <std::mutex> templock(global_lock_);
            while (level_counts_.size() <= (size_t)curlevel) {
                level_counts_.emplace_back(0);
            }
            level_counts_[curlevel] ++;
        }

        setLevel(cur_c, curlevel);
        resetFlag(cur_c, flag);

        // Initialisation of the data and label
        memset(getExternalLabeLp(cur_c), 0, sizeof(labeltype));
        memset(getDataByInternalId(cur_c), 0, data_size_);

        // Initialisation of the create_ts and deleted_ts
        memset(getCreateTS(cur_c), 0, sizeof(timestamp));
        memset(getDeletedTS(cur_c), 0, sizeof(timestamp));
        // Initialization of the version
        setLinkVersion(cur_c, current_version_);

        memset(get_linklist0(cur_c), 0, size_links_level0_);

        return cur_c;
    }


    std::priority_queue<std::tuple<float, labeltype>>
    searchKnn(
        const VectorView& vector,
        size_t k,
        const std::set<tableint>& createdNodeIDSet,
        const std::set<tableint>& deletedNodeIDSet,
        timestamp trans_ts,
        BaseFilterFunctor* isIdAllowed = nullptr
    ) const {
        std::priority_queue<std::tuple<float, labeltype>> result;
        if (cur_element_count_ == 0) return result;

        tableint currObj = enterpoint_node_;
        float curdist = space_->calcDist(
            vector.getRawData(),
            getDataByInternalId(enterpoint_node_)
        );

        for (int level = maxlevel_; level > 0; level--) {
            bool changed = true;
            while (changed) {
                changed = false;
                unsigned int *data;

                data = (unsigned int *) get_linklist(currObj, level);
                int size = getListCount(data);
                metric_hops++;
                metric_distance_computations+=size;

                tableint *datal = (tableint *) (data + 1);
                for (int i = 0; i < size; i++) {
                    tableint cand = datal[i];
                    if (cand < 0 || cand > max_elements_)
                        throw std::runtime_error("cand error");
                    float d = space_->calcDist(
                        vector.getRawData(),
                        getDataByInternalId(cand)
                    );

                    if (d < curdist) {
                        curdist = d;
                        currObj = cand;
                        changed = true;
                    }
                }
            }
        }

        std::priority_queue<std::pair<float, tableint>, std::vector<std::pair<float, tableint>>, CompareByFirst> top_candidates;
        bool bare_bone_search = !num_deleted_ && !isIdAllowed;
        if (bare_bone_search) {
            top_candidates = searchBaseLayerST<true>(
                    currObj, vector, std::max(ef_, k),
                    createdNodeIDSet, deletedNodeIDSet, trans_ts, isIdAllowed, nullptr);
        } else {
            top_candidates = searchBaseLayerST<false>(
                    currObj, vector, std::max(ef_, k),
                    createdNodeIDSet, deletedNodeIDSet, trans_ts, isIdAllowed, nullptr);
        }

        while (top_candidates.size() > k) {
            top_candidates.pop();
        }
        while (top_candidates.size() > 0) {
            std::pair<float, tableint> rez = top_candidates.top();
            result.push(std::tuple<float, labeltype>(rez.first, getExternalLabel(rez.second)));
            top_candidates.pop();
        }
        return result;
    }


    std::vector<std::pair<float, labeltype >>
    searchStopConditionClosest(
        const VectorView& vector,
        BaseSearchStopCondition& stop_condition,
        const std::set<tableint>& createdNodeIDSet,
        const std::set<tableint>& deletedNodeIDSet,
        timestamp trans_ts,
        BaseFilterFunctor* isIdAllowed = nullptr) const {
        std::vector<std::pair<float, labeltype >> result;
        if (cur_element_count_ == 0) return result;

        tableint currObj = enterpoint_node_;
        float curdist = space_->calcDist(
            vector.getRawData(),
            getDataByInternalId(enterpoint_node_)
        );

        for (int level = maxlevel_; level > 0; level--) {
            bool changed = true;
            while (changed) {
                changed = false;
                unsigned int *data;

                data = (unsigned int *) get_linklist(currObj, level);
                int size = getListCount(data);
                metric_hops++;
                metric_distance_computations+=size;

                tableint *datal = (tableint *) (data + 1);
                for (int i = 0; i < size; i++) {
                    tableint cand = datal[i];
                    if (cand < 0 || cand > max_elements_)
                        throw std::runtime_error("cand error");
                    float d = space_->calcDist(
                        vector.getRawData(),
                        getDataByInternalId(cand)
                    );

                    if (d < curdist) {
                        curdist = d;
                        currObj = cand;
                        changed = true;
                    }
                }
            }
        }

        std::priority_queue<std::pair<float, tableint>, std::vector<std::pair<float, tableint>>, CompareByFirst> top_candidates;
        top_candidates = searchBaseLayerST<false>(currObj, vector, 0,
                createdNodeIDSet, deletedNodeIDSet, trans_ts, isIdAllowed, &stop_condition);

        size_t sz = top_candidates.size();
        result.resize(sz);
        while (!top_candidates.empty()) {
            result[--sz] = top_candidates.top();
            top_candidates.pop();
        }

        stop_condition.filter_results(result);

        return result;
    }


    std::priority_queue<std::tuple<float, labeltype>>
    searchKnnBF(
        const VectorView& vector,
        size_t k,
        const std::set<tableint>& createdNodeIDSet,
        const std::set<tableint>& deletedNodeIDSet,
        timestamp trans_ts,
        BaseFilterFunctor* isIdAllowed = nullptr
    ) const {
        std::priority_queue<std::tuple<float, labeltype>> result;
        if (cur_element_count_ == 0) return result;

        bool bare_bone_search = !num_deleted_ && !isIdAllowed;
        float lowBound = std::numeric_limits<float>::max();
        auto curCount = cur_element_count_.load();
        for (tableint cur = 0; cur < curCount; ++cur) {
            if (((bare_bone_search) ||
                 ((!isDeletedTSSet(cur)) &&
                  ((!isIdAllowed) || (*isIdAllowed)(getExternalLabel(cur))))) &&
                isVisible(trans_ts, cur, createdNodeIDSet, deletedNodeIDSet)) {
                const char* data = getDataByInternalId(cur);
                float dist = space_->calcDist(
                    vector.getRawData(),
                    data
                );
                if (lowBound > dist) {
                    result.push(std::tuple<float, labeltype>(dist, getExternalLabel(cur)));
                    if (result.size() > k) {
                        result.pop();
                        lowBound = std::get<0>(result.top());
                    }
                }
            }
        }
        return result;
    }


    void checkIntegrity() {
        int connections_checked = 0;
        std::vector <int > inbound_connections_num(cur_element_count_, 0);
        for (size_t i = 0; i < cur_element_count_; i++) {
            uint16_t level = getLevel(i);
            for (int l = 0; l <= level; l++) {
                linklistsizeint *ll_cur = get_linklist_at_level(i, l);
                int size = getListCount(ll_cur);
                tableint *data = (tableint *) (ll_cur + 1);
                std::unordered_set<tableint> s;
                for (int j = 0; j < size; j++) {
                    assert(data[j] < cur_element_count_);
                    assert(data[j] != i);
                    inbound_connections_num[data[j]]++;
                    s.insert(data[j]);
                    connections_checked++;
                }
                assert((int)s.size() == size);
            }
        }
        if (cur_element_count_ > 1) {
            int min1 = inbound_connections_num[0], max1 = inbound_connections_num[0];
            for (size_t i=0; i < cur_element_count_; i++) {
                assert(inbound_connections_num[i] > 0);
                min1 = std::min(inbound_connections_num[i], min1);
                max1 = std::max(inbound_connections_num[i], max1);
            }
            std::cout << "Min inbound: " << min1 << ", Max inbound:" << max1 << "\n";
        }
        std::cout << "integrity ok, checked " << connections_checked << " connections\n";
    }


    std::vector<size_t>
    countUnreachableVectors() {
        std::vector<size_t> result;
        tableint currObj = enterpoint_node_;
        std::vector<tableint> start_points;
        start_points.push_back(currObj);
        std::vector<bool> visited;
        for (int level = maxlevel_; level >= 0; level--) {
            visited = std::vector<bool>(cur_element_count_, false);
            std::vector<tableint> touched;
            for (auto start_point : start_points) {
                if (visited[start_point])
                    continue;
                std::queue<tableint> q;
                q.push(start_point);
                visited[start_point] = true;
                if (level > 0)
                    touched.push_back(start_point);
                while (!q.empty()) {
                    tableint j = q.front();
                    q.pop();
                    unsigned int* data;
                    data = (unsigned int*)get_linklist_at_level(j, level);
                    size_t size = getListCount((linklistsizeint*)data);
                    tableint* datal = (tableint*)(data + 1);
                    for (size_t k = 0; k < size; k++) {
                        tableint cand = datal[k];
                        if (!visited[cand]) {
                            visited[cand] = true;
                            q.push(cand);
                            if (level > 0)
                                touched.push_back(cand);
                        }
                    }
                }
            }
            start_points = touched;

            size_t count = 0;
            for (tableint i = 0; i < cur_element_count_; ++i) {
                if (getLevel(i) >= level) {
                    if (!visited[i]) {
                        count++;
                    }
                }
            }
            result.push_back(count);
        }
        return result;
    }


    // get those unreachable vectors at the base layer after index building
    // only be called after index building
    std::vector<tableint>
    findUnreachableVectors() {
        tableint currObj = enterpoint_node_;
        std::vector<tableint> start_points;
        start_points.push_back(currObj);
        std::vector<bool> visited;
        std::vector<tableint> unreached;
        for (int level = maxlevel_; level >= 0; level--) {
            visited = std::vector<bool>(cur_element_count_, false);
            std::vector<tableint> touched;
            for (auto start_point : start_points) {
                if (visited[start_point])
                    continue;
                std::queue<tableint> q;
                q.push(start_point);
                visited[start_point] = true;
                if (level > 0)
                    touched.push_back(start_point);
                while (!q.empty()) {
                    tableint j = q.front();
                    q.pop();
                    unsigned int* data;
                    data = (unsigned int*)get_linklist_at_level(j, level);
                    size_t size = getListCount((linklistsizeint*)data);
                    tableint* datal = (tableint*)(data + 1);
                    for (size_t k = 0; k < size; k++) {
                        tableint cand = datal[k];
                        if (!visited[cand]) {
                            visited[cand] = true;
                            q.push(cand);
                            if (level > 0)
                                touched.push_back(cand);
                        }
                    }
                }
            }
            start_points = touched;

            for (tableint i = 0; i < cur_element_count_; ++i) {
                if (getLevel(i) >= level) {
                    if (!visited[i]) {
                        if (level > 0) {
                            // for upper level, directly add edges since nodes num is usually small and
                            // fast to search its neighbors
                            repairGraphConnectivity(i, level);
                        } else {
                            // for base level, collect the unreachable nodes and repair them concurrently
                            unreached.push_back(i);
                        }
                    }
                }
            }
        }
        return unreached;
    }


    // add some edges for those unreachable vectors to improve graph connectivity
    // only call this method after index building
    void
    repairGraphConnectivity(tableint cur_c, int level = 0) {
        size_t m_max = level ? maxM_ : maxM0_;
        tableint currObj = enterpoint_node_;

        char* curData = getDataByInternalId(cur_c);
        float curdist = space_->calcDist(
            curData,
            getDataByInternalId(currObj)
        );

        for (int level_above = maxlevel_; level_above > level; level_above--) {
            bool changed = true;
            while (changed) {
                changed = false;
                unsigned int* data;
                // do not a lock here, since upper layer will not be modified
                data = (unsigned int*)get_linklist(currObj, level_above);
                int size = getListCount(data);
                tableint* datal = (tableint*)(data + 1);
#if defined(USE_SSE)
                for (int i = 0; i < size; ++i) {
                    _mm_prefetch(getDataByInternalId(datal[i]), _MM_HINT_T0);
                }
#endif
                for (int i = 0; i < size; i++) {
                    tableint cand = datal[i];
                    if (cand < 0 || cand > max_elements_)
                        throw std::runtime_error("cand error");
                    float d = space_->calcDist(
                        curData,
                        getDataByInternalId(cand)
                    );

                    if (d < curdist) {
                        curdist = d;
                        currObj = cand;
                        changed = true;
                    }
                }
            }
        }
        VectorView vector;
        if (sparse_) {
            SparseVectorView sparse(
                space_->getType(), curData);
            vector = sparse;
        } else {
            DenseVectorView dense(
                space_->getType(), space_->getDim(), curData);
            vector = dense;
        }
        std::priority_queue<std::pair<float, tableint>, std::vector<std::pair<float, tableint>>, CompareByFirst>
            candidates = searchBaseLayer(currObj, vector, level);

        // get sorted id
        std::vector<tableint> top_candidate_ids(candidates.size());
        for (int i = static_cast<int>(candidates.size() - 1); i >= 0; i--) {
            top_candidate_ids[i] = candidates.top().second;
            candidates.pop();
        }
        size_t add_count = 0;
        for (auto cand_id : top_candidate_ids) {
            // skip same element
            if (cand_id == cur_c) {
                continue;
            }

            // try to connect candidate to the element
            // add an edge if there is space
            std::unique_lock<std::mutex> lock(link_list_locks_[cand_id]);
            linklistsizeint* ll_cand = get_linklist_at_level(cand_id, level);
            size_t size = getListCount(ll_cand);
            tableint* data_cand = (tableint*)(ll_cand + 1);
            if (size < m_max) {
                data_cand[size] = cur_c;
                setListCount(ll_cand, size + 1);
                add_count++;
            }
            // do not add too much? If we already have m_max nodes connecting to the element
            if (add_count >= m_max) {
                break;
            }
        }
    }


    void repairUnreachable() {
        auto unreached = findUnreachableVectors();
        for (auto cur_c : unreached) {
            repairGraphConnectivity(cur_c);
        }
    }

protected:
    void _allocMemory(size_t new_max_elements, bool setZero = false) {
        if (!data_level0_segments_.reserve(new_max_elements, setZero)) {
            throw std::runtime_error("Not enough memory for data level0 segments");
        }
        if (linkLists_capacity_ < new_max_elements) {
            char** new_linkLists = nullptr;
            size_t old_size = 0;
            size_t new_size = 0;
            if (nullptr == linkLists_) {
                new_size = sizeof(char*) * new_max_elements;
                new_linkLists = (char**)mem_ctx_.allocate(new_size);
            } else {
                old_size = sizeof(char*) * linkLists_capacity_;
                new_size = sizeof(char*) * new_max_elements;
                new_linkLists = (char**)mem_ctx_.reallocate(linkLists_, old_size, new_size, true);
            }
            if (new_linkLists == nullptr) {
                throw std::runtime_error("Not enough memory for link lists");
            }
            linkLists_ = new_linkLists;
            linkLists_capacity_ = new_max_elements;
        }
        if (kStorageV0 == storage_format_) {
            if (element_levels_.size() < new_max_elements) {
                size_t require_size = sizeof(uint16_t) * (new_max_elements - element_levels_.size());
                mem_ctx_.reserveMemory(require_size);
                try {
                    element_levels_.resize(new_max_elements);
                } catch (...) {
                    mem_ctx_.releaseMemory(require_size);
                    throw AllocError(require_size, false);
                }
            }
        }
        if (link_list_locks_.size() < new_max_elements) {
            size_t require_size = sizeof(std::mutex) * (new_max_elements - link_list_locks_.size());
            mem_ctx_.reserveMemory(require_size);
            try {
                std::vector<std::mutex>(new_max_elements).swap(link_list_locks_);
            } catch (...) {
                mem_ctx_.releaseMemory(require_size);
                throw AllocError(require_size, false);
            }
        }
        max_elements_ = new_max_elements;
    }

    typedef tableint getLinkVersionFunc(const HierarchicalNSW*, tableint);

    static inline tableint getLinkVersionV0(const HierarchicalNSW*, tableint) {
        static tableint s_version = 0;
        return s_version;
    }

    static inline tableint getLinkVersionV1(const HierarchicalNSW* index, tableint internal_id) {
        return  *(tableint*)(index->get_internal_data(internal_id) + index->version_offset_);
    }

    getLinkVersionFunc* get_link_ver_func_ = getLinkVersionV1;

    typedef void setLinkVersionFunc(HierarchicalNSW*, tableint, tableint);

    static inline void setLinkVersionV0(HierarchicalNSW*, tableint, tableint) {
    }

    static inline void setLinkVersionV1(HierarchicalNSW* index, tableint internal_id, tableint version) {
        tableint& old_version =
            *(tableint*)(index->get_internal_data(internal_id) + index->version_offset_);
        if (old_version <= index->duration_version_) {
            ++(index->dirty_count_);
        }
        old_version = version;
    }

    setLinkVersionFunc* set_link_ver_func_ = setLinkVersionV1;

    typedef void initLinkVersionFunc(HierarchicalNSW*, tableint);

    static inline void initLinkVersionV0(HierarchicalNSW*, tableint) {
    }

    static inline void initLinkVersionV1(HierarchicalNSW* index, tableint internal_id) {
        *(tableint*)(index->get_internal_data(internal_id) + index->version_offset_) = 0;
    }

    initLinkVersionFunc* init_link_ver_func_ = initLinkVersionV1;

    typedef uint16_t getLevelFunc(const HierarchicalNSW*, tableint);

    static inline uint16_t getLevelV0(const HierarchicalNSW* index, tableint internal_id) {
        return index->element_levels_[internal_id];
    }

    static inline uint16_t getLevelV1(const HierarchicalNSW* index, tableint internal_id) {
        return  *(uint16_t*)(index->get_internal_data(internal_id) + index->level_offset_);
    }

    getLevelFunc* get_level_func_ = getLevelV1;

    typedef void setLevelFunc(HierarchicalNSW*, tableint, uint16_t);

    static inline void setLevelV0(HierarchicalNSW* index, tableint internal_id, uint16_t level) {
        index->element_levels_[internal_id] = level;
    }

    static inline void setLevelV1(HierarchicalNSW* index, tableint internal_id, uint16_t level) {
        *(uint16_t*)(index->get_internal_data(internal_id) + index->level_offset_) = level;
    }

    setLevelFunc* set_level_func_ = setLevelV1;

    /*
    * Update deleted_ts to specified, does NOT really change the current graph.
    */
    void _setDeletedTS(tableint internalId, timestamp deleted_ts) {
        assert(internalId < cur_element_count_);
        timestamp *ts = getDeletedTS(internalId);
        if (0 == (*ts)) {
            // Update deleted timestamp
            *ts = deleted_ts;
            num_deleted_ += 1;
            if (allow_replace_deleted_) {
                std::unique_lock <std::mutex> lock_deleted_elements(deleted_elements_lock_);
                deleted_elements_.insert(internalId);
            }
        } else {
            throw std::runtime_error("The requested to delete element is already deleted");
        }
    }


    void _setCreatedTS(tableint internalId, timestamp created_ts) {
        assert(internalId < cur_element_count_);
        timestamp *ts = getCreateTS(internalId);
        *ts = created_ts;
    }
};
}  // namespace hnswlib
