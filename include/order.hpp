#pragma once
#include <cstdint>

using Price   = int64_t;   // integer cents — avoids float equality bugs
using Qty     = int64_t;
using OrderId = uint64_t;

enum class Side      { Buy, Sell };
enum class OrderType { Limit, Market, Cancel };

struct Order {
    OrderId   id;
    Side      side;
    OrderType type;
    Price     price;     // 0 for market orders
    Qty       qty;       // remaining quantity
    Qty       orig_qty;
    int64_t   timestamp; // nanoseconds
};
