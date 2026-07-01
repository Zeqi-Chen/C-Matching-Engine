# Trading Matching Engine

A small educational project written in C that simulates the basic workflow of a limit order book.

The goal of this project is not to build a production trading system, but to practice core data structures while exploring how electronic markets match buy and sell orders.

---

## Motivation

As a Computer Science student with an interest in Economics, I wanted to build a project that combines ideas from both fields.

This project focuses on one of the core components of an electronic exchange: matching buy and sell orders using simple price-time priority.

I intentionally kept the implementation lightweight so that the entire matching process can be understood directly from the source code.

---

## Features

- Store buy and sell orders using linked lists.
- Maintain buy and sell books in sorted order.
- Match orders using basic price-time priority.
- Support partial order fills.
- Display executed trades in the terminal.

---

## Project Structure

```text
Trading-Matching-Engine/
├── main.c          # Matching engine implementation
├── mock_data.sql   # Example SQL schema for storing executed orders
└── README.md
```

---

## SQL Practice

The matching engine itself runs entirely in memory.

The included `mock_data.sql` file demonstrates a simple relational schema that could be used to store executed orders. It is intentionally minimal because the focus of this project is the matching algorithm rather than database development.

---

## Build & Run

```bash
gcc main.c -o matching_engine
./matching_engine
```

---

## Future Improvements

- Replace linked lists with more efficient data structures.
- Support multiple trading symbols.
- Load orders from external files.
- Connect the engine to a real database.

---

Created by Zeqi Chen (George)

Computer Science student interested in software development, music technology, and financial systems.
