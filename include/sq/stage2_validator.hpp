#pragma once

#include <cmath>
#include <cstdint>

#include "sq/errors.hpp"
#include "sq/types_model.hpp"

namespace sq::stages {

class MonotonicContractValidator {
public:
  explicit MonotonicContractValidator(std::uint64_t max_skew_ms = 60000ULL) : max_skew_ms_(max_skew_ms) {}

  void validate(const sq::DomainRecord& rec) {
    if (!rec.active) throw sq::DomainError("ERR_POLICY_EXPLICIT_DENY", "inactive record");
    if (!std::isfinite(rec.primary) || !std::isfinite(rec.secondary) || !std::isfinite(rec.ceiling)) {
      throw sq::DomainError("ERR_NON_FINITE_INPUT", "non-finite field");
    }
    if (rec.primary < 0.0 || rec.secondary < 0.0 || rec.ceiling <= 0.0) {
      throw sq::DomainError("ERR_NEGATIVE_MAGNITUDE", "out-of-range domain field");
    }
    if (rec.timestamp_ms + max_skew_ms_ < last_ts_) {
      throw sq::DomainError("ERR_WATERMARK_REGRESSION", "timestamp regressed beyond skew");
    }
    if (rec.timestamp_ms > last_ts_) last_ts_ = rec.timestamp_ms;
  }

private:
  std::uint64_t last_ts_{0ULL};
  std::uint64_t max_skew_ms_;
};

}  // namespace sq::stages
