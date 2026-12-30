#pragma once

#include <algorithm>
#include <cstddef>
#include <deque>
#include <vector>

#include "sq/errors.hpp"
#include "sq/types_model.hpp"

namespace sq::stages {

class MemoryIntakeAdapter {
public:
  explicit MemoryIntakeAdapter(std::size_t max_queue = 1024U) : max_queue_(max_queue < 1U ? 1U : max_queue) {}

  void push(const sq::DomainRecord& rec) {
    if (queue_.size() >= max_queue_) throw sq::DomainError("ERR_BATCH_CAPACITY_EXCEEDED", "queue full");
    queue_.push_back(rec);
  }

  std::vector<sq::DomainRecord> drain(std::size_t limit = 64U) {
    const std::size_t n = std::min(limit < 1U ? 1U : limit, queue_.size());
    std::vector<sq::DomainRecord> out;
    out.reserve(n);
    for (std::size_t i = 0U; i < n; ++i) {
      out.push_back(queue_.front());
      queue_.pop_front();
    }
    return out;
  }

  [[nodiscard]] std::size_t pending() const noexcept { return queue_.size(); }

private:
  std::size_t max_queue_;
  std::deque<sq::DomainRecord> queue_;
};

}  // namespace sq::stages
