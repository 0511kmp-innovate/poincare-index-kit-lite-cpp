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

int run_test_boundary_guards() {
  const std::array<double, 5> bad_vals = {
    std::numeric_limits<double>::quiet_NaN(),
    std::numeric_limits<double>::infinity(),
    -std::numeric_limits<double>::infinity(),
    -0.001,
    -9999.0
  };
  for (double bv : bad_vals) {
    bool threw = false;
    try { (void)sq::stages::evaluate_domain_kernel(sq::DomainRecord{"bad", bv, 1.0, 100.0, 1ULL, true, "org-core"}); }
    catch (const sq::DomainError&) { threw = true; }
    assert(threw);
  }
  sq::stages::PipelineOrchestrator orch;
  bool threw_blank = false;
  try { (void)orch.execute(sq::DomainRecord{"   ", 10.0, 1.0, 100.0, 1ULL, true, "org-core"}); }
  catch (const sq::DomainError&) { threw_blank = true; }
  assert(threw_blank);
  sq::stages::DenyOverridesPolicyEngine pol({{"exp", "org-", "ALLOW", 10, 100ULL}});
  bool threw_exp = false;
  try { (void)pol.authorize("org-1", 500ULL); } catch (const sq::DomainError&) { threw_exp = true; }
  assert(threw_exp);
  return 0;
}

#ifndef SQ_COMBINED_TESTS
int main() {
  const int rc = run_test_boundary_guards();
  std::cout << "run_test_boundary_guards: PASS\n";
  return rc;
}
#endif
