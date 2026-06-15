// CSV replay: ./replay <orders.csv>
// Format: timestamp_ns,order_id,side,type,price_cents,qty
#include <iostream>
#include "../include/engine.hpp"

struct TradeLogger : public OrderBookListener {
    void on_trade(const TradeEvent& t) override {
        std::cout << "TRADE agg=" << t.aggressor_id << " pas=" << t.passive_id
                  << " px=" << t.price << " qty=" << t.qty << "\n";
    }
};

int main(int argc, char** argv) {
    if (argc != 2) { std::cerr << "Usage: " << argv[0] << " <orders.csv>\n"; return 1; }
    // TODO: parse CSV and feed orders to Engine
    std::cout << "Replay tool — TODO: implement CSV parsing\n";
}
