#pragma once

#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <unordered_map>

#include "sketch/macro.h"

namespace sketch {

class StickySamplingSketch {
 public:
  using ElementType = int64_t;
  using CounterType = uint64_t;

  struct Parameters {
    double s;
    double eps;
    double delta;
  };

  explicit StickySamplingSketch(Parameters params) {
    t_ = std::ceil(std::log(1 / (params.s * params.delta)) / params.eps);
  }

  void Add(const ElementType& elem) {
    ++n_;
    std::unordered_map<int64_t, uint64_t>::iterator it = cnt_.find(elem);
    if (it != cnt_.end()) {
      ++(it->second);
    } else if (std::rand() % r_ == 0) {
      cnt_[elem] = 1;
    }

    if (n_ == 2 * t_ * r_) {
      for (it = cnt_.begin(); it != cnt_.end();) {
        while (it->second > 0 && (std::rand() % 2 == 0)) {
          it->second--;
        }
        if (it->second == 0) {
          it = cnt_.erase(it);
        } else {
          ++it;
        }
      }
      r_ *= 2;
    }
  }

  CounterType Estimate(const ElementType& elem) const {
    std::unordered_map<int64_t, uint64_t>::const_iterator it = cnt_.find(elem);
    if (it != cnt_.end()) {
      return it->second;
    }
    return 0;
  }

 private:
  std::unordered_map<int64_t, uint64_t> cnt_;
  uint64_t t_, r_ = 1, n_ = 0;
};

}  // namespace sketch
