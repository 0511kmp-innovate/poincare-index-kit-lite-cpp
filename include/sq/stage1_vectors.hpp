#pragma once

#include <vector>
#include "sq/types_model.hpp"

namespace sq::stages {

[[nodiscard]] inline std::vector<sq::DomainRecord> build_golden_vectors() {
  return {
    sq::DomainRecord::sample(4U),
    sq::DomainRecord{"poincare-index-kit-edge-low", 0.0, 1.0, 100.0, 1750000001000ULL, true, "org-core"},
    sq::DomainRecord{"poincare-index-kit-edge-high", 9500.0, 250.0, 10000.0, 1750000002000ULL, true, "org-core"}
  };
}

}  // namespace sq::stages
