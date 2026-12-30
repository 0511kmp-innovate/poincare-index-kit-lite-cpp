#pragma once

#include <algorithm>
#include <cstdint>

#include "sq/errors.hpp"

namespace sq::stages {

class TokenBucketLimiter {
public:
  TokenBucketLimiter(double capacity, double refill_per_sec, std::uint64_t start_ms = 0ULL)
      : capacity_(capacity), tokens_(capacity), rate_per_ms_(refill_per_sec / 1000.0), last_ms_(start_ms) {
    if (capacity <= 0.0 || refill_per_sec <= 0.0) {
      throw sq::DomainError("ERR_NEGATIVE_MAGNITUDE", "token bucket params must be positive");
    }
  }

  double consume(double cost, std::uint64_t now_ms) {
    if (cost < 0.0 || now_ms < last_ms_) {
      throw sq::DomainError("ERR_NEGATIVE_MAGNITUDE", "invalid clock or negative cost");
    }
    const double elapsed = static_cast<double>(now_ms - last_ms_);
    tokens_ = std::min(capacity_, tokens_ + elapsed * rate_per_ms_);
    last_ms_ = now_ms;
    if (tokens_ + 1e-12 < cost) {
      throw sq::DomainError("ERR_TOKEN_BUCKET_EMPTY", "token bucket exhausted");
    }
    tokens_ = std::max(0.0, tokens_ - cost);
    return tokens_;
  }

private:
  double capacity_;
  double tokens_;
  double rate_per_ms_;
  std::uint64_t last_ms_;
};

}  // namespace sq::stages
