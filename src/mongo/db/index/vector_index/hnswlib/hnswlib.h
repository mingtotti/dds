#pragma once

// https://github.com/nmslib/hnswlib/pull/508
// This allows others to provide their own error stream (e.g. RcppHNSW)
#ifndef HNSWLIB_ERR_OVERRIDE
  #define HNSWERR std::cerr
#else
  #define HNSWERR HNSWLIB_ERR_OVERRIDE
#endif

#include "mongo/db/index/vector_index/util/hardware.h"
#include "mongo/db/index/vector_index/space/space.h"
#include "mongo/db/index/vector_index/quantizer/quantizer.h"

#include <queue>
#include <vector>
#include <iostream>
#include <cstring>
#include <limits>
#include <set>
#include <mutex>
#include <unordered_map>

namespace hnswlib {
typedef unsigned int tableint;
typedef unsigned long long timestamp;
constexpr timestamp kInvalidTimestamp = 0;
constexpr timestamp kMinTimestamp = 1;
constexpr timestamp kMaxTimestamp = std::numeric_limits<timestamp>::max();
typedef size_t labeltype;

// This can be extended to store state for filtering (e.g. from a std::set)
class BaseFilterFunctor {
 public:
    virtual bool operator()(hnswlib::labeltype id) { return true; }
    virtual ~BaseFilterFunctor() {};
};

class LabelFilterFunctor : public BaseFilterFunctor {
public:
    LabelFilterFunctor() {}
    bool operator()(hnswlib::labeltype id) override {
        return filterSet_.count(id) == 0;
    }
    ~LabelFilterFunctor() override {}
    void addFilteredLabel(hnswlib::labeltype id) {
        filterSet_.insert(id);
    }
private:
    std::set<hnswlib::labeltype> filterSet_;
};

template<typename dist_t>
class BaseSearchStopCondition {
 public:
    virtual void add_point_to_result(labeltype label, const void *datapoint, dist_t dist) = 0;

    virtual void remove_point_from_result(labeltype label, const void *datapoint, dist_t dist) = 0;

    virtual bool should_stop_search(dist_t candidate_dist, dist_t lowerBound) = 0;

    virtual bool should_consider_candidate(dist_t candidate_dist, dist_t lowerBound) = 0;

    virtual bool should_remove_extra() = 0;

    virtual void filter_results(std::vector<std::pair<dist_t, labeltype >> &candidates) = 0;

    virtual ~BaseSearchStopCondition() {}
};

template <typename T>
class pairGreater {
 public:
    bool operator()(const T& p1, const T& p2) {
        return p1.first > p2.first;
    }
};

template<typename T>
static void writeBinaryPOD(std::ostream &out, const T &podRef) {
    out.write((char *) &podRef, sizeof(T));
}

template<typename T>
static void readBinaryPOD(std::istream &in, T &podRef) {
    in.read((char *) &podRef, sizeof(T));
}


class HNSWLabelManager {
public:
    static const tableint MAX_LABEL_OPERATION_LOCKS = 65536;

    HNSWLabelManager()
        : label_op_locks_(MAX_LABEL_OPERATION_LOCKS) {}

    ~HNSWLabelManager() = default;

    inline std::mutex& getLabelOpMutex(labeltype label) const {
        // calculate hash
        size_t lock_id = label & (MAX_LABEL_OPERATION_LOCKS - 1);
        return label_op_locks_[lock_id];
    }

    inline void setLabel(labeltype label, tableint internalId) {
        std::unique_lock <std::mutex> lock_label(getLabelOpMutex(label));
        std::unique_lock <std::mutex> lock_table(label_lookup_lock);
        label_lookup_[label] = internalId;
    }

    inline tableint getInternalId(labeltype label) {
        std::unique_lock<std::mutex> lock_table(label_lookup_lock);
        auto search = label_lookup_.find(label);
        if (search == label_lookup_.end()) {
            throw std::runtime_error("Label not found");
        }
        return search->second;
    }

    inline std::mutex& getLabelLookupLock() {
        return label_lookup_lock;
    }

    inline std::vector<std::mutex>& getLabelOpLocks() {
        return label_op_locks_;
    }

    inline std::unordered_map<labeltype, tableint>& getLabelLookup() {
        return label_lookup_;
    }

protected:
    // Locks operations with element by label value
    mutable std::vector<std::mutex> label_op_locks_;

    // lock for label_lookup_
    mutable std::mutex label_lookup_lock;
    std::unordered_map<labeltype, tableint> label_lookup_;
};

}  // namespace hnswlib

#include "mongo/db/index/vector_index/hnswlib/hnswalg.h"
