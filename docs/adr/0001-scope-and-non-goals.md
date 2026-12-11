# ADR-0001: Scope and Non-Goals for v1

- Status: Accepted
- Date: 2026-12-06
- Deciders: @chakram-akash5, @ankitapandit939

## Context

The project aims to be a learning-oriented, high-performance limit order book
and matching engine in C++. Production exchanges also include gateways, risk
engines, sequencers, journals, replication, and market data distribution.
Building all of that at once would stall the project and make contribution
difficult.

## Decision

Version 1 delivers a **single-process, single-threaded matching engine core**
as a C++ library, with tests and benchmarks.

### In scope for v1

- Order types: limit, market, IOC, FOK, post-only
- Order cancellation and modification
- Price-time priority matching
- Partial fills and trade output events
- Top-of-book and depth queries
- Deterministic behavior: same input sequence gives identical output
- A slow, simple reference implementation for differential testing
- Unit tests, randomized (property-based) tests, and a benchmark suite

### Out of scope for v1 (non-goals)

- Networking, FIX, WebSocket, or REST gateways
- Persistence, journaling, and crash recovery
- Replication and high availability
- Distributed multi-symbol sharding across processes or machines
- A standalone sequencer service
- Stop and stop-limit orders, auctions, and iceberg orders
- Risk management and account or balance handling
- Java components

These are tracked in `ROADMAP.md` as future milestones.

## Consequences

- Contributors can understand and extend the whole core in a short time.
- The engine API must stay clean enough to be wrapped by a sequencer and
  gateway later without rewriting the core.
- Performance claims in v1 apply to the in-memory core only, not to a full
  trading system.

## Alternatives Considered

- Build the full distributed platform first: rejected, too large for the
  current team and hard to test.
- Support many order types at once: rejected, correctness of the basic
  matching rules comes first.

## Supersession and Scope Clarification

**Concurrency scope update:** The original single-threaded v1 decision is superseded by [ADR-0002: Concurrency and Sequencing Architecture](0002-concurrency-and-sequencing.md).

The v1 matching engine will use a single-process, multi-threaded architecture:

- Each instrument has one logical matching-engine writer.
- Commands for an instrument are processed in its local sequence order.
- Independent instruments may be processed concurrently within the same process.
- A global ingress sequence provides system-wide command traceability.
- Matching correctness and deterministic per-instrument replay take priority over raw throughput.

This is **in-process parallelism**, not distributed sharding. Instrument workers
are logical execution units within the same application process; they are not
independent services or processes deployed across multiple machines.

The following original non-goals remain unchanged:

- Distributed deployment and distributed multi-symbol sharding across
  processes or machines.
- A standalone sequencer service.
- Networking gateways, persistence, replication and high availability.

The global sequencer described in ADR-0002 is an internal in-process component, not a standalone distributed service.

This amendment changes the concurrency scope only. Other scope decisions in this ADR remain subject to their own explicit architecture decisions.
