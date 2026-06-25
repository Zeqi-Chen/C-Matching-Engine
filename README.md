# Trading-Matching-Engine

> A lightweight limit order matching engine in C — with SQL schema for trade persistence

---

## 📖 Motivation

As a Computer Science student pursuing a Minor in Economics, I wanted to build a project that directly intersects programming with economic concepts. Curious about how electronic trading venues clear positions, I decided to map out the fundamental mechanics of a financial exchange using raw data structures. This engine maintains an in-memory limit order book to execute buy and sell orders based on deterministic economic parameters.

---

## ⚙️ Core Features

- **In-Memory Order Book**: Tracks active orders using linked lists for efficient insertion and removal upon cross-matching.
- **Price-Time Priority**: Automatically structures incoming bids in descending price order and asks in ascending price order.
- **Partial Fills**: Dynamically splits large orders across existing counterparties until liquidity conditions relax or price bounds break.
- **Real-Time Matching**: Automatically executes matching logic whenever a new order is submitted.

---

## 📦 File Architecture

```text
Trading-Matching-Engine/
├── main.c          # Core engine implementation
├── mock_data.sql   # Database schema for order history persistence
└── README.md       # Project documentation
```

---

## 🚀 Quick Start Guide

### Compile

Use GCC to compile the source file:

gcc main.c -o matching_engine

### Run

Execute the compiled binary:

./matching_engine

---

## 🧪 Sample Output

--- Mock Trading Engine Start ---

1. Limit Sell: 100 AAPL @ $150.50
2. Limit Buy: 50 AAPL @ $149.00 (Should not match)
3. Limit Buy: 120 AAPL @ $151.00 (Should match 100 shares)

[TRADE] Order #3 matches #1 | 100 shares @ $150.50

---

## 🗄️ Data Persistence Strategy

While the engine performs all operations in memory to remain lightweight, real-world trading systems require transactional persistence. The included `mock_data.sql` script outlines a standard schema for auditing trade histories, demonstrating how this engine could be extended with a persistent storage layer.

---

## 👨‍💻 Author

Zeqi Chen (George)

McMaster Computer Science Student · Minor in Economics  

*Building bridges between code and financial markets*