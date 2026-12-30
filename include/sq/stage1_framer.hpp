#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "sq/errors.hpp"

namespace sq::stages {

struct FrameBatch {
  std::uint64_t seq;
  std::size_t total_bytes;
  std::vector<std::string> items;
};

class BackpressureFramer {
public:
  BackpressureFramer(std::size_t max_bytes = 8192U, std::size_t max_items = 64U)
      : max_bytes_(max_bytes), max_items_(max_items) {
    if (max_bytes_ == 0U || max_items_ == 0U) {
      throw sq::DomainError("ERR_NEGATIVE_MAGNITUDE", "framer bounds must be positive");
    }
  }

  std::optional<FrameBatch> push(const std::string& payload) {
    if (payload.size() > max_bytes_) {
      throw sq::DomainError("ERR_BATCH_CAPACITY_EXCEEDED", "item exceeds max_bytes");
    }
    std::optional<FrameBatch> flushed;
    if (!buf_.empty() && (cur_bytes_ + payload.size() > max_bytes_ || buf_.size() >= max_items_)) {
      flushed = flush();
    }
    buf_.push_back(payload);
    cur_bytes_ += payload.size();
    return flushed;
  }

  std::optional<FrameBatch> flush() {
    if (buf_.empty()) return std::nullopt;
    ++seq_;
    FrameBatch batch{seq_, cur_bytes_, buf_};
    buf_.clear();
    cur_bytes_ = 0U;
    return batch;
  }

private:
  std::size_t max_bytes_;
  std::size_t max_items_;
  std::vector<std::string> buf_;
  std::size_t cur_bytes_{0U};
  std::uint64_t seq_{0ULL};
};

}  // namespace sq::stages
