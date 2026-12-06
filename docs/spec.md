# Matching Engine Specification (v1)

This document defines the behavior the engine must follow. Tests are written
against this document.

## 1. Terms

- **Side**: BUY (bid) or SELL (ask).
- **Price**: integer number of ticks. Floating point is never used.
- **Quantity**: positive integer number of lots.
- **Resting order**: an order sitting in the book.
- **Aggressor (incoming) order**: the order being processed now.
- **Crossing**: a BUY crosses when its price is greater than or equal to the
  best ask. A SELL crosses when its price is less than or equal to the best
  bid.

## 2. Order Fields

Each order has: id (unique), side, price, quantity, type, time-in-force,
and a sequence number assigned on arrival.

## 3. Priority Rules

1. Better price first (higher bid, lower ask).
2. At the same price, earlier sequence number first (FIFO).

## 4. Matching Rules

1. An incoming order is matched against the opposite side while it crosses
   and has remaining quantity.
2. Matching starts at the best price level and walks outward.
3. A trade executes at the **resting order's price**, not the aggressor's.
4. Fill quantity is the minimum of the two remaining quantities.
5. Resting orders that become fully filled are removed.
6. If quantity remains after matching, behavior depends on order type
   (see section 5).

## 5. Order Types

| Type | Behavior |
|---|---|
| Limit (GTC) | Match what crosses; rest the remainder in the book |
| Market | Match at any price; unfilled remainder is cancelled, never rested |
| IOC | Match what crosses; cancel the remainder |
| FOK | Execute only if the full quantity can be filled immediately; otherwise cancel entirely with no trades |
| Post-only | If it would cross, reject it; otherwise rest it |

## 6. Cancel and Modify

- Cancel removes a resting order by id. Cancelling an unknown or already
  filled order returns a rejection.
- Reducing quantity keeps the order's time priority.
- Increasing quantity or changing price is treated as cancel plus new order
  and loses time priority.

## 7. Outputs

The engine emits events in a deterministic order:
accepted, rejected(reason), trade(price, quantity, aggressor id,
resting id), cancelled, and book-update.

## 8. Invariants (must always hold)

1. The book is never crossed: best bid is strictly lower than best ask after
   every operation.
2. Quantity conservation: total quantity filled for an order never exceeds
   its original quantity.
3. Every trade price equals the resting order's price.
4. Within a price level, orders are in arrival order.
5. No order appears in the book with zero remaining quantity.
6. Order ids are unique among live orders.

## 9. Determinism Rules

- The engine does not read the wall clock. Time or sequence numbers are
  supplied as input.
- No dependence on thread timing, random numbers, or hash iteration order.
- Replaying the same input sequence must produce byte-identical output.

## 10. Rejection Reasons

Invalid quantity, invalid price, duplicate order id, unknown order id,
post-only would cross, FOK cannot be filled.

## 11. Testing Plan

- Unit tests for each rule above.
- Randomized tests that generate order streams and check all invariants.
- Differential tests comparing the optimized engine with the reference
  implementation on identical input.
- Replay tests with recorded input and expected output files.