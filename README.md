# Limit Order Book

A C++20 limit order book and matching-engine project focused on market microstructure, deterministic execution, concurrency, and performance-aware systems engineering.

> **Project status:** Under active development. This repository is evolving from its initial implementation toward the architecture described below. Architectural scope and accepted design decisions are documented; not every capability described here should be assumed to be implemented yet.

## Overview

A limit order book organizes resting buy and sell orders by price and execution priority. The matching engine processes incoming commands, applies matching rules, and emits execution events when compatible orders meet.

This project is designed as a multi-instrument virtual trading system with a clearly separated matching-engine core, external market-data integration, and virtual account simulation. The engineering priority is **correctness and deterministic behavior first, followed by measured performance improvements**.

The system is intended for learning, experimentation, and open-source development around:

- Exchange-style order-book mechanics and market microstructure.
- Price-time priority, order lifecycle, and execution semantics.
- C++20 systems programming and data-structure design.
- In-process concurrency and deterministic per-instrument processing.
- Testing, benchmarking, and performance analysis.

## Architectural Model

The v1 design separates external market information from virtual order execution.

```mermaid
flowchart TD
    EXT[External Market Data Provider] --> ADAPTER[Market Data Adapter]
    ADAPTER --> READ[Read-only Market Data Consumers]

    USER[Virtual Users and Bots] --> SIM[Virtual Simulation Layer]
    SIM --> SEQ[Command Admission and Sequencing]
    SEQ --> WORKERS[Per-Instrument Matching Workers]
    WORKERS --> BOOKS[Virtual Order Books and Matching]
    BOOKS --> EVENTS[Virtual Execution Events]
    EVENTS --> ACCOUNTS[Virtual Account and Ledger Layer]

    READ -. reference data only .-> UI[Market Displays and Analytics]
    ACCOUNTS --> UI
```

**Important boundary:** External market data is reference information for displays and analytics. It does not create, modify, cancel, or execute virtual orders. Only accepted virtual commands enter the matching-engine command stream. Virtual executions update virtual accounts; they are not real exchange trades.

The diagram represents the intended system architecture, not a claim that every component is already implemented.

## Matching-Engine Design

The matching-engine core is scoped around:

- Multiple instruments with independent order-book state.
- Limit and market orders, with additional time-in-force and order restrictions defined in the project scope.
- Price-time priority: better prices take precedence; orders at the same price follow FIFO priority.
- Partial fills and execution events.
- Cancellation and modification workflows.
- Top-of-book and market-depth queries.
- Deterministic matching behavior for a given instrument and accepted command sequence.

### Matching Invariants

Correctness is a requirement, not a performance trade-off. The design records invariants including:

- Better price has priority over worse price.
- FIFO is preserved at the same price level.
- Trades execute at the resting order's price.
- Partial fills conserve order quantity across counterparties.
- Fill-or-kill (FOK) orders execute completely or not at all.
- Fully filled orders are not left active.
- A completed command must not leave an invalid crossed resting book.

These rules are specified in the accepted architecture decisions and will be enforced through implementation and tests.

## Concurrency and Sequencing

The accepted v1 model is **single-process and multi-threaded**, using hybrid sequencing:

- A global ingress sequence identifies the system-wide order in which commands are accepted.
- Each instrument has its own monotonically increasing sequence.
- One logical matching writer mutates a given instrument's book at a time.
- Independent instruments may be processed concurrently.
- Global ingress order provides traceability; it does not require matching completion across instruments to be globally serialized.

This is in-process parallelism, not distributed sharding. Deterministic matching is defined per instrument; cross-instrument completion timing is not required to be deterministic.

## Market Data and Virtual Simulation

The broader application has two separate data paths:

| Domain | Responsibility |
|---|---|
| External market data | Ingest and normalize source data for read-only displays, charts, and analytics |
| Virtual simulation | Admit virtual user and bot commands and coordinate simulated trading |
| Matching engine | Own virtual order books, matching priority, and virtual execution events |
| Virtual account layer | Own simulated balances, holdings, and account state |

The matching engine does not own external feed state, virtual balances, holdings, or settlement. Market-data outages must not mutate virtual order books, and virtual matching must not depend on a live external feed.

No real funds, brokerage accounts, or real-world settlement are involved.

## Engineering Priorities

1. **Correctness:** define and test matching and state invariants.
2. **Determinism:** make per-instrument results reproducible from the same initial state and accepted command stream.
3. **Concurrency safety:** preserve single-writer ownership per instrument while allowing independent instruments to progress concurrently.
4. **Observability:** retain sequencing metadata and produce useful execution/event traces.
5. **Performance:** benchmark representative workloads and optimize based on measurements, not assumptions.

Performance evaluation is expected to consider throughput, p50/p99/p99.9 latency, queueing delay, sequencer contention, memory use, and allocation behavior. No latency or throughput guarantees are claimed at this stage.

## Technology

| Component | Technology |
|---|---|
| Language | C++20 |
| Build system | CMake |
| Version control | Git |

## Design Documentation

Architecture decisions are recorded as Architecture Decision Records (ADRs):

- [ADR-0001 — Scope and Non-Goals](docs/adr/0001-scope-and-non-goals.md)
- [ADR-0002 — Concurrency and Sequencing](docs/adr/0002-concurrency-and-sequencing.md)
- [ADR-0003 — Market Data and Virtual Simulation Boundaries](docs/adr/0003-market-data-and-simulation-boundaries.md)

These documents define the accepted design constraints and explain the trade-offs behind them.

## Project Status

**Under active development.**

The architecture is being specified incrementally before the corresponding components are implemented. The current repository may not yet provide the complete system described in this document. Build instructions, runnable examples, benchmark results, and implementation-specific guarantees will be added when they are verified against the codebase.

## Project Leadership

- **[Akash Kumar Chakram](https://github.com/chakram-akash5)** — Co-Lead & Maintainer
- **[Ankita Pandit](https://github.com/ankitapandit939)** — Co-Lead & Maintainer
- **[Debam DAS](https://github.com/debam06)** -- Co-Lead & Maintainer

The co-leads guide the project's technical direction, architecture, reviews, and community development.

## Contributing

Contributions and technical discussions are welcome, particularly around C++, market microstructure, matching correctness, testing, and systems engineering.

For substantial design or behavioral changes, open an issue for discussion before submitting a pull request. Please keep proposed changes consistent with the accepted ADRs, or include the rationale for changing an existing decision.

## License

Distributed under the [MIT License](LICENSE).
