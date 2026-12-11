#include <gtest/gtest.h>

#include <type_traits>

#include "order.hpp"

namespace lob {
namespace {

TEST(OrderTest, StoresAllFields)
{
    const Order order{
        42,
        Side::Buy,
        125'000,
        10
    };

    EXPECT_EQ(order.id, 42);
    EXPECT_EQ(order.side, Side::Buy);
    EXPECT_EQ(order.price, 125'000);
    EXPECT_EQ(order.quantity, 10);
}

TEST(OrderTest, RepresentsSellOrders)
{
    const Order order{
        7,
        Side::Sell,
        125'500,
        4
    };

    EXPECT_EQ(order.id, 7);
    EXPECT_EQ(order.side, Side::Sell);
    EXPECT_EQ(order.price, 125'500);
    EXPECT_EQ(order.quantity, 4);
}

TEST(OrderTest, UsesIntegerTypesForPriceAndQuantity)
{
    static_assert(std::is_same_v<Price, std::int64_t>);
    static_assert(std::is_same_v<Quantity, std::uint64_t>);

    SUCCEED();
}

} // namespace
} // namespace lob
