#include <gtest/gtest.h>
#include "../include/engine.hpp"

Order lmt(OrderId id, Side s, Price px, Qty q){ return {id,s,OrderType::Limit,px,q,q,0}; }
Order mkt(OrderId id, Side s, Qty q)          { return {id,s,OrderType::Market,0,q,q,0}; }

struct Recorder : public OrderBookListener {
    std::vector<TradeEvent> trades;
    void on_trade(const TradeEvent& t) override { trades.push_back(t); }
};

TEST(Matching, BasicCross) {
    Recorder r; Engine e; e.add_listener(&r);
    e.process(lmt(1,Side::Sell,10000,100));
    e.process(lmt(2,Side::Buy, 10100,100));
    ASSERT_EQ(r.trades.size(),1u);
    EXPECT_EQ(r.trades[0].price,10000); EXPECT_EQ(r.trades[0].qty,100);
}
TEST(Matching, PriceTimePriority) {
    Recorder r; Engine e; e.add_listener(&r);
    e.process(lmt(1,Side::Buy,10000,100));  // earlier
    e.process(lmt(2,Side::Buy,10000,100));  // later
    e.process(lmt(3,Side::Sell,10000,50));
    ASSERT_FALSE(r.trades.empty());
    EXPECT_EQ(r.trades[0].passive_id,1u);
}
TEST(Matching, PartialFill) {
    Recorder r; Engine e; e.add_listener(&r);
    e.process(lmt(1,Side::Buy,10000,100));
    e.process(lmt(2,Side::Sell,10000,40));
    ASSERT_EQ(r.trades.size(),1u); EXPECT_EQ(r.trades[0].qty,40);
}
TEST(Matching, MarketSweeps) {
    Recorder r; Engine e; e.add_listener(&r);
    e.process(lmt(1,Side::Buy,10000,50));
    e.process(lmt(2,Side::Buy, 9900,50));
    e.process(mkt(3,Side::Sell,80));
    EXPECT_GE(r.trades.size(),1u);
}
TEST(Matching, CancelPreventsMatch) {
    Recorder r; Engine e; e.add_listener(&r);
    e.process(lmt(1,Side::Buy,10000,100));
    e.process({1,Side::Buy,OrderType::Cancel,0,0,0,0});
    e.process(lmt(2,Side::Sell,10000,100));
    EXPECT_TRUE(r.trades.empty());
}

int main(int argc,char** argv){ testing::InitGoogleTest(&argc,argv); return RUN_ALL_TESTS(); }
