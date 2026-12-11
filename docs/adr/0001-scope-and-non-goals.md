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

The v1 matching-engine core is a **single-process C++ library** with tests and
benchmarks. Its concurrency model is multi-threaded, as defined by
[ADR-0002: Concurrency and Sequencing Architecture](0002-concurrency-and-sequencing.md).

The broader v1 application also includes a separate external market-data
integration boundary and a virtual trading simulation layer, as defined by
[ADR-0003: Market Data and Virtual Simulation Boundaries](0003-market-data-and-simulation-boundaries.md).
These application-level components do not become part of the matching-engine
core.

### In scope for the matching-engine core

- Order types: limit, market, IOC, FOK, post-only
- Order cancellation and modification
- Price-time priority matching
- Partial fills and trade output events
- Top-of-book and depth queries
- Deterministic per-instrument behavior for the same accepted command stream
- A slow, simple reference implementation for differential testing
- Unit tests, randomized (property-based) tests, and a benchmark suite
- Single-process, multi-threaded execution across independent instruments

### In scope for the broader v1 application

- External market-data ingestion through a separate adapter and normalization
  boundary; provider and feed-protocol specifics are decided separately.
- Virtual users and bots submitting commands to the virtual simulation.
- Basic virtual accounts, balances, and holdings owned by the simulation layer.
- Clear separation between external market data and simulated orders,
  executions, and account state.

### Out of scope for v1 (non-goals)

- Public order-entry gateways such as FIX, WebSocket, or REST trading gateways
- Persistence, durable journaling, and crash recovery
- Replication and high availability
- Distributed multi-symbol sharding across processes or machines
- A standalone distributed sequencer service
- Stop and stop-limit orders, auctions, and iceberg orders
- Advanced risk management, real-money account handling, brokerage integration,
  and real-world settlement
- Java components

These are tracked in `ROADMAP.md` as future milestones where applicable.

## Consequences

- Contributors can understand and extend the matching-engine core separately
  from application-level adapters and simulation services.
- The engine API must stay clean enough to be wrapped by application services
  without rewriting the core.
- Market-data ingestion and virtual account state must not mutate or become
  hidden responsibilities of the matching-engine core.
- Performance claims for the matching engine apply to the in-memory core, not
  to a full production trading system.

## Alternatives Considered

- Build the full distributed platform first: rejected, too large for the
  current team and hard to test.
- Put external market-data ingestion and account balances inside the matching
  engine: rejected, as this couples independent responsibilities and weakens
  deterministic testing.
- Support many order types at once: rejected, correctness of the basic
  matching rules comes first.

## Supersession and Scope Clarification

**Concurrency scope update:** The original single-threaded v1 decision is superseded by ADR-0002.

The v1 matching engine uses a single-process, multi-threaded architecture:

- Each instrument has one logical matching-engine writer.
- Commands for an instrument are processed in its local sequence order.
- Independent instruments may be processed concurrently within the same process.
- A global ingress sequence provides system-wide command traceability.
- Matching correctness and deterministic per-instrument replay take priority over raw throughput.

This is **in-process parallelism**, not distributed sharding. Instrument workers
are logical execution units within the same application process; they are not
independent services or processes deployed across multiple machines.

**Market-data and simulation scope update:** The v1 application includes
external market-data integration and virtual trading/account simulation, but
these remain separate from the matching-engine core. Their ownership and
failure-isolation boundaries are defined in ADR-0003.

The following non-goals remain unchanged:

- Distributed deployment and distributed multi-symbol sharding across
  processes or machines.
- A standalone distributed sequencer service.
- Public order-entry gateways, persistence, replication, and high availability.
- Real-money trading, brokerage integration, advanced risk management, and
  real-world settlement.

The global sequencer described in ADR-0002 is an internal in-process component,
not a standalone distributed service.

This ADR defines the v1 project scope. Detailed concurrency and sequencing
rules are governed by ADR-0002; market-data and virtual simulation boundaries
are governed by ADR-0003.
