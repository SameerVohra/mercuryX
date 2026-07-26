# MercuryX --- Guided Learning Roadmap

> **Goal:** Build a terminal-based stock exchange simulator while
> learning C++, data structures, OOP, and basic market mechanics. This
> roadmap is designed so you learn by solving problems instead of
> copying code.

------------------------------------------------------------------------

# Learning Philosophy

**Rule #1:** Don't copy code.

For every milestone:

1.  Understand the problem.
2.  Design the data structures.
3.  Attempt an implementation.
4.  Test it.
5.  Ask for hints only when you're stuck.
6.  Refactor after it works.

Think of ChatGPT as your senior engineer---not a code generator.

------------------------------------------------------------------------

# Final Project

**MercuryX --- Terminal-Based Stock Exchange Simulator**

Features to build over time:

-   Limit Order Book
-   Matching Engine
-   Trade History
-   Analytics
-   Market Replay
-   Performance Benchmarking
-   Persistence
-   Networking (optional)
-   Multithreading (advanced)

------------------------------------------------------------------------

# Roadmap

## Phase 0 --- Understand the Problem

Before writing code, answer:

Imagine a trader submits:

BUY 100 AAPL @150

What information must the exchange remember?

Write your own list before coding.

Questions:

-   What makes one order unique?
-   What fields never change?
-   What fields can change?
-   What is the minimum information needed?

------------------------------------------------------------------------

## Phase 1 --- Design the Order Class

Create a design (not code yet).

Questions:

-   What is an Order?
-   Which fields should be private?
-   Which operations should be public?
-   Should every order have a unique ID?
-   Should it store a timestamp?

Deliverable:

Draw the class on paper or in Markdown before coding.

------------------------------------------------------------------------

## Phase 2 --- Create Orders

Goal:

Construct an Order object.

Think about:

-   Constructor
-   Validation
-   Default values
-   Invalid input

Examples:

BUY 100 AAPL @150

SELL 25 TSLA @300

------------------------------------------------------------------------

## Phase 3 --- Store Orders

Now ask:

Where should buy orders live?

Possible choices:

-   vector
-   deque
-   map
-   priority_queue
-   unordered_map

Don't Google immediately.

Think about:

-   Fast insertion
-   Fast lookup
-   Sorted prices

Write down why you picked a structure.

------------------------------------------------------------------------

## Phase 4 --- Build the Order Book

Learn why:

Buy side:

Highest price first.

Sell side:

Lowest price first.

Questions:

Why?

What happens when two orders have the same price?

------------------------------------------------------------------------

## Phase 5 --- Matching Engine

Suppose:

BUY 100 @150

SELL 100 @150

What should happen?

Think through:

-   Is a trade created?
-   Should both orders disappear?
-   What if quantities differ?

New concept:

Partial fills.

------------------------------------------------------------------------

## Phase 6 --- Trade History

Design a Trade class.

Possible fields:

-   Trade ID
-   Buy Order ID
-   Sell Order ID
-   Price
-   Quantity
-   Timestamp

Question:

Should trades ever change after execution?

------------------------------------------------------------------------

## Phase 7 --- Analytics

Display:

-   Best Bid
-   Best Ask
-   Spread
-   Total Volume
-   Number of Trades
-   Average Trade Size

Learn how exchanges summarize market activity.

------------------------------------------------------------------------

## Phase 8 --- Market Replay

Save every event.

Examples:

-   BUY
-   SELL
-   CANCEL
-   MODIFY
-   MATCH

Replay them later.

This introduces event sourcing.

------------------------------------------------------------------------

## Phase 9 --- Performance

Measure:

-   Orders per second
-   Average latency
-   Worst latency
-   Memory usage

Compare different STL containers.

------------------------------------------------------------------------

## Suggested Folder Structure

``` text
MercuryX/

├── main.cpp

├── include/
│   ├── Order.h
│   ├── Trade.h
│   ├── OrderBook.h
│   ├── MatchingEngine.h
│   └── Exchange.h

├── src/
│   ├── Order.cpp
│   ├── Trade.cpp
│   ├── OrderBook.cpp
│   ├── MatchingEngine.cpp
│   └── Exchange.cpp

├── tests/
├── sample_orders/
└── README.md
```

------------------------------------------------------------------------

# How We'll Work Together

For every phase:

1.  You explain your design.
2.  You write the code.
3.  I review it.
4.  I point out design issues.
5.  You improve it.

I won't give complete solutions unless you explicitly ask.

------------------------------------------------------------------------

# First Assignment (No Coding Yet)

Answer these questions:

## Question 1

For the order:

BUY 100 AAPL @150

What information should the exchange store?

------------------------------------------------------------------------

## Question 2

If two users submit:

BUY 100 AAPL @150

BUY 50 AAPL @150

How should the exchange decide which executes first?

------------------------------------------------------------------------

## Question 3

Once an order is created, should it be editable?

If yes:

-   Which fields?

If no:

-   Why not?

Write down your reasoning before implementing anything.

------------------------------------------------------------------------

## Success Criteria

By the end of this project, you should be comfortable with:

-   Classes and OOP
-   STL containers
-   Algorithms
-   Software design
-   Event-driven systems
-   Performance measurement
-   Writing clean, modular C++ code

The objective is not just to build an exchange simulator---it is to
become the kind of engineer who can design one.
