#pragma once

#include "order.hpp"

#include <deque>
#include <map>
#include <optional>
#include <unordered_set>
#include <vector>

namespace lob {

struct Trade {
    Price price{};
    Quantity quantity{};
    OrderId aggressor_order_id{};
    OrderId resting_order_id{};
};

enum class RejectReason {
    None,
    InvalidOrder,
    DuplicateLiveOrderId
};

struct SubmitResult {
    bool accepted{};
    RejectReason rejection{RejectReason::None};
    Quantity remaining_quantity{};
    std::vector<Trade> trades;
};

class OrderBook {
public:
    [[nodiscard]] SubmitResult submit(Order order);

    [[nodiscard]] std::optional<Price> best_bid() const noexcept;
    [[nodiscard]] std::optional<Price> best_ask() const noexcept;
    [[nodiscard]] Quantity quantity_at(Side side, Price price) const noexcept;

private:
    using BidLevels = std::map<Price, std::deque<Order>, std::greater<Price>>;
    using AskLevels = std::map<Price, std::deque<Order>>;

    BidLevels bids_;
    AskLevels asks_;
    std::unordered_set<OrderId> live_order_ids_;

    [[nodiscard]] bool is_valid(const Order& order) const noexcept;
    void rest(Order order);
};

} // namespace lob
