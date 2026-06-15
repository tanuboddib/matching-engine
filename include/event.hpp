#pragma once
#include "order.hpp"

struct FillEvent  { OrderId order_id; Qty fill_qty; Price fill_price; bool is_aggressor; };
struct TradeEvent { OrderId aggressor_id; OrderId passive_id; Qty qty; Price price; };
struct CancelEvent{ OrderId order_id; };
struct BookUpdateEvent { Price best_bid; Price best_ask; Qty bid_qty; Qty ask_qty; };

class OrderBookListener {
public:
    virtual void on_fill(const FillEvent&)             {}
    virtual void on_trade(const TradeEvent&)           {}
    virtual void on_cancel(const CancelEvent&)         {}
    virtual void on_book_update(const BookUpdateEvent&){}
    virtual ~OrderBookListener() = default;
};
