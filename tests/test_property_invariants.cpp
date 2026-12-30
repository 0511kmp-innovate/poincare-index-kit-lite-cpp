#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <limits>
#include <string>

#include "sq/stage1_schema.hpp"
#include "sq/stage2_dag.hpp"
#include "sq/stage2_policy.hpp"
#include "sq/stage2_quarantine.hpp"
#include "sq/stage3_journal.hpp"
#include "sq/stage3_kernel.hpp"
#include "sq/stage3_novel_engine.hpp"
#include "sq/stage3_orchestrator.hpp"
#include "sq/stage3_state_machine.hpp"
#include "sq/stage4_circuit_breaker.hpp"
#include "sq/stage4_exporter.hpp"
#include "sq/stage4_lru_cache.hpp"
#include "sq/stage4_telemetry.hpp"
#include "sq/stage4_token_bucket.hpp"

int run_test_property_invariants() {
  std::uint64_t s = 20260004ULL;
  sq::stages::PipelineOrchestrator orch;
  for (int i = 0; i < 96; ++i) {
    s = sq::stable_splitmix64(s);
    const double prim = static_cast<double>(s % 100000ULL) / 100.0;
    const double sec = static_cast<double>((s >> 16U) % 5000ULL) / 100.0;
    const auto rep = orch.execute(sq::DomainRecord{"fuzz-" + std::to_string(i), prim, sec, 2000.0, 1750000000ULL + static_cast<std::uint64_t>(i), true, "org-core"});
    assert(std::isfinite(rep.primary_metric));
    const int b = sq::jump_consistent_hash(s, 16);
    assert(b >= 0 && b < 16);
  }
  const double ns = sq::neumaier_sum({1e9, 1.0, -1e9, 0.25});
  assert(std::abs(ns - 1.25) < 1e-6);
  return 0;
}

#ifndef SQ_COMBINED_TESTS
int main() {
  const int rc = run_test_property_invariants();
  std::cout << "run_test_property_invariants: PASS\n";
  return rc;
}
#endif
