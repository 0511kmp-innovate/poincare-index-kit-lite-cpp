#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <string>
#include <vector>

namespace sq::stages {

struct QuarantinedEvent {
  std::string record_id;
  std::string error_key;
  int attempts;
  std::uint64_t next_retry_ms;
};

class QuarantineStore {
public:
  explicit QuarantineStore(std::size_t cap = 256U) : cap_(cap < 1U ? 1U : cap) {}

  QuarantinedEvent push(const std::string& record_id, const std::string& error_key, std::uint64_t now_ms, int attempts = 1) {
    const unsigned int shift = static_cast<unsigned int>(std::min(std::max(attempts, 0), 10));
    const std::uint64_t delay = std::min<std::uint64_t>(30000ULL, 250ULL << shift);
    QuarantinedEvent ev{record_id, error_key, attempts, now_ms + delay};
    if (items_.size() >= cap_) items_.pop_front();
    items_.push_back(ev);
    return ev;
  }

  std::vector<QuarantinedEvent> drain_eligible(std::uint64_t now_ms) {
    std::vector<QuarantinedEvent> eligible;
    std::deque<QuarantinedEvent> keep;
    while (!items_.empty()) {
      auto ev = items_.front();
      items_.pop_front();
      if (ev.next_retry_ms <= now_ms) eligible.push_back(std::move(ev));
      else keep.push_back(std::move(ev));
    }
    items_ = std::move(keep);
    return eligible;
  }

  [[nodiscard]] std::size_t size() const noexcept { return items_.size(); }

private:
  std::size_t cap_;
  std::deque<QuarantinedEvent> items_;
};

}  // namespace sq::stages
