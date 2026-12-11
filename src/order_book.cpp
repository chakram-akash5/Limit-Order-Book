#include "order_book.hpp"

#include <algorithm>
#include <limits>

namespace lob {

bool OrderBook::is_valid(const Order& order) const noexcept {
    return order.id != 0 &&
           order.price > 0 &&
           order.quantity > 0 &&
           order.instrument_sequence > 0 &&
           (order.side == Side::Buy || order.side == Side::Sell);
}

void OrderBook::rest(Order order) {
    live_order_ids_.insert(order.id);

    if (order.side == Side::Buy) {
        bids_[order.price].push_back(order);
    } else {
        asks_[order.price].push_back(order);
    }
}

SubmitResult OrderBook::submit(Order order) {
    SubmitResult result{};

    if (!is_valid(order)) {
        result.rejection = RejectReason::InvalidOrder;
        return result;
    }

    if (live_order_ids_.contains(order.id)) {
        result.rejection = RejectReason::DuplicateLiveOrderId;
        return result;
    }

    result.accepted = true;
    result.remaining_quantity = order.quantity;

    while (result.remaining_quantity > 0) {
        if (order.side == Side::Buy) {
            if (asks_.empty() || asks_.begin()->first > order.price) {
                break;
            }

            auto level = asks_.begin();
            Order& resting = level->second.front();
            const Quantity traded = std::min(result.remaining_quantity, resting.quantity);

            result.trades.push_back(Trade{
                resting.price,
                traded,
                order.id,
                resting.id
            });

            result.remaining_quantity -= traded;
            resting.quantity -= traded;

            if (resting.quantity == 0) {
                live_order_ids_.erase(resting.id);
                level->second.pop_front();
            }

            if (level->second.empty()) {
                asks_.erase(level);
            }
        } else {
            if (bids_.empty() || bids_.begin()->first < order.price) {
                break;
            }

            auto level = bids_.begin();
            Order& resting = level->second.front();
            const Quantity traded = std::min(result.remaining_quantity, resting.quantity);

            result.trades.push_back(Trade{
                resting.price,
                traded,
                order.id,
                resting.id
            });

            result.remaining_quantity -= traded;
            resting.quantity -= traded;

            if (resting.quantity == 0) {
                live_order_ids_.erase(resting.id);
                level->second.pop_front();
            }

            if (level->second.empty()) {
                bids_.erase(level);
            }
        }
    }

    if (result.remaining_quantity > 0) {
        order.quantity = result.remaining_quantity;
        rest(order);
    }

    return result;
}

std::optional<Price> OrderBook::best_bid() const noexcept {
    if (bids_.empty()) {
        return std::nullopt;
    }

    return bids_.begin()->first;
}

std::optional<Price> OrderBook::best_ask() const noexcept {
    if (asks_.empty()) {
        return std::nullopt;
    }

    return asks_.begin()->first;
}

Quantity OrderBook::quantity_at(Side side, Price price) const noexcept {
    if (side == Side::Buy) {
        const auto level = bids_.find(price);
        if (level == bids_.end()) {
            return 0;
        }

        Quantity total = 0;
        for (const Order& order : level->second) {
            if (order.quantity > std::numeric_limits<Quantity>::max() - total) {
                return std::numeric_limits<Quantity>::max();
            }
            total += order.quantity;
        }
        return total;
    }

    const auto level = asks_.find(price);
    if (level == asks_.end()) {
        return 0;
    }

    Quantity total = 0;
    for (const Order& order : level->second) {
        if (order.quantity > std::numeric_limits<Quantity>::max() - total) {
            return std::numeric_limits<Quantity>::max();
        }
        total += order.quantity;
    }
    return total;
}

} // namespace lob
