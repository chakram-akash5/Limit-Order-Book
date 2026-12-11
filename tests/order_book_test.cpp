#include <gtest/gtest.h>

#include "order_book.hpp"

namespace lob {
namespace {

TEST(OrderBookTest, RestsNonCrossingBuyAndSellOrders) {
    OrderBook book;

    const SubmitResult buy = book.submit(Order{1, Side::Buy, 100, 5, 1});
    const SubmitResult sell = book.submit(Order{2, Side::Sell, 105, 7, 2});

    ASSERT_TRUE(buy.accepted);
    ASSERT_TRUE(sell.accepted);
    EXPECT_EQ(book.best_bid(), 100);
    EXPECT_EQ(book.best_ask(), 105);
    EXPECT_EQ(book.quantity_at(Side::Buy, 100), 5);
    EXPECT_EQ(book.quantity_at(Side::Sell, 105), 7);
}

TEST(OrderBookTest, ExecutesAtRestingAskPrice) {
    OrderBook book;
    ASSERT_TRUE(book.submit(Order{1, Side::Sell, 101, 4, 1}).accepted);

    const SubmitResult result = book.submit(Order{2, Side::Buy, 105, 4, 2});

    ASSERT_TRUE(result.accepted);
    ASSERT_EQ(result.trades.size(), 1);
    EXPECT_EQ(result.trades[0].price, 101);
    EXPECT_EQ(result.trades[0].quantity, 4);
    EXPECT_EQ(result.trades[0].aggressor_order_id, 2);
    EXPECT_EQ(result.trades[0].resting_order_id, 1);
    EXPECT_EQ(result.remaining_quantity, 0);
    EXPECT_FALSE(book.best_ask().has_value());
}

TEST(OrderBookTest, PreservesRemainingQuantityAfterPartialFill) {
    OrderBook book;
    ASSERT_TRUE(book.submit(Order{1, Side::Sell, 101, 10, 1}).accepted);

    const SubmitResult result = book.submit(Order{2, Side::Buy, 105, 4, 2});

    ASSERT_TRUE(result.accepted);
    ASSERT_EQ(result.trades.size(), 1);
    EXPECT_EQ(result.trades[0].quantity, 4);
    EXPECT_EQ(book.quantity_at(Side::Sell, 101), 6);
    EXPECT_EQ(book.best_ask(), 101);
}

TEST(OrderBookTest, RestsUnfilledIncomingQuantity) {
    OrderBook book;
    ASSERT_TRUE(book.submit(Order{1, Side::Sell, 101, 3, 1}).accepted);

    const SubmitResult result = book.submit(Order{2, Side::Buy, 105, 8, 2});

    ASSERT_TRUE(result.accepted);
    ASSERT_EQ(result.trades.size(), 1);
    EXPECT_EQ(result.trades[0].quantity, 3);
    EXPECT_EQ(result.remaining_quantity, 5);
    EXPECT_EQ(book.quantity_at(Side::Buy, 105), 5);
    EXPECT_EQ(book.best_bid(), 105);
}

TEST(OrderBookTest, UsesPricePriorityBeforeOlderWorsePricedAsk) {
    OrderBook book;
    ASSERT_TRUE(book.submit(Order{1, Side::Sell, 103, 2, 1}).accepted);
    ASSERT_TRUE(book.submit(Order{2, Side::Sell, 101, 3, 2}).accepted);

    const SubmitResult result = book.submit(Order{3, Side::Buy, 105, 3, 3});

    ASSERT_TRUE(result.accepted);
    ASSERT_EQ(result.trades.size(), 1);
    EXPECT_EQ(result.trades[0].resting_order_id, 2);
    EXPECT_EQ(result.trades[0].price, 101);
    EXPECT_EQ(book.quantity_at(Side::Sell, 103), 2);
}

TEST(OrderBookTest, UsesFifoWithinTheSamePriceLevel) {
    OrderBook book;
    ASSERT_TRUE(book.submit(Order{1, Side::Sell, 101, 2, 1}).accepted);
    ASSERT_TRUE(book.submit(Order{2, Side::Sell, 101, 3, 2}).accepted);

    const SubmitResult result = book.submit(Order{3, Side::Buy, 101, 4, 3});

    ASSERT_TRUE(result.accepted);
    ASSERT_EQ(result.trades.size(), 2);
    EXPECT_EQ(result.trades[0].resting_order_id, 1);
    EXPECT_EQ(result.trades[0].quantity, 2);
    EXPECT_EQ(result.trades[1].resting_order_id, 2);
    EXPECT_EQ(result.trades[1].quantity, 2);
    EXPECT_EQ(book.quantity_at(Side::Sell, 101), 1);
}

TEST(OrderBookTest, RejectsInvalidAndDuplicateLiveOrders) {
    OrderBook book;

    const SubmitResult invalid = book.submit(Order{1, Side::Buy, 0, 5, 1});
    EXPECT_FALSE(invalid.accepted);
    EXPECT_EQ(invalid.rejection, RejectReason::InvalidOrder);

    ASSERT_TRUE(book.submit(Order{2, Side::Buy, 100, 5, 2}).accepted);
    const SubmitResult duplicate = book.submit(Order{2, Side::Buy, 99, 1, 3});
    EXPECT_FALSE(duplicate.accepted);
    EXPECT_EQ(duplicate.rejection, RejectReason::DuplicateLiveOrderId);
}

} // namespace
} // namespace lob
