#pragma once

#include <algorithm>
#include <utility>
#include <vector>

#include "sq/math_primitives.hpp"

namespace sq::stages {

[[nodiscard]] inline double aggregate_weighted_score(const std::vector<std::pair<double, double>>& factors) {
  std::vector<double> weighted;
  std::vector<double> weights;
  for (const auto& [f, w] : factors) {
    if (w > 0.0) {
      weighted.push_back(f * w);
      weights.push_back(w);
    }
  }
  const double denom = std::max(1e-12, sq::neumaier_sum(weights));
  return sq::clamp_unit(sq::neumaier_sum(weighted) / denom);
}

}  // namespace sq::stages
