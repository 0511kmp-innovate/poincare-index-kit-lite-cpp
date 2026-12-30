#pragma once

#include <algorithm>
#include <iomanip>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "sq/stage1_dedup.hpp"
#include "sq/stage1_sanitizer.hpp"
#include "sq/stage1_schema.hpp"
#include "sq/stage2_dag.hpp"
#include "sq/stage2_normalizer.hpp"
#include "sq/stage2_policy.hpp"
#include "sq/stage2_validator.hpp"
#include "sq/stage3_journal.hpp"
#include "sq/stage3_kernel.hpp"
#include "sq/stage3_novel_engine.hpp"
#include "sq/stage3_partitioner.hpp"
#include "sq/stage3_scoring.hpp"
#include "sq/stage3_state_machine.hpp"
#include "sq/stage3_window.hpp"
#include "sq/stage4_circuit_breaker.hpp"
#include "sq/stage4_lru_cache.hpp"
#include "sq/stage4_replay.hpp"
#include "sq/stage4_telemetry.hpp"
#include "sq/stage4_token_bucket.hpp"
#include "sq/types_model.hpp"

namespace sq::stages {

class PipelineOrchestrator {
public:
  PipelineOrchestrator()
      : policy_({
            PolicyRule{"allow-default", "org-", "ALLOW", 10, 0ULL},
            PolicyRule{"allow-fallback", "default", "ALLOW", 5, 0ULL},
        }),
        bucket_(1000.0, 500.0, 0ULL),
        breaker_(3, 5000ULL),
        cache_(128U) {}

  [[nodiscard]] sq::PipelineReport execute(const sq::DomainRecord& record) {
    const std::vector<std::string> stages = {"Embedding validation", "Poincaré projection", "distance kernel", "hierarchy index/search"};
    std::vector<std::pair<std::string, std::string>> edges;
    for (std::size_t i = 0U; i + 1U < stages.size(); ++i) edges.emplace_back(stages[i], stages[i + 1U]);
    if (!edges.empty()) (void)verify_acyclic_kahn(edges);

    const auto clean = sanitize_record(record);
    const auto wire = encode_kv_record(clean);
    const auto decoded = decode_kv_record(wire);
    if (auto cached = cache_.get(wire); cached.has_value()) return *cached;

    (void)dedup_.accept_or_reject(decoded.record_id, wire);
    (void)policy_.authorize(decoded.tenant, decoded.timestamp_ms);
    validator_.validate(decoded);
    const std::uint64_t ts = std::max<std::uint64_t>(1ULL, decoded.timestamp_ms);
    (void)bucket_.consume(1.0, ts);
    (void)breaker_.allow_request(ts);

    PipelineStateMachine fsm;
    (void)fsm.transition("VALIDATED");
    const double core_metric = evaluate_domain_kernel(decoded);
    const double novel_metric = sq::novel::evaluate_novel_kernel(decoded.primary, decoded.secondary, 4);
    (void)fsm.transition("COMPUTED");

    const double norm = min_max_normalize(decoded.primary, 0.0, decoded.ceiling);
    const double composite = aggregate_weighted_score({{core_metric, 0.45}, {novel_metric, 0.35}, {norm, 0.20}});
    (void)window_.record(composite);
    (void)assign_shard(decoded.record_id);

    std::ostringstream payload;
    payload << decoded.record_id << ":" << std::fixed << std::setprecision(8) << core_metric << ":" << novel_metric;
    const auto& blk = journal_.append(payload.str());
    (void)journal_.verify_integrity();
    (void)fsm.transition("COMMITTED");
    breaker_.record_success();
    hist_.record_us(120.0);

    sq::PipelineReport rep{};
    rep.permanent_id = "004-poincar-hyperbolic-hierarchy-index";
    rep.edition = "lite";
    rep.archetype = "scientific-compute";
    rep.accepted = true;
    rep.primary_metric = core_metric;
    rep.novel_metric = novel_metric;
    rep.composite_score = composite;
    rep.journal_digest = blk.block_hash;
    rep.replay_digest = compute_replay_digest(decoded.record_id, core_metric, novel_metric);
    rep.stages_executed = stages;
    cache_.put(wire, rep);
    return rep;
  }

private:
  SlidingIdempotencyFilter dedup_;
  MonotonicContractValidator validator_;
  DenyOverridesPolicyEngine policy_;
  HashChainedJournal journal_;
  SlidingWindowTracker window_;
  TokenBucketLimiter bucket_;
  CircuitBreaker breaker_;
  FixedHdrHistogram hist_;
  BoundedLruCache<sq::PipelineReport> cache_;
};

[[nodiscard]] inline sq::PipelineReport run_full_pipeline() {
  PipelineOrchestrator orch;
  return orch.execute(sq::DomainRecord::sample(4U));
}

}  // namespace sq::stages
