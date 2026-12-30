#pragma once

#include <algorithm>
#include <cmath>
#include <string>

#include "sq/config.hpp"
#include "sq/errors.hpp"
#include "sq/math_primitives.hpp"
#include "sq/types_model.hpp"

namespace sq::stages {

[[nodiscard]] inline double evaluate_domain_kernel(const sq::DomainRecord& record) {
  if (!record.active) throw sq::DomainError("ERR_POLICY_EXPLICIT_DENY", "inactive record");
  if (!std::isfinite(record.primary) || !std::isfinite(record.secondary) || !std::isfinite(record.ceiling)) {
    throw sq::DomainError("ERR_NON_FINITE_INPUT", "non-finite input rejected");
  }
  if (record.primary < 0.0 || record.secondary < 0.0) {
    throw sq::DomainError("ERR_NEGATIVE_MAGNITUDE", "negative magnitude rejected");
  }
  const double denom = std::max(record.ceiling, sq::EPSILON_FLOOR);
  const std::string arch = "scientific-compute";
  if (arch == "ai-metering") return std::min(denom, record.primary * 0.0015 + record.secondary * 0.0045);
  if (arch == "rag-vector") return sq::clamp_unit(record.primary / std::max(record.primary + record.secondary, 1e-12));
  if (arch == "billing-ledger") return std::min(1.0, std::abs(record.primary - record.secondary) / denom);
  if (arch == "scientific-compute") {
    return sq::clamp_unit(sq::neumaier_sum({record.primary, record.secondary, -record.secondary * 0.125}) / denom);
  }
  return sq::clamp_unit((record.primary + record.secondary * 0.5) / denom);
}

}  // namespace sq::stages
