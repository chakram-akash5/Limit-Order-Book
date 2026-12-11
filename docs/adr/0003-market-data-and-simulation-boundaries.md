# ADR-0003: Market Data and Virtual Simulation Boundaries

- **Status:** Accepted
- **Date:** 2026-12-12
- **Deciders:** @chakram-akash5, @ankitapandit939

## 1. Context

The project combines two different concerns:

1. External market data, which represents information received from real-world
   market-data sources.
2. A virtual trading simulation, in which users and bots submit simulated
   orders to our own matching engine.

If these concerns are mixed, external price updates could be mistaken for
execution instructions, virtual trades could be confused with real trades,
and failures in a market-data feed could incorrectly affect matching state.

The architecture must keep market-data ingestion, virtual order execution,
and virtual account state separate while allowing the application to present
them together.

## 2. Decision

The v1 application will integrate external market data and provide a virtual
trading simulation. These capabilities are separate from the matching-engine
core and communicate through explicit interfaces and events.

### 2.1 External market-data boundary

- External market data is received through a dedicated market-data adapter.
- The adapter is responsible for source-specific ingestion and normalization
  into project-defined market-data events.
- External data may be used for reference information, market displays,
  charts, and other read-only presentation or analytics features.
- External market-data updates must never directly create, modify, cancel, or
  execute virtual orders.
- External prices are not execution prices for the virtual matching engine.
- Source identity and relevant source timestamps or sequence metadata should
  be retained where provided by the source.
- The selected provider, feed protocol, licensing, reconnect policy, stale-data
  policy, and storage strategy require separate implementation decisions.

### 2.2 Virtual order and matching boundary

- Only commands submitted to the virtual trading simulation may enter the
  virtual matching-engine command stream.
- The matching engine maintains its own independent order-book state for each
  supported instrument.
- Virtual trades are generated exclusively by the matching engine according
  to its matching rules and accepted virtual commands.
- A virtual trade is a simulated result; it is not a real exchange execution
  and must never be represented as one.
- External market-data events do not change resting virtual orders, matching
  priority, or the matching-engine sequence numbers.

### 2.3 Virtual accounts and balances

- Virtual users and bots interact through virtual accounts.
- The simulation/account layer owns virtual cash balances, virtual holdings,
  and account-level simulation state.
- The matching-engine core is responsible for order-book matching and
  execution events; it does not own account balances, holdings, or settlement.
- The simulation/account layer consumes virtual execution events and applies
  the corresponding simulated account updates.
- Basic simulation-level account checks may be performed outside the matching
  engine. Their exact rules, reservation behavior, and atomicity guarantees
  require a separate specification.
- No real funds, brokerage accounts, or real-world settlement are involved.

### 2.4 Failure isolation

- A market-data provider outage or stale feed must not corrupt or silently
  mutate virtual order-book state.
- Market-data availability and freshness must be represented separately from
  virtual matching-engine availability.
- The virtual matching engine must not require a live external market-data
  connection to process already valid virtual commands.
- If the application cannot obtain current external data, it must not present
  stale or unavailable data as live.

## 3. Logical data flow

The intended logical boundaries are:

1. External provider data enters the market-data adapter.
2. The adapter validates and normalizes source updates.
3. Normalized market data is delivered to read-only consumers such as market
   displays, charts, and reference-data views.
4. Virtual users and bots submit virtual order commands through the simulation
   layer.
5. Accepted virtual commands enter the matching engine and update its own
   instrument order books.
6. Matching results produce virtual execution events.
7. The simulation/account layer consumes those events and updates virtual
   balances and holdings.

The market-data path and virtual execution path may be correlated for display
or analytics, but they must not share mutable order-book state.

## 4. Ownership boundaries

| Component | Owns | Must not own |
|---|---|---|
| Market-data adapter | External feed ingestion and normalization | Virtual orders, fills, balances |
| Market-data consumers | Reference data, charts, market displays | Matching-engine mutations |
| Virtual simulation layer | Virtual users, bots, account state, virtual command admission | External feed truth |
| Matching-engine core | Virtual order books, matching priority, virtual execution events | Real exchange execution, account balances, settlement |

## 5. Consequences

### Benefits

- Real market information can be displayed without contaminating simulated
  execution.
- Matching-engine behavior remains deterministic relative to its own accepted
  virtual command stream.
- Market-data outages are isolated from virtual matching.
- Account and simulation concerns can evolve without coupling them to the
  matching-engine core.
- The UI can clearly distinguish external market information from simulated
  orders and trades.

### Costs

- Separate data models and interfaces are required.
- The application must clearly label external data and simulated results.
- Event correlation and account updates require careful design.
- Provider-specific ingestion, freshness, and failure handling add complexity.

## 6. Deferred design decisions

The following require separate specifications or implementation decisions:

- External market-data provider selection and licensing.
- Feed protocol, subscriptions, reconnects, and rate limits.
- Source timestamp handling, sequence gaps, stale-data detection, and recovery.
- Instrument identity mapping between external symbols and internal IDs.
- Market-data storage, retention, and historical replay.
- Virtual account funding, holdings, and balance model.
- Pre-trade virtual checks and balance/position reservation policy.
- Atomicity and idempotency of virtual account updates from execution events.
- Whether and how external reference prices are used for simulation analytics.
- UI/API contracts and event schemas between these components.

These decisions must preserve the ownership and failure-isolation boundaries
defined in this ADR.

## 7. Final architectural principle

**Real data informs the simulation. Virtual commands drive the matching engine. Simulated executions update virtual accounts. These are separate domains.**
