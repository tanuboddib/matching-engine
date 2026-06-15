#pragma once
#include "order_book.hpp"
#include <vector>

class Engine {
public:
    Engine();
    void add_listener(OrderBookListener* l);
    void process(Order order);
private:
    std::vector<OrderBookListener*> listeners_;
    OrderBook book_;
};
