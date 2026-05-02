#pragma once

#include <cstdint>
#include <cstring>
#include <vector>

#include "sketch/macro.h"

namespace sketch {

class SecondMomentSketch {
 public:
  struct Parameters {
    uint64_t seed;
  };

  explicit SecondMomentSketch(Parameters params) {
    init_ = params.seed;
    seed_ = Fmix64(init_);
    cnt_ = 0;
  }

  void Add(int64_t value) { cnt_ += Hash(static_cast<uint64_t>(value)); }

  int64_t Estimate() const { return cnt_ * cnt_; }

  std::vector<uint8_t> Serialize() const {
    std::vector<uint8_t> res(16);
    std::memcpy(res.data(), &init_, 8);
    std::memcpy(res.data() + 8, &cnt_, 8);
    return res;
  }

  static SecondMomentSketch Deserialize(const std::vector<uint8_t>& bytes) {
    uint64_t init;
    std::memcpy(&init, bytes.data(), 8);
    SecondMomentSketch res(Parameters{init});
    std::memcpy(&res.cnt_, bytes.data() + 8, 8);
    return res;
  }

 private:
  uint64_t seed_, init_, cnt_;

  int Hash(uint64_t x) { return (Fmix64(x ^ seed_) & 1) ? 1 : -1; }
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
