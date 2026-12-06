# TradeBook – C++ Limit Order Matching Engine

TradeBook is a C++17-based order matching engine that simulates the core functionality of a financial exchange. It maintains a limit order book, matches buy and sell orders according to price-time priority, processes different order types, and records executed trades.

## Features

- **Order Book Management:** Maintains separate buy and sell order books.
- **Price-Time Priority:** Matches orders using the best available price and FIFO ordering at each price level.
- **Order Types:** Supports Limit and Market orders.
- **Time-in-Force Policies:** Supports Good Till Cancelled (GTC), Immediate or Cancel (IOC), and Fill or Kill (FOK).
- **Partial Execution:** Supports partial order fills and tracks remaining quantities.
- **Order Operations:** Supports placing, cancelling, and modifying active orders.
- **Trade History:** Records executed trades with order IDs, execution prices, and quantities.
- **Market Data:** Provides best bid, best ask, bid-ask spread, and total traded volume.
- **CSV Export:** Exports executed trade records to a CSV file.
- **Performance Benchmarking:** Measures throughput and latency percentiles (P50, P95, P99).
- **Unit Testing:** Tests core matching and order-management scenarios.

## Architecture and Data Structures

The project uses three primary data structures:

| Data structure | Purpose |
|---|---|
| `std::map` | Maintains price levels in sorted order |
| `std::list` | Stores orders at each price level in FIFO order |
| `std::unordered_map` | Provides average O(1) lookup of active orders by ID |

### Matching Logic

- Buy orders match against the lowest available sell price.
- Sell orders match against the highest available buy price.
- Orders at the same price level are processed in FIFO order.
- Executed quantities are deducted from both orders.
- Fully executed resting orders are removed from the book.

## Project Structure

```text
TradeBook/
├── include/
│   ├── Order.h
│   ├── OrderBook.h
│   └── Trade.h
├── src/
│   ├── Order.cpp
│   ├── OrderBook.cpp
│   └── main.cpp
├── tests/
│   └── test_orderbook.cpp
├── benchmarks/
│   └── benchmark.cpp
├── CMakeLists.txt
└── README.md
```

## Build and Run

### Requirements

- C++17-compatible compiler
- CMake 3.16 or later

### Build

```bash
cmake -S . -B build
cmake --build build
```

### Run the application

```bash
./build/tradebook
```

### Run unit tests

```bash
ctest --test-dir build --output-on-failure
```

### Run performance benchmarks

```bash
./build/tradebook_benchmark
```

The benchmark reports order-processing throughput and P50, P95, and P99 latency for different workloads.

## Complexity Analysis

Let:
- P = number of distinct price levels
- L = number of price levels traversed during matching
- K = number of resting orders consumed during matching

| Operation | Complexity |
|---|---|
| Price-level lookup/insertion | O(log P) |
| Active order lookup | O(1) average |
| FIFO insertion/removal at a price level | O(1) |
| Cancellation after order lookup | O(log P) including price-level lookup |
| Matching | Depends on price levels and orders consumed; approximately O(L log P + K) |

## Testing

The test suite covers:

- Order creation
- Order cancellation and repeated cancellation
- Partial order execution
- IOC order handling
- Best bid, best ask, and spread calculations
- Duplicate active order IDs
- Zero-quantity orders
- Market orders without available liquidity
- FOK orders with insufficient liquidity
- FOK orders with sufficient liquidity

## Limitations and Future Improvements

- The engine currently operates in a single-threaded environment.
- Order book state and trade history are maintained in memory.
- It is a matching-engine simulation and is not connected to a live exchange.
- Network communication, persistent storage, and concurrent order processing are outside the current implementation.

## Technologies Used

- C++
- STL (`map`, `list`, `unordered_map`)
- CMake
- CTest
