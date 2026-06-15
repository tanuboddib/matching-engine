# Matching Engine — Central Limit Order Book

Complete central limit order book in C++17. Price-time priority matching.

## Features
- Order types: Limit, Market, Cancel
- O(1) cancel via `unordered_map` order ID lookup
- Observer pattern for fill/trade/cancel events
- CSV replay tool: feed an order file, get a trade log
- Per-order fill latency in nanoseconds

## Performance targets

| Metric | Target |
|--------|--------|
| Throughput | > 1M orders/sec |
| Median fill latency | < 1 µs |
| P99 fill latency | < 5 µs |
| Cancel latency | < 200 ns |

## Build

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release && cmake --build .
./test_matching
./replay ../data/sample_orders.csv
```

## Data structures

```
Bids: std::map<Price, PriceLevel, std::greater<Price>>  // highest first
Asks: std::map<Price, PriceLevel>                        // lowest first
Per level: std::deque<Order*>                            // FIFO time priority
Cancel:   std::unordered_map<OrderId, Order*>            // O(1) lookup
```
