#pragma once

#include <algorithm>
#include <cmath>

#include "sq/config.hpp"
#include "sq/errors.hpp"
#include "sq/math_primitives.hpp"

namespace sq::stages {

[[nodiscard]] inline double min_max_normalize(double value, double low, double high) {
  if (!std::isfinite(value) || !std::isfinite(low) || !std::isfinite(high)) {
    throw sq::DomainError("ERR_NON_FINITE_INPUT", "non-finite normalizer value");
  }
  const double span = std::max(sq::EPSILON_FLOOR, high - low);
  return sq::clamp_unit((value - low) / span);
}

[[nodiscard]] inline long to_basis_points(double unit_fraction) noexcept {
  return std::llround(sq::clamp_unit(unit_fraction) * 10000.0);
}

}  // namespace sq::stages
