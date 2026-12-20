
# MercuryX

### A C++ Stock Exchange Simulator & Limit Order Matching Engine

MercuryX is a stock exchange simulator built in modern C++. It implements the core mechanics of an electronic exchange, including order management, price-time priority matching, partial executions, and trade generation.

The project is designed to explore the systems engineering principles behind trading infrastructure, with a focus on efficient data structures, deterministic matching behavior, performance measurement, and eventually multi-client exchange simulation.

> **Status:** Core order book and matching engine are under active development. Networking, multi-user trading, and exchange-level performance analytics are planned extensions.

---

## Overview

At the heart of an electronic exchange is a matching engine that continuously processes incoming orders and matches compatible buyers and sellers.

MercuryX models this process using a price-time priority order book, where:

- The highest-priced buy order has the highest priority.
- The lowest-priced sell order has the highest priority.
- Orders at the same price are matched in FIFO order.
- Incoming orders execute against compatible resting orders.
- Orders can be partially filled or fully executed.
- Unmatched quantities remain in the order book.
- Every execution generates a trade record.

The goal is to build a modular, extensible exchange engine that can evolve from a local simulation into a client-server trading system.

## Features

### Core Exchange Engine

- Buy and sell limit orders
- Order placement and cancellation
- Order lifecycle and status management
- Price-time priority matching
- Partial and complete order execution
- Trade generation and execution history
- Multi-symbol order book organization

### Order Book

Each ticker maintains its own order book, consisting of separate buy and sell sides.

| Side | Priority |
|---|---|
| Buy orders | Highest price first |
| Sell orders | Lowest price first |
| Orders at the same price | FIFO |

The order book uses ordered price levels and queues to maintain matching priority.

### Matching Engine

The matching engine processes incoming orders against the best available opposing orders.

For example:

A BUY order arrives for 10 shares at a limit price of 100.

The order book contains:

| Sell Price | Quantity |
|---|---:|
| 98 | 4 |
| 99 | 3 |
| 101 | 8 |

The engine executes:

- 4 shares at 98
- 3 shares at 99

The remaining 3 shares stay open in the order book because the next sell order exceeds the incoming buy limit.

Execution occurs at the resting order's price.

### Order Lifecycle

Orders move through the following states:

- `Open`
- `PartiallyFilled`
- `Filled`
- `Cancelled`

The engine tracks remaining quantity and prevents invalid executions beyond an order's available quantity.

---

## Architecture

MercuryX is organized into separate components with clear responsibilities.

```text
                 MercuryX Exchange
                        |
                        v
                  MatchingEngine
                        |
                        v
                    OrderBook
                        |
              +---------+---------+
              |                   |
              v                   v
       SymbolOrderBook        Order Index
              |
       +------+------+
       |             |
       v             v
    Buy Book      Sell Book
       |             |
       v             v
    Price Levels  Price Levels
       |             |
       v             v
    FIFO Queues   FIFO Queues

       Orders ---> Trade Records
```

### Components

| Component | Responsibility |
|---|---|
| `Order` | Stores order attributes, remaining quantity, and status |
| `SymbolOrderBook` | Maintains buy and sell price levels for one ticker |
| `OrderBook` | Manages order ownership, indexing, and active orders |
| `MatchingEngine` | Applies matching rules and generates executions |
| `Trade` | Represents an execution between a buy and sell order |

### Design Principles

- Separation of order storage and matching logic
- Efficient price-level lookup
- FIFO ordering within each price level
- Explicit order ownership
- Non-owning references within price-level queues
- Modular components suitable for unit and integration testing

---

## Technology Stack

- **Language:** C++
- **Build System:** CMake
- **Data Structures:** STL containers (`std::map`, `std::deque`, `std::unordered_map`, `std::unique_ptr`)
- **Testing:** C++ test executables
- **Development Environment:** Linux / Ubuntu

---

## Project Structure

```text
MercuryX/
├── include/
│   ├── enums.h
│   ├── order.h
│   ├── trade.h
│   ├── symbolOrderBook.h
│   ├── orderBook.h
│   └── matchingEngine.h
│
├── src/
│   ├── orders.cpp
│   ├── trade.cpp
│   ├── symbolOrderBook.cpp
│   ├── orderBook.cpp
│   └── matchingEngine.cpp
│
├── tests/
│   ├── orderTests.cpp
│   ├── symbolOrderBookTests.cpp
│   ├── orderBookTests.cpp
│   ├── matchingEngineTests.cpp
│   └── exchangeIntegrationTests.cpp
│
├── CMakeLists.txt
└── README.md
```

---

## Getting Started

### Prerequisites

- A C++ compiler supporting C++17 or later
- CMake 3.16+
- Git

On Ubuntu:

```bash
sudo apt update
sudo apt install build-essential cmake git
```

### Clone the Repository

```bash
git clone https://github.com/YOUR_USERNAME/MercuryX.git
cd MercuryX
```

### Build

```bash
cmake -S . -B build
cmake --build build -j$(nproc)
```

### Run Tests

```bash
ctest --test-dir build --output-on-failure
```

If tests are registered as individual executable targets in your CMake configuration, you can also run them directly from the build directory.

---

## Development Roadmap

MercuryX is being developed incrementally, from a core matching engine toward a more complete exchange simulator.

- [x] Order representation and lifecycle
- [x] Per-symbol order book
- [x] Buy and sell price-level organization
- [x] Order storage and indexing
- [x] Price-time priority matching
- [x] Partial order execution
- [x] Trade record generation
- [x] Core unit tests
- [ ] Interactive exchange CLI
- [ ] Exchange service abstraction
- [ ] TCP-based client-server architecture
- [ ] Multiple clients trading against one shared order book
- [ ] Order status and execution updates for clients
- [ ] Execution latency tracking
- [ ] CSV-based order and trade logging
- [ ] Automated multi-client load testing
- [ ] Throughput and latency benchmarking
- [ ] REST API
- [ ] React-based exchange dashboard

---

## Future Vision

The long-term goal is to evolve MercuryX into a multi-client exchange simulator where independent clients connect to a central exchange and submit orders to a shared matching engine.

```text
Terminal Client 1 ──┐
Terminal Client 2 ──┤
Terminal Client 3 ──┼──> MercuryX Exchange Server
Terminal Client N ──┘              |
                                   v
                             Matching Engine
                                   |
                                Order Book
                                   |
                                   v
                             Trade Records
                                   |
                                   v
                         Execution & Latency Metrics
```

This will enable experimentation with:

- Concurrent order submission
- Exchange request processing
- Order execution latency
- Throughput under load
- Client-server communication
- Trading system performance analysis

---

## Disclaimer

MercuryX is an educational and systems engineering project intended to simulate exchange mechanics and explore trading infrastructure design.

It is not connected to a real stock exchange and is not intended for live financial trading.

---

## License

A license has not yet been selected. Licensing terms will be added when the project license is established.
