#pragma once

#include <algorithm>
#include <cstdint>
#include <string>

#include "sq/errors.hpp"

namespace sq::stages {

class CircuitBreaker {
public:
  CircuitBreaker(int failure_threshold = 3, std::uint64_t cooldown_ms = 5000ULL)
      : threshold_(std::max(1, failure_threshold)), cooldown_ms_(std::max<std::uint64_t>(1ULL, cooldown_ms)) {}

  bool allow_request(std::uint64_t now_ms) {
    if (state_ == "CLOSED") return true;
    if (state_ == "OPEN") {
      if (now_ms >= opened_at_ms_ && (now_ms - opened_at_ms_) >= cooldown_ms_) {
        state_ = "HALF_OPEN";
        return true;
      }
      throw sq::DomainError("ERR_CIRCUIT_BREAKER_OPEN", "downstream circuit breaker open");
    }
    return true;
  }

  void record_success() noexcept {
    failures_ = 0;
    state_ = "CLOSED";
  }

  void record_failure(std::uint64_t now_ms) noexcept {
    ++failures_;
    if (state_ == "HALF_OPEN" || failures_ >= threshold_) {
      state_ = "OPEN";
      opened_at_ms_ = now_ms;
    }
  }

  [[nodiscard]] const std::string& state() const noexcept { return state_; }

private:
  int threshold_;
  std::uint64_t cooldown_ms_;
  std::string state_{"CLOSED"};
  int failures_{0};
  std::uint64_t opened_at_ms_{0ULL};
};

}  // namespace sq::stages
