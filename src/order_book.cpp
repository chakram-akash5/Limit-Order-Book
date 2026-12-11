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

    auto insert_by_sequence = [&order](auto& levels) {
        auto& queue = levels[order.price];
        const auto position = std::lower_bound(
            queue.begin(),
            queue.end(),
            order.instrument_sequence,
            [](const Order& resting, Sequence sequence) {
                return resting.instrument_sequence < sequence;
            }
        );
        queue.insert(position, order);
    };

    if (order.side == Side::Buy) {
        insert_by_sequence(bids_);
    } else {
        insert_by_sequence(asks_);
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
    const auto sum_level = [](const auto& levels, Price level_price) {
        const auto level = levels.find(level_price);
        if (level == levels.end()) {
            return Quantity{0};
        }

        Quantity total = 0;
        for (const Order& order : level->second) {
            if (order.quantity > std::numeric_limits<Quantity>::max() - total) {
                return std::numeric_limits<Quantity>::max();
            }
            total += order.quantity;
        }
        return total;
    };

    return side == Side::Buy
        ? sum_level(bids_, price)
        : sum_level(asks_, price);
}

} // namespace lob
