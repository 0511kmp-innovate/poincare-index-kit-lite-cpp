#pragma once

#include <iomanip>
#include <sstream>
#include <string>

#include "sq/checksums.hpp"

namespace sq::stages {

[[nodiscard]] inline std::string compute_replay_digest(const std::string& record_id, double primary_metric, double novel_metric) {
  std::ostringstream oss;
  oss << record_id << "|" << std::fixed << std::setprecision(8) << primary_metric << "|" << novel_metric;
  return sq::chain_sha256("replay-v1", oss.str());
}

}  // namespace sq::stages
