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

int run_test_integration_pipeline() {
  const auto rep = sq::stages::run_full_pipeline();
  assert(rep.stages_executed.size() == 4U);
  assert(rep.journal_digest.size() == 64U);
  sq::stages::QuarantineStore dlq(8U);
  (void)dlq.push("bad-1", "ERR_NON_FINITE_INPUT", 1000ULL, 1);
  assert(dlq.drain_eligible(1000ULL).empty());
  assert(dlq.drain_eligible(2000ULL).size() == 1U);
  return 0;
}

#ifndef SQ_COMBINED_TESTS
int main() {
  const int rc = run_test_integration_pipeline();
  std::cout << "run_test_integration_pipeline: PASS\n";
  return rc;
}
#endif
