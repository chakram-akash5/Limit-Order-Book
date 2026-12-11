#pragma once

#include <cstdint>

namespace lob {

using OrderId = std::uint64_t;
using Price = std::int64_t;
using Quantity = std::uint64_t;
using Sequence = std::uint64_t;

enum class Side {
    Buy,
    Sell
};

struct Order {
    OrderId id{};
    Side side{};
    Price price{};
    Quantity quantity{};
    Sequence instrument_sequence{};
};

} // namespace lob
