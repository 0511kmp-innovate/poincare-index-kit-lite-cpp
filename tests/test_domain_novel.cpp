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

int run_test_domain_novel() {
  const auto c = sq::novel::clamp_poincare_vec({3.0, 4.0});
  assert(std::hypot(c[0], c[1]) < 1.0);
  assert(std::abs(sq::novel::poincare_distance({0.1, 0.2}, {0.1, 0.2})) < 1e-9);
  assert(sq::novel::quantize_int8_sqnr({1.0, 2.0, -3.5, 0.25}) > 35.0);
  return 0;
}

#ifndef SQ_COMBINED_TESTS
int main() {
  const int rc = run_test_domain_novel();
  std::cout << "run_test_domain_novel: PASS\n";
  return rc;
}
#endif
