# Roadmap

This roadmap follows the scope defined in `docs/adr/0001-scope-and-non-goals.md`.
Version 1 is a single-process, single-threaded matching engine core in C++.
Milestones may shift as we learn; changes are discussed in issues.

## M0: Spec and Governance (done / in progress)

- [x] Contributing guide, code of conduct, security policy
- [x] ADR-0001: scope and non-goals
- [x] Matching specification (`docs/spec.md`)
- [ ] Code style (`.clang-format`, `.editorconfig`)
- [ ] CI: build and test on every pull request
- [ ] Branch protection on `main`

## M1: Reference Engine and Test Harness

A deliberately simple, obviously correct engine, plus the tools to test
against it.

- [ ] Core types: order, trade, events
- [ ] Reference engine in `reference/` (clarity over speed)
- [ ] Test framework integrated with CMake
- [ ] Unit tests for each rule in the spec
- [ ] Randomized order-stream generator
- [ ] Invariant checker (no crossed book, quantity conservation, priority)

## M2: Optimized Order Book

- [ ] Price level structure (decide: tick-indexed array vs sorted map, via ADR)
- [ ] FIFO queue per level with O(1) cancel
- [ ] Order id lookup
- [ ] Pre-allocated memory pools, no allocation on the hot path
- [ ] All order types: limit, market, IOC, FOK, post-only
- [ ] Cancel and modify with correct priority rules
- [ ] Differential tests: optimized engine vs reference engine
- [ ] Replay tests with recorded input and expected output files

## M3: Benchmarks and v0.1

- [ ] Benchmark suite in `bench/` (latency percentiles, throughput)
- [ ] Documented hardware and methodology
- [ ] Sanitizer builds (ASan, UBSan) in CI
- [ ] Documentation pass and usage examples
- [ ] Tag v0.1

## Later (after v0.1, each needs its own ADR)

- Stop and stop-limit orders
- Journaling and replay from a log
- Sequencer and multi-symbol sharding
- Network gateway
- Market data feed
- Replication and high availability