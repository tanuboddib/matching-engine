#pragma once
// TODO: implement OrderBook — see Project2_Matching_Engine.docx for full spec

#include "price_level.hpp"
#include "event.hpp"
#include <map>
#include <unordered_map>
#include <functional>

class OrderBook {
public:
    explicit OrderBook(OrderBookListener* listener = nullptr);

    void  submit(Order order);  // routes to match() or add_to_book()
    void  cancel(OrderId id);

    Price best_bid() const;
    Price best_ask() const;

private:
    void match(Order& incoming);
    void add_to_book(Order* order);

    // TODO: fill in data members
    // std::map<Price, PriceLevel, std::greater<Price>> bids_;
    // std::map<Price, PriceLevel>                      asks_;
    // std::unordered_map<OrderId, Order*>              orders_by_id_;
    OrderBookListener* listener_;
};
