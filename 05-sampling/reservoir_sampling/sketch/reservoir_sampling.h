#pragma once

#include <cstdint>
#include <cstring>
#include <random>
#include <vector>

#include "sketch/macro.h"

namespace sketch {

class ReservoirSampling {
 public:
  struct Parameters {
    uint64_t k;
    uint64_t seed;
  };

  explicit ReservoirSampling(Parameters params) {
    k_ = params.k;
    cnt_ = 0;
    seed_ = params.seed;
    rd_.seed(seed_);
    a_.resize(k_, 0);
  }

  void Add(int64_t value) {
    if (cnt_ < k_) {
      a_[cnt_] = value;
      cnt_++;
    } else {
      uint64_t j = rd_() % cnt_;
      if (j < k_) {
        a_[j] = value;
      }
      cnt_++;
    }
  }

  std::vector<int64_t> Sample() const { return std::vector<int64_t>(a_.begin(), a_.begin() + std::min(k_, cnt_)); }

  std::vector<uint8_t> Serialize() const {
    uint64_t cnt = cnt_;
    std::vector<uint8_t> res;
    res.resize(sizeof(uint64_t) + a_.size() * sizeof(int64_t));
    std::memcpy(res.data(), &cnt, sizeof(uint64_t));
    size_t off = 8;
    for (int64_t m : a_) {
      std::memcpy(res.data() + off, &m, sizeof(int64_t));
      off += sizeof(int64_t);
    }
    return res;
  }

  static ReservoirSampling Deserialize(const std::vector<uint8_t>& bytes, uint64_t k, uint64_t seed) {
    size_t off = 0;
    uint64_t cnt = 0;
    std::memcpy(&cnt, bytes.data() + off, sizeof(uint64_t));
    off += sizeof(uint64_t);

    Parameters p{k, seed};
    ReservoirSampling res(p);
    res.cnt_ = cnt;
    for (size_t i = 0; i < k; i++) {
      std::memcpy(&res.a_[i], bytes.data() + off + i * sizeof(int64_t), sizeof(int64_t));
    }
    return res;
  }

 private:
  uint64_t k_, seed_, cnt_;
  std::mt19937_64 rd_;
  std::vector<int64_t> a_;
};

}  // namespace sketch
