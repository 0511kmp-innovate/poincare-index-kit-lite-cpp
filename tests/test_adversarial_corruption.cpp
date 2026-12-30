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

int run_test_adversarial_corruption() {
  bool threw_cycle = false;
  try { (void)sq::stages::verify_acyclic_kahn({{"a", "b"}, {"b", "c"}, {"c", "a"}}); }
  catch (const sq::DomainError&) { threw_cycle = true; }
  assert(threw_cycle);

  sq::stages::HashChainedJournal j;
  (void)j.append("event-1");
  (void)j.append("event-2");
  j.mutable_blocks()[0].payload = "forged";
  bool threw_tamper = false;
  try { (void)j.verify_integrity(); } catch (const sq::DomainError&) { threw_tamper = true; }
  assert(threw_tamper);

  sq::stages::DenyOverridesPolicyEngine eng({{"allow", "org-", "ALLOW", 1, 0ULL}, {"deny", "org-banned", "DENY", 99, 0ULL}});
  bool threw_deny = false;
  try { (void)eng.authorize("org-banned-1", 100ULL); } catch (const sq::DomainError&) { threw_deny = true; }
  assert(threw_deny);

  sq::stages::PipelineStateMachine fsm;
  bool threw_fsm = false;
  try { (void)fsm.transition("COMMITTED"); } catch (const sq::DomainError&) { threw_fsm = true; }
  assert(threw_fsm);

  const std::string red = sq::stages::redact_sensitive("token=sk_live_secret12345678 key=AKIA1234567890ABCDEF");
  assert(red.find("sk_live_") == std::string::npos && red.find("AKIA1234") == std::string::npos);
  return 0;
}

#ifndef SQ_COMBINED_TESTS
int main() {
  const int rc = run_test_adversarial_corruption();
  std::cout << "run_test_adversarial_corruption: PASS\n";
  return rc;
}
#endif
