#pragma once
#include "order.hpp"
#include <deque>

struct PriceLevel {
    Price              price     = 0;
    Qty                total_qty = 0;
    std::deque<Order*> orders;          // front = earliest = fills first

    void add(Order* o)  { orders.push_back(o); total_qty += o->qty; }
    bool empty() const  { return orders.empty(); }
};
