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

int run_test_unit_core() {
  const auto r1 = sq::stages::run_full_pipeline();
  const auto r2 = sq::stages::run_full_pipeline();
  assert(r1.accepted && r2.accepted);
  assert(r1.primary_metric == r2.primary_metric);
  assert(r1.replay_digest == r2.replay_digest);
  const auto rec0 = sq::DomainRecord::sample();
  const auto dec = sq::stages::decode_kv_record(sq::stages::encode_kv_record(rec0));
  assert(dec.record_id == rec0.record_id);
  sq::stages::PipelineOrchestrator orch;
  for (int i = 1; i <= 32; ++i) {
    sq::DomainRecord rec{"unit-" + std::to_string(i), i * 15.0, static_cast<double>(i % 7), 5000.0, 1750000000ULL + static_cast<std::uint64_t>(i), true, "org-core"};
    const auto rep = orch.execute(rec);
    assert(std::isfinite(rep.primary_metric) && std::isfinite(rep.novel_metric));
  }
  return 0;
}

#ifndef SQ_COMBINED_TESTS
int main() {
  const int rc = run_test_unit_core();
  std::cout << "run_test_unit_core: PASS\n";
  return rc;
}
#endif
