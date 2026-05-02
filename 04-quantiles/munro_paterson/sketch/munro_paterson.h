#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

#include "sketch/macro.h"

namespace sketch {

class MunroPatersonSketch {
 public:
  using ElementType = int64_t;

  struct Parameters {
    uint64_t k;
  };

  explicit MunroPatersonSketch(Parameters params) {
    k_ = params.k;
    cur_.reserve(k_);
  }

  void Add(ElementType value) {
    cur_.push_back(value);
    if (cur_.size() == k_) {
      std::sort(cur_.begin(), cur_.end());
      std::vector<int64_t> tmp = std::move(cur_);
      size_t i = 0;
      while (true) {
        if (i >= lvl_.size()) {
          lvl_.resize(i + 1);
        }

        if (lvl_[i].empty()) {
          lvl_[i] = std::move(tmp);
          break;
        } else {
          tmp = Merge(tmp, lvl_[i]);
          lvl_[i].clear();
          ++i;
        }
      }
      ++n_;
    }
  }

  void Finalize() {
    if (!cur_.empty()) {
      cur_.resize(k_, INT64_MAX);
      std::sort(cur_.begin(), cur_.end());
      std::vector<int64_t> tmp = cur_;
      uint64_t i = 0;
      while (true) {
        if (i >= lvl_.size()) {
          lvl_.resize(i + 1);
        }

        if (lvl_[i].empty()) {
          lvl_[i] = tmp;
          break;
        }

        tmp = Merge(lvl_[i], tmp);
        lvl_[i].clear();
        ++i;
      }
      cur_.clear();
      ++n_;
    }

    uint64_t need = 1;
    while (need < n_) {
      need <<= 1;
    }

    while (n_ < need) {
      std::vector<int64_t> tmp(k_, INT64_MAX);
      uint64_t i = 0;
      while (true) {
        if (i >= lvl_.size()) {
          lvl_.resize(i + 1);
        }

        if (lvl_[i].empty()) {
          lvl_[i] = tmp;
          break;
        }

        tmp = Merge(lvl_[i], tmp);
        lvl_[i].clear();
        ++i;
      }
      ++n_;
    }
    root_.clear();
    root_lvl_ = 0;
    for (size_t i = 0; i < lvl_.size(); ++i) {
      if (!lvl_[i].empty()) {
        root_lvl_ = i;
        root_ = lvl_[i];
        break;
      }
    }
  }

  // expected 1-indexing (for example, min value has k = 1)
  std::pair<ElementType, ElementType> KthRange(uint64_t kth) const {
    int64_t low = INT64_MIN, high = INT64_MAX;

    uint64_t h = 1 << root_lvl_;
    uint64_t c = (kth + h - 1) / h;
    uint64_t u = c - root_lvl_;
    if (u && u <= root_.size()) {
      low = root_[u - 1];
    }
    if (c && c <= root_.size()) {
      high = root_[c - 1];
    }

    return {low, high};
  }

  std::vector<uint8_t> ToBytes() const {
    uint64_t cur_size = cur_.size();
    uint64_t lvl_size = lvl_.size();

    size_t total_size = 0, off = 0;
    total_size += sizeof(uint64_t);
    total_size += sizeof(uint64_t);
    total_size += sizeof(uint64_t);
    total_size += cur_.size() * sizeof(int64_t);
    total_size += sizeof(uint64_t);

    for (auto& v : lvl_) {
      total_size += sizeof(uint64_t);
      total_size += v.size() * sizeof(int64_t);
    }

    std::vector<uint8_t> res;
    res.resize(total_size);

    std::memcpy(res.data() + off, &k_, sizeof(uint64_t));
    off += sizeof(uint64_t);

    std::memcpy(res.data() + off, &n_, sizeof(uint64_t));
    off += sizeof(uint64_t);

    std::memcpy(res.data() + off, &cur_size, sizeof(uint64_t));
    off += sizeof(uint64_t);

    for (int64_t x : cur_) {
      std::memcpy(res.data() + off, &x, sizeof(int64_t));
      off += sizeof(int64_t);
    }

    std::memcpy(res.data() + off, &lvl_size, sizeof(uint64_t));
    off += sizeof(uint64_t);
    for (auto& v : lvl_) {
      uint64_t sz = v.size();
      std::memcpy(res.data() + off, &sz, sizeof(uint64_t));
      off += sizeof(uint64_t);

      for (int64_t x : v) {
        std::memcpy(res.data() + off, &x, sizeof(int64_t));
        off += sizeof(int64_t);
      }
    }
    return res;
  }

  static MunroPatersonSketch FromBytes(const std::vector<uint8_t>& bytes) {
    size_t off = 0;
    uint64_t k = 0, n = 0, cur_size = 0, lvl_size = 0;
    std::memcpy(&k, bytes.data() + off, sizeof(uint64_t));
    off += sizeof(uint64_t);

    std::memcpy(&n, bytes.data() + off, sizeof(uint64_t));
    off += sizeof(uint64_t);

    std::memcpy(&cur_size, bytes.data() + off, sizeof(uint64_t));
    off += sizeof(uint64_t);
    MunroPatersonSketch res(Parameters{.k = k});
    res.n_ = n;

    res.cur_.resize(cur_size);
    for (uint64_t i = 0; i < cur_size; ++i) {
      std::memcpy(&res.cur_[i], bytes.data() + off, sizeof(int64_t));
      off += sizeof(int64_t);
    }

    std::memcpy(&lvl_size, bytes.data() + off, sizeof(uint64_t));
    off += sizeof(uint64_t);

    res.lvl_.resize(lvl_size);

    for (uint64_t i = 0; i < lvl_size; ++i) {
      uint64_t sz = 0;
      std::memcpy(&sz, bytes.data() + off, sizeof(uint64_t));
      off += sizeof(uint64_t);
      res.lvl_[i].resize(sz);
      for (uint64_t j = 0; j < sz; ++j) {
        std::memcpy(&res.lvl_[i][j], bytes.data() + off, sizeof(int64_t));
        off += sizeof(int64_t);
      }
    }
    return res;
  }

 private:
  uint64_t k_, n_ = 0, root_lvl_ = 0;
  std::vector<int64_t> cur_, root_;
  std::vector<std::vector<int64_t>> lvl_;

  std::vector<int64_t> Merge(std::vector<int64_t> l, std::vector<int64_t> r) {
    std::vector<int64_t> res;
    l.insert(l.end(), r.begin(), r.end());
    std::sort(l.begin(), l.end());
    for (size_t i = 1; i < l.size(); i += 2) {
      res.push_back(l[i]);
    }
    return res;
  }
};

}  // namespace sketch
