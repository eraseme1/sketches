#pragma once

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <set>
#include <vector>

#include "sketch/macro.h"
namespace sketch {

class DistinctSketch {
 public:
  struct Parameters {
    uint64_t memory_limit_bytes;
  };

  DistinctSketch(Parameters params) { Bim(params.memory_limit_bytes); }

  void Append(int64_t value) {
    double h = Hash(value);
    if (mins_.count(h) > 0) {
      return;
    }
    if (mins_.size() < k_) {
      mins_.insert(h);
    } else {
      double mx = *mins_.rbegin();
      if (h < mx) {
        mins_.erase(--mins_.end());
        mins_.insert(h);
      }
    }
  }

  double Estimate() const {
    if (mins_.empty()) {
      return 0;
    }
    double mx = *mins_.rbegin();
    if (mins_.size() < k_) {
      return static_cast<double>(mins_.size());
    }
    return static_cast<double>(k_ - 1) / mx;
  }

  std::vector<uint8_t> ToBytes() const {
    uint32_t kk = static_cast<uint32_t>(k_);
    uint32_t nn = static_cast<uint32_t>(mins_.size());

    std::vector<uint8_t> res;
    res.resize(2 * sizeof(uint32_t) + mins_.size() * sizeof(double));
    std::memcpy(res.data(), &kk, sizeof(uint32_t));
    std::memcpy(res.data() + 4, &nn, sizeof(uint32_t));

    size_t off = 8;
    for (double m : mins_) {
      std::memcpy(res.data() + off, &m, sizeof(double));
      off += sizeof(double);
    }
    return res;
  }

  static DistinctSketch FromBytes(const std::vector<uint8_t>& bytes) {
    if (bytes.size() < sizeof(uint32_t) * 2) {
      Parameters p{sizeof(double)};
      return DistinctSketch(p);
    }

    size_t off = 0;
    uint32_t kk = 0, nn = 0;
    std::memcpy(&kk, bytes.data(), sizeof(uint32_t));
    off += sizeof(uint32_t);

    std::memcpy(&nn, bytes.data() + off, sizeof(uint32_t));
    off += sizeof(uint32_t);

    Parameters p{static_cast<uint64_t>(kk) * sizeof(double)};
    DistinctSketch res(p);
    res.k_ = static_cast<size_t>(kk);

    for (size_t i = 0; i < nn; i++) {
      double v = 0.0;
      std::memcpy(&v, bytes.data() + off + i * sizeof(double), sizeof(double));
      res.mins_.insert(v);
    }

    return res;
  }

 private:
  size_t k_;
  std::set<double> mins_;

  void Bim(uint64_t m) {
    size_t tmp = static_cast<size_t>(m / sizeof(double));
    size_t l = 1;
    k_ = std::max(l, tmp);
  }
  double Hash(int64_t x) {
    uint64_t h = Fmix64(static_cast<uint64_t>(x));
    return (static_cast<double>(h) + 1) / static_cast<double>(UINT64_MAX);
  }

  uint64_t Fmix64(uint64_t x) {
    x ^= x >> 32;
    x *= 0xff51afd7ed558ccd;
    x ^= x >> 32;
    x *= 0xc4ceb9fe1a85ec53;
    x ^= x >> 32;
    return x;
  }
};

}  // namespace sketch
