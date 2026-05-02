#pragma once

#include <cstdint>
#include <cstring>
#include <unordered_map>
#include <vector>

#include "sketch/macro.h"

namespace sketch {

class MisraGriesSketch {
 public:
  using ElementType = int64_t;
  using CounterType = uint64_t;

  struct Parameters {
    uint64_t memory_limit_bytes;
  };

  explicit MisraGriesSketch(Parameters params) {
    k_ = static_cast<size_t>(params.memory_limit_bytes / sizeof(int64_t));
    if (k_ == 0) {
      k_ = 1;
    }
  }

  void Append(const ElementType& value) {
    std::unordered_map<int64_t, uint64_t>::iterator it = cnt_.find(value);
    if (it != cnt_.end()) {
      ++(it->second);
    } else if (cnt_.size() < k_) {
      cnt_[value] = 1;
    } else {
      for (it = cnt_.begin(); it != cnt_.end();) {
        if (it->second > 0) {
          --(it->second);
        }
        if (it->second == 0) {
          it = cnt_.erase(it);
        } else {
          ++it;
        }
      }
    }
  }

  std::unordered_map<ElementType, CounterType> Candidates() const { return cnt_; }

  CounterType Estimate(const ElementType& value) {
    std::unordered_map<int64_t, uint64_t>::iterator it = cnt_.find(value);
    if (it != cnt_.end()) {
      return it->second;
    }
    return 0;
  }

  std::vector<uint8_t> ToBytes() const {
    uint32_t kk = static_cast<uint32_t>(k_);
    uint32_t nn = static_cast<uint32_t>(cnt_.size());

    std::vector<uint8_t> res;
    res.resize(2 * sizeof(uint32_t) + cnt_.size() * (sizeof(uint64_t) + sizeof(int64_t)));
    std::memcpy(res.data(), &kk, sizeof(uint32_t));
    std::memcpy(res.data() + 4, &nn, sizeof(uint32_t));

    size_t off = 8;
    for (auto [k, v] : cnt_) {
      std::memcpy(res.data() + off, &v, sizeof(int64_t));
      off += sizeof(int64_t);
      std::memcpy(res.data() + off, &k, sizeof(uint64_t));
      off += sizeof(uint64_t);
    }
    return res;
  }

  static MisraGriesSketch FromBytes(const std::vector<uint8_t>& bytes) {
    size_t off = 0;
    uint32_t kk = 0, nn = 0;
    std::memcpy(&kk, bytes.data(), sizeof(uint32_t));
    off += sizeof(uint32_t);

    std::memcpy(&nn, bytes.data() + off, sizeof(uint32_t));
    off += sizeof(uint32_t);

    Parameters p{static_cast<uint64_t>(kk) * sizeof(double)};
    MisraGriesSketch res(p);
    res.k_ = static_cast<size_t>(kk);

    for (size_t i = 0; i < nn; i++) {
      int64_t v = 0;
      uint64_t k = 0;
      std::memcpy(&v, bytes.data() + off, sizeof(int64_t));
      off += sizeof(int64_t);
      std::memcpy(&k, bytes.data() + off, sizeof(uint64_t));
      off += sizeof(uint64_t);

      res.cnt_[k] = v;
    }
    return res;
  }

 private:
  std::unordered_map<int64_t, uint64_t> cnt_;
  size_t k_;
};

}  // namespace sketch
