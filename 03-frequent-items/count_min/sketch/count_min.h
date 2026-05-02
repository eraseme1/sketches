#pragma once

#include <cstdint>
#include <vector>

#include "sketch/macro.h"

namespace sketch {

class CountMinSketch {
 public:
  using ElementType = int64_t;
  using CounterType = int64_t;

  struct Parameters {
    uint64_t buffers_count;
    uint64_t buffer_size;
  };

  explicit CountMinSketch(Parameters params) {
    d_ = params.buffers_count;
    w_ = params.buffer_size;
    cnt_.resize(d_, std::vector<int64_t>(w_, 0));
  }

  void Add(const ElementType& elem, CounterType weight) {
    uint64_t h = Fmix64(elem);
    for (uint64_t i = 0; i < d_; i++) {
      uint64_t j = (h + Fmix64(102109091 * i)) % w_;
      cnt_[i][j] += weight;
    }
  }

  CounterType Estimate(const ElementType& elem) const {
    int64_t res = INT64_MAX;
    uint64_t h = Fmix64(elem);
    for (uint64_t i = 0; i < d_; i++) {
      uint64_t j = (h + Fmix64(102109091 * i)) % w_;
      res = std::min(cnt_[i][j], res);
    }
    return res;
  }

 private:
  uint64_t d_, w_;
  std::vector<std::vector<int64_t>> cnt_;
  uint64_t Fmix64(int64_t y) const {
    uint64_t x = static_cast<uint64_t>(y);
    x ^= x >> 32;
    x *= 0xff51afd7ed558ccd;
    x ^= x >> 32;
    x *= 0xc4ceb9fe1a85ec53;
    x ^= x >> 32;
    return x;
  }
};

}  // namespace sketch
