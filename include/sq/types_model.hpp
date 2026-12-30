#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace sq {

struct DomainRecord {
  std::string record_id;
  double primary{0.0};
  double secondary{0.0};
  double ceiling{1000.0};
  std::uint64_t timestamp_ms{0};
  bool active{true};
  std::string tenant{"org-core"};

  [[nodiscard]] static DomainRecord sample(std::uint32_t idx = 4U) {
    DomainRecord r{};
    r.record_id = "poincare-index-kit-" + std::to_string(idx);
    r.primary = static_cast<double>(idx * 14U + 120U);
    r.secondary = 24.0;
    r.ceiling = static_cast<double>((idx + 5U) * 100U);
    r.timestamp_ms = 1750000000000ULL + static_cast<std::uint64_t>(idx) * 1000ULL;
    r.active = true;
    r.tenant = "org-core";
    return r;
  }
};

struct PipelineReport {
  std::string permanent_id;
  std::string edition;
  std::string archetype;
  bool accepted{false};
  double primary_metric{0.0};
  double novel_metric{0.0};
  double composite_score{0.0};
  std::string journal_digest;
  std::string replay_digest;
  std::vector<std::string> stages_executed;
};

}  // namespace sq
