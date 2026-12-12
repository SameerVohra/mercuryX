

#include <cassert>
#include <iostream>
#include <chrono>
#include <iomanip>
#include <string>

#include "symbolOrderBook.h"
#include "order.h"
#include "enums.h"

// Test 1: Initial state
void testInitialState() {
    SymbolOrderBook book("AAPL");

    assert(book.isBuyEmpty());
    assert(book.isSellEmpty());
    assert(book.getBestBuy() == nullptr);
    assert(book.getBestSell() == nullptr);
}

// Test 2: Add Buy and Sell orders
void testAddOrder() {
    SymbolOrderBook book("AAPL");

    Order buy(1, 150, 100, "AAPL", OrderType::Buy);
    Order sell(2, 155, 100, "AAPL", OrderType::Sell);

    assert(book.addOrder(&buy));
    assert(book.addOrder(&sell));

    assert(!book.isBuyEmpty());
    assert(!book.isSellEmpty());

    assert(book.getBestBuy() == &buy);
    assert(book.getBestSell() == &sell);
}

// Test 3: Reject invalid orders
void testInvalidOrders() {
    SymbolOrderBook book("AAPL");

    Order wrongTicker(1, 150, 100, "GOOGL", OrderType::Buy);
    Order zeroQty(2, 150, 0, "AAPL", OrderType::Buy);
    Order cancelled(3, 150, 100, "AAPL", OrderType::Buy);

    cancelled.cancel();

    assert(!book.addOrder(nullptr));
    assert(!book.addOrder(&wrongTicker));
    assert(!book.addOrder(&zeroQty));
    assert(!book.addOrder(&cancelled));

    assert(book.isBuyEmpty());
}

// Test 4: Buy price priority (highest bid first)
void testBuyPricePriority() {
    SymbolOrderBook book("AAPL");

    Order buy1(1, 100, 100, "AAPL", OrderType::Buy);
    Order buy2(2, 110, 100, "AAPL", OrderType::Buy);
    Order buy3(3, 105, 100, "AAPL", OrderType::Buy);

    assert(book.addOrder(&buy1));
    assert(book.addOrder(&buy2));
    assert(book.addOrder(&buy3));

    assert(book.getBestBuy() == &buy2);
}

// Test 5: Sell price priority (lowest ask first)
void testSellPricePriority() {
    SymbolOrderBook book("AAPL");

    Order sell1(1, 160, 100, "AAPL", OrderType::Sell);
    Order sell2(2, 150, 100, "AAPL", OrderType::Sell);
    Order sell3(3, 155, 100, "AAPL", OrderType::Sell);

    assert(book.addOrder(&sell1));
    assert(book.addOrder(&sell2));
    assert(book.addOrder(&sell3));

    assert(book.getBestSell() == &sell2);
}

// Test 6: FIFO priority at the same price
void testFIFO() {
    SymbolOrderBook book("AAPL");

    Order first(1, 150, 100, "AAPL", OrderType::Buy);
    Order second(2, 150, 100, "AAPL", OrderType::Buy);

    assert(book.addOrder(&first));
    assert(book.addOrder(&second));

    assert(book.getBestBuy() == &first);

    assert(book.removeOrder(&first));
    assert(book.getBestBuy() == &second);
}

// Test 7: Remove Buy order
void testRemoveBuyOrder() {
    SymbolOrderBook book("AAPL");

    Order buy1(1, 150, 100, "AAPL", OrderType::Buy);
    Order buy2(2, 145, 100, "AAPL", OrderType::Buy);

    assert(book.addOrder(&buy1));
    assert(book.addOrder(&buy2));

    assert(book.removeOrder(&buy1));
    assert(book.getBestBuy() == &buy2);

    assert(!book.isBuyEmpty());
}

// Test 8: Remove Sell order
void testRemoveSellOrder() {
    SymbolOrderBook book("AAPL");

    Order sell1(1, 155, 100, "AAPL", OrderType::Sell);
    Order sell2(2, 160, 100, "AAPL", OrderType::Sell);

    assert(book.addOrder(&sell1));
    assert(book.addOrder(&sell2));

    assert(book.removeOrder(&sell1));
    assert(book.getBestSell() == &sell2);
}

// Test 9: Remove the only order at a price level
void testRemoveLastOrderAtPrice() {
    SymbolOrderBook book("AAPL");

    Order buy1(1, 150, 100, "AAPL", OrderType::Buy);

    assert(book.addOrder(&buy1));

    assert(book.removeOrder(&buy1));
    assert(book.isBuyEmpty());
    assert(book.getBestBuy() == nullptr);
}

// Test 10: Remove an order that doesn't exist
void testRemoveNonExistingOrder() {
    SymbolOrderBook book("AAPL");

    Order buy1(1, 150, 100, "AAPL", OrderType::Buy);
    Order buy2(2, 150, 100, "AAPL", OrderType::Buy);

    assert(book.addOrder(&buy1));

    assert(!book.removeOrder(&buy2));
    assert(book.getBestBuy() == &buy1);
}

// Test 11: Reject removal of an order from another ticker
void testRemoveWrongTicker() {
    SymbolOrderBook book("AAPL");

    Order order(1, 150, 100, "GOOGL", OrderType::Buy);

    assert(!book.removeOrder(&order));
}

// Test 12: Remove a fully filled order
void testRemoveFilledOrder() {
    SymbolOrderBook book("AAPL");

    Order order(1, 150, 100, "AAPL", OrderType::Buy);

    assert(book.addOrder(&order));

    assert(order.applyFill(100));
    assert(order.getRemainingQty() == 0);

    assert(book.removeOrder(&order));
    assert(book.isBuyEmpty());
}

// Generic test runner with execution time
template <typename Func>
void runTest(const std::string& testName, Func test) {
    auto start = std::chrono::steady_clock::now();

    test();

    auto end = std::chrono::steady_clock::now();

    double duration = std::chrono::duration<double, std::milli>(
        end - start
    ).count();

    std::cout << "[PASS] " << std::left << std::setw(35)
              << testName
              << std::right << std::fixed << std::setprecision(4)
              << duration << " ms\n";
}

int main() {
    auto totalStart = std::chrono::steady_clock::now();

    runTest("Initial State", testInitialState);
    runTest("Add Order", testAddOrder);
    runTest("Invalid Orders", testInvalidOrders);
    runTest("Buy Price Priority", testBuyPricePriority);
    runTest("Sell Price Priority", testSellPricePriority);
    runTest("FIFO", testFIFO);
    runTest("Remove Buy Order", testRemoveBuyOrder);
    runTest("Remove Sell Order", testRemoveSellOrder);
    runTest("Remove Last Order At Price", testRemoveLastOrderAtPrice);
    runTest("Remove Non-existing Order", testRemoveNonExistingOrder);
    runTest("Remove Wrong Ticker", testRemoveWrongTicker);
    runTest("Remove Filled Order", testRemoveFilledOrder);

    auto totalEnd = std::chrono::steady_clock::now();

    double totalDuration = std::chrono::duration<double, std::milli>(
        totalEnd - totalStart
    ).count();

    std::cout << "\n============================================\n";
    std::cout << "All SymbolOrderBook tests passed!\n";
    std::cout << "Total execution time: "
              << std::fixed << std::setprecision(4)
              << totalDuration << " ms\n";
    std::cout << "============================================\n";

    return 0;
}

