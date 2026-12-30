#pragma once

#include <cstddef>
#include <string>
#include <unordered_map>

#include "sq/checksums.hpp"
#include "sq/errors.hpp"

namespace sq::stages {

class SlidingIdempotencyFilter {
public:
  explicit SlidingIdempotencyFilter(std::size_t cap = 512U) : cap_(cap < 2U ? 2U : cap) {}

  bool accept_or_reject(const std::string& key, const std::string& payload_repr) {
    if (key.find_first_not_of(" \t") == std::string::npos) {
      throw sq::DomainError("ERR_EMPTY_IDENTIFIER", "idempotency key required");
    }
    const std::string digest = sq::crc32c_hex(payload_repr);
    auto it = current_.find(key);
    if (it == current_.end()) {
      it = previous_.find(key);
      if (it != previous_.end()) {
        if (it->second != digest) throw sq::DomainError("ERR_IDEMPOTENCY_CONFLICT", "payload mismatch");
        ++duplicates_suppressed_;
        return false;
      }
    } else {
      if (it->second != digest) throw sq::DomainError("ERR_IDEMPOTENCY_CONFLICT", "payload mismatch");
      ++duplicates_suppressed_;
      return false;
    }
    if (current_.size() >= cap_) {
      previous_ = std::move(current_);
      current_.clear();
    }
    current_[key] = digest;
    return true;
  }

  [[nodiscard]] std::size_t duplicates_suppressed() const noexcept { return duplicates_suppressed_; }

private:
  std::size_t cap_;
  std::unordered_map<std::string, std::string> current_;
  std::unordered_map<std::string, std::string> previous_;
  std::size_t duplicates_suppressed_{0U};
};

}  // namespace sq::stages
