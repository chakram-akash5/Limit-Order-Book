# ADR-0002: Concurrency and Sequencing Architecture

- **Status:** Accepted
- **Date:** 2026-12-11
- **Deciders:** @chakram-akash5, @ankitapandit939
- **Supersedes:** The single-threaded v1 concurrency decision in ADR-0001

## 1. Context

The Limit-Order-Book project aims to build a multi-instrument, multi-threaded matching engine while preserving deterministic matching behavior and correctness.

A single global execution sequence would simplify ordering but could unnecessarily serialize independent instruments. Completely independent instrument processing, on the other hand, would make system-wide command traceability and event correlation harder.

The architecture therefore needs two levels of sequencing:

- Global sequencing for accepted-command traceability.
- Per-instrument sequencing for matching correctness.

## 2. Decision

We adopt a **hybrid sequencing architecture** in a single-process, multi-threaded system.

### 2.1 Global ingress sequence

- Every accepted command receives a globally unique, monotonically increasing ingress sequence number.
- The sequence identifies the command's position in the system-wide accepted-command history.
- It provides a common reference for auditing, tracing, diagnostics and replay.
- Global ingress order does not require matching completion across different instruments to occur in that same order.

### 2.2 Per-instrument sequence

- Every instrument maintains its own monotonically increasing local sequence.
- Commands targeting the same instrument are processed in local sequence order.
- Each instrument has exactly one logical matching-engine writer at a time.
- Different instruments may be processed concurrently.

### 2.3 Sequencing relationship

Each accepted command carries both its global ingress sequence and its instrument-local sequence.

The global sequence establishes system-wide command history. The local sequence establishes the order in which an instrument's matching state changes.

The global sequence is not a requirement for globally serialized matching execution.

### 2.4 Execution model

The system follows this logical flow:

1. Receive a command.
2. Validate it for acceptance.
3. Assign its global ingress sequence.
4. Assign its instrument-local sequence.
5. Dispatch it to the corresponding instrument worker.
6. Process commands in that instrument's local sequence order.
7. Emit execution and market events with their sequencing metadata.

Instrument workers are logical execution units within the same application
process. This design provides **in-process parallelism across instruments**;
it does not define distributed sharding, separate matching-engine processes,
or deployment across multiple machines.

The precise queue, synchronization and persistence implementations are intentionally left to subsequent design decisions.

## 3. Core invariants

### 3.1 Matching invariants

- Better price has priority over worse price.
- FIFO priority is maintained at the same price level.
- Trades execute at the resting order's price.
- Partial fills conserve order quantity.
- FOK orders execute completely or not at all.
- A fully filled order cannot remain active.
- Executed quantity must be conserved between both counterparties.
- A completed command must not leave an invalid crossed resting book.

### 3.2 Concurrency invariants

- Only one logical writer may mutate a given instrument's matching state at a time.
- Independent instruments may execute concurrently.
- Commands for an instrument must respect its local sequence.
- External consumers must not directly mutate matching-engine state.
- Accepted commands must not be silently lost during worker failure.
- Queue ownership, lifecycle and shutdown behavior must be explicitly defined.
- Matching decisions must not depend on operating-system thread scheduling.

### 3.3 Determinism

Given the same initial state, accepted command stream, sequencing metadata, configuration and matching rules, the engine must produce identical per-instrument matching results and event histories.

Cross-instrument completion timing is not required to be deterministic.

## 4. Event ordering and replay

- The global ingress history is the authoritative record of accepted-command order.
- Each command retains its instrument-local sequence metadata.
- Replay must preserve the original per-instrument command order.
- Live matching does not wait for all instruments to finish earlier global sequence numbers.
- Consumers must not assume that event arrival order across instruments equals global ingress order.

The exact durable-log acknowledgement, snapshot, recovery and cross-instrument event-merging contracts require separate specifications.

## 5. Alternatives considered

### A. Single global matching worker

Rejected because it serializes independent instruments and limits parallelism.

### B. Fully independent instrument workers without global sequencing

Rejected because it weakens system-wide command traceability and makes audit and replay coordination harder.

### C. Hybrid global and per-instrument sequencing

**Accepted.**

It preserves a global command history while allowing independent instruments to execute concurrently.

## 6. Trade-offs and consequences

### Benefits

- Parallel processing across independent instruments.
- Preserved FIFO and price-time priority within each instrument.
- System-wide command traceability.
- Deterministic per-instrument replay.
- A clear boundary between sequencing and matching responsibilities.

### Costs

- Additional coordination and sequencing complexity.
- Global ingress sequencing may become a contention point.
- Event consumers need explicit ordering semantics.
- Failure recovery requires careful treatment of accepted commands.
- A heavily loaded single instrument remains limited by its logical matching writer.

## 7. Performance evaluation

Performance must be measured rather than assumed.

The benchmark suite should track:

- Overall command throughput.
- p50, p99 and p99.9 command-to-result latency.
- Queueing delay.
- Global sequencer contention.
- Per-instrument queue depth.
- Memory consumption per active order.
- Allocation rate.
- Single-instrument versus multi-instrument workloads.

Correctness must remain mandatory under every benchmark workload.

## 8. Deferred design decisions

The following require separate specifications or ADRs:

- Durable command-log acknowledgement.
- Snapshot and crash-recovery strategy.
- Duplicate-command detection and idempotency.
- Worker failure and restart behavior.
- Backpressure and overload handling.
- Queue implementation and ownership.
- Graceful shutdown and draining.
- Cross-instrument event aggregation and ordering.
- Threading primitives and memory-ordering decisions.

These decisions must not weaken the invariants established in this ADR.

## 9. Final architectural principle

**Global order for traceability. Local order for matching correctness. Parallelism across independent instruments.**
