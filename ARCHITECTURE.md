# Architecture — Poincaré Hyperbolic Hierarchy Index

## Pipeline Mapping
1. **Stage 1 — Embedding validation**
2. **Stage 2 — Poincaré projection**
3. **Stage 3 — distance kernel**
4. **Stage 4 — hierarchy index/search**

## Module Inventory (46 Source, Test & Benchmark Files)
| File | Pipeline Layer | Lines | Responsibility |
| --- | --- | ---: | --- |
| `include/sq/errors.hpp` | Foundation | 500 | Typed 64-entry C++20 domain error taxonomy & DomainError exception. |
| `include/sq/config.hpp` | Foundation | 93 | Edition-scoped resource caps, epsilon floors & calibration presets. |
| `include/sq/types_model.hpp` | Foundation | 44 | Canonical DomainRecord & PipelineReport structs with edition defaults. |
| `include/sq/math_primitives.hpp` | Foundation | 80 | Neumaier summation, Welford variance, SplitMix64, log-sum-exp & Jump Hash. |
| `include/sq/checksums.hpp` | Foundation | 118 | Zero-dependency Castagnoli CRC32C & FIPS-180-4 SHA-256 chain helper. |
| `include/sq/stage1_schema.hpp` | Stage 1: Embedding validation | 60 | Canonical KV codec & schema version checker. |
| `include/sq/stage1_sanitizer.hpp` | Stage 1: Embedding validation | 43 | ASCII control-char cleaner & IEEE-754 finite/subnormal scrubber. |
| `include/sq/stage1_framer.hpp` | Stage 1: Embedding validation | 58 | Byte-bounded batch framer with sequence tracking & flush thresholds. |
| `include/sq/stage1_dedup.hpp` | Stage 1: Embedding validation | 51 | Dual-generation sliding idempotency filter rejecting replay tampering. |
| `include/sq/stage1_adapter.hpp` | Stage 1: Embedding validation | 40 | Bounded in-memory intake ring queue isolated from domain kernels. |
| `include/sq/stage1_vectors.hpp` | Stage 1: Embedding validation | 16 | Golden boundary calibration vectors for Poincaré Hyperbolic Hierarchy Index. |
| `include/sq/stage2_validator.hpp` | Stage 2: Poincaré projection | 34 | Monotonic timestamp & cross-field precondition verifier. |
| `include/sq/stage2_policy.hpp` | Stage 2: Poincaré projection | 52 | Priority-sorted Deny-Overrides policy engine with TTL lease verification. |
| `include/sq/stage2_normalizer.hpp` | Stage 2: Poincaré projection | 24 | Canonical unit scaler & basis-point integer converter. |
| `include/sq/stage2_dag.hpp` | Stage 2: Poincaré projection | 44 | Kahn topological DAG acyclicity verifier rejecting contract cycles. |
| `include/sq/stage2_quarantine.hpp` | Stage 2: Poincaré projection | 52 | Bounded Dead-Letter Quarantine Store with exponential retry cursor. |
| `include/sq/stage2_rules_lut.hpp` | Stage 2: Poincaré projection | 41 | Calibrated decision weights & ceilings for Poincaré Hyperbolic Hierarchy Index. |
| `include/sq/stage3_kernel.hpp` | Stage 3: distance kernel | 33 | Primary scientific-compute computational kernel with bounded validation. |
| `include/sq/stage3_novel_engine.hpp` | Stage 3: distance kernel | 81 | Novel Domain Kernel (hyperbolic-vector) |
| `include/sq/stage3_state_machine.hpp` | Stage 3: distance kernel | 31 | Deterministic Finite Automaton enforcing legal lifecycle state transitions. |
| `include/sq/stage3_scoring.hpp` | Stage 3: distance kernel | 24 | Neumaier-compensated multi-factor risk & confidence scorer. |
| `include/sq/stage3_partitioner.hpp` | Stage 3: distance kernel | 17 | Jump Consistent Hash shard partitioner. |
| `include/sq/stage3_journal.hpp` | Stage 3: distance kernel | 52 | Tamper-evident SHA-256 hash-chained audit journal. |
| `include/sq/stage3_window.hpp` | Stage 3: distance kernel | 36 | Bounded monotonic sliding-window tracker computing EWMA and Welford variance. |
| `include/sq/stage3_solver_lut.hpp` | Stage 3: distance kernel | 9 | Repo-calibrated mathematical constants & quorum defaults. |
| `include/sq/stage4_lru_cache.hpp` | Stage 4: hierarchy index/search | 60 | O(1) capacity-bounded std::list + unordered_map LRU cache tracking hits & evictions. |
| `include/sq/stage4_token_bucket.hpp` | Stage 4: hierarchy index/search | 40 | Continuous monotonic-clock Token Bucket rate limiter. |
| `include/sq/stage4_circuit_breaker.hpp` | Stage 4: hierarchy index/search | 51 | CLOSED -> OPEN -> HALF_OPEN circuit breaker with cooldown window. |
| `include/sq/stage4_exporter.hpp` | Stage 4: hierarchy index/search | 37 | Prometheus exposition formatter & secret-redacting log scrubber. |
| `include/sq/stage4_pro_scheduler.hpp` | Stage 5: Telemetry & Operational Runner | 42 | Weighted deficit fair-queue scheduler. |
| `include/sq/stage4_telemetry.hpp` | Stage 5: Telemetry & Operational Runner | 45 | O(1)-memory fixed-bucket HDR latency histogram reporting p50/p95/p99. |
| `include/sq/stage4_replay.hpp` | Stage 5: Telemetry & Operational Runner | 17 | Canonical checkpoint serializer & SHA-256 replay verifier. |
| `include/sq/stage3_orchestrator.hpp` | Stage 3: distance kernel | 113 | Pure Stage 1->2->3 (Core+Novel)->4/5 DAG orchestrator. |
| `src/cli_entrypoint.cpp` | Stage 5: Telemetry & Operational Runner | 16 | C++20 CLI entrypoint running Stage 1->N + novel kernel and emitting verified JSON. |
| `tests/test_unit_core.cpp` | Verification Suite | 48 | Core Stage & Codec Unit Tests |
| `tests/test_domain_novel.cpp` | Verification Suite | 38 | Novel Domain Kernel Tests (hyperbolic-vector) |
| `tests/test_boundary_guards.cpp` | Verification Suite | 56 | IEEE-754 & Boundary Tests |
| `tests/test_property_invariants.cpp` | Verification Suite | 47 | Seeded SplitMix64 Property Tests |
| `tests/test_integration_pipeline.cpp` | Verification Suite | 41 | End-to-End Integration & Quarantine Tests |
| `tests/test_adversarial_corruption.cpp` | Verification Suite | 59 | Adversarial Security & Tamper Tests |
| `tests/test_concurrency_churn.cpp` | Verification Suite | 55 | Real LRU Eviction, Token Bucket, Breaker & HDR Histogram Tests |
| `tests/test_smoke_cli.cpp` | Verification Suite | 36 | CLI & Contract Smoke Tests |
| `tests/test_all_suite.cpp` | Verification Suite | 23 | Unified C++20 test harness linking all 8 verification suites. |
| `benchmarks/bench_steady_state.cpp` | Benchmarks | 17 | 10,000-iteration C++20 kernel + novel engine steady-state benchmark. |
| `benchmarks/bench_scale_memory.cpp` | Benchmarks | 16 | Bounded cache & journal capacity stress benchmark. |
| `examples/quickstart.cpp` | Examples | 8 | Minimal runnable C++20 quickstart example. |
