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

int run_test_concurrency_churn() {
  sq::stages::BoundedLruCache<int> lru(2U);
  lru.put("a", 1); lru.put("b", 2);
  assert(lru.get("a").value_or(0) == 1);
  lru.put("c", 3);
  assert(!lru.get("b").has_value() && lru.evictions() == 1U);

  sq::stages::TokenBucketLimiter tb(2.0, 1.0, 0ULL);
  (void)tb.consume(2.0, 0ULL);
  bool empty_tb = false;
  try { (void)tb.consume(1.0, 100ULL); } catch (const sq::DomainError&) { empty_tb = true; }
  assert(empty_tb && tb.consume(1.0, 1500ULL) >= 0.0);

  sq::stages::CircuitBreaker cb(2, 1000ULL);
  cb.record_failure(100ULL); cb.record_failure(200ULL);
  bool open_cb = false;
  try { (void)cb.allow_request(500ULL); } catch (const sq::DomainError&) { open_cb = true; }
  assert(open_cb && cb.allow_request(1300ULL));

  sq::stages::FixedHdrHistogram hist;
  for (double us : {5.0, 20.0, 90.0, 400.0}) hist.record_us(us);
  assert(hist.quantile_upper_us(0.95) >= 90);
  return 0;
}

#ifndef SQ_COMBINED_TESTS
int main() {
  const int rc = run_test_concurrency_churn();
  std::cout << "run_test_concurrency_churn: PASS\n";
  return rc;
}
#endif
