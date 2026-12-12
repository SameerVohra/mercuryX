

#include <cassert>
#include <iostream>
#include <chrono>
#include <iomanip>
#include <memory>
#include <string>

#include "orderBook.h"
#include "order.h"
#include "enums.h"

// Test 1: Add a valid Buy order
void testAddBuyOrder() {
    OrderBook book;

    auto order = std::make_unique<Order>(
        101, 150, 100, "AAPL", OrderType::Buy
    );

    Order* rawOrder = order.get();

    assert(book.addOrder(std::move(order)));

    assert(book.getOrder(101) == rawOrder);
}

// Test 2: Add a valid Sell order
void testAddSellOrder() {
    OrderBook book;

    auto order = std::make_unique<Order>(
        102, 155, 100, "AAPL", OrderType::Sell
    );

    Order* rawOrder = order.get();

    assert(book.addOrder(std::move(order)));

    assert(book.getOrder(102) == rawOrder);
}

// Test 3: Reject nullptr
void testNullOrder() {
    OrderBook book;

    std::unique_ptr<Order> order = nullptr;

    assert(!book.addOrder(std::move(order)));
    assert(book.getOrder(101) == nullptr);
}

// Test 4: Reject duplicate order IDs
void testDuplicateOrderId() {
    OrderBook book;

    auto order1 = std::make_unique<Order>(
        101, 150, 100, "AAPL", OrderType::Buy
    );

    Order* originalOrder = order1.get();

    assert(book.addOrder(std::move(order1)));

    auto order2 = std::make_unique<Order>(
        101, 160, 200, "GOOGL", OrderType::Sell
    );

    assert(!book.addOrder(std::move(order2)));

    // Original order should remain unchanged
    assert(book.getOrder(101) == originalOrder);
    assert(book.getOrder(101)->getTicker() == "AAPL");
}

// Test 5: Add orders for different tickers
void testMultipleTickers() {
    OrderBook book;

    auto appleOrder = std::make_unique<Order>(
        101, 150, 100, "AAPL", OrderType::Buy
    );

    auto googleOrder = std::make_unique<Order>(
        102, 200, 50, "GOOGL", OrderType::Sell
    );

    Order* applePtr = appleOrder.get();
    Order* googlePtr = googleOrder.get();

    assert(book.addOrder(std::move(appleOrder)));
    assert(book.addOrder(std::move(googleOrder)));

    assert(book.getOrder(101) == applePtr);
    assert(book.getOrder(102) == googlePtr);

    assert(book.getOrder(101)->getTicker() == "AAPL");
    assert(book.getOrder(102)->getTicker() == "GOOGL");
}

// Test 6: Multiple orders for the same ticker
void testMultipleOrdersSameTicker() {
    OrderBook book;

    auto order1 = std::make_unique<Order>(
        101, 150, 100, "AAPL", OrderType::Buy
    );

    auto order2 = std::make_unique<Order>(
        102, 155, 200, "AAPL", OrderType::Sell
    );

    Order* ptr1 = order1.get();
    Order* ptr2 = order2.get();

    assert(book.addOrder(std::move(order1)));
    assert(book.addOrder(std::move(order2)));

    assert(book.getOrder(101) == ptr1);
    assert(book.getOrder(102) == ptr2);
}

// Test 7: Reject order with zero quantity
void testInvalidQuantity() {
    OrderBook book;

    auto order = std::make_unique<Order>(
        101, 150, 0, "AAPL", OrderType::Buy
    );

    assert(!book.addOrder(std::move(order)));

    assert(book.getOrder(101) == nullptr);
}

// Test 8: Reject cancelled order
void testCancelledOrder() {
    OrderBook book;

    auto order = std::make_unique<Order>(
        101, 150, 100, "AAPL", OrderType::Buy
    );

    order->cancel();

    assert(!book.addOrder(std::move(order)));

    assert(book.getOrder(101) == nullptr);
}

// Test 9: Retrieve non-existing order
void testGetNonExistingOrder() {
    OrderBook book;

    assert(book.getOrder(999) == nullptr);
}

// Test 10: Verify ownership survives unique_ptr transfer
void testOwnershipTransfer() {
    OrderBook book;

    auto order = std::make_unique<Order>(
        101, 150, 100, "AAPL", OrderType::Buy
    );

    Order* rawOrder = order.get();

    assert(book.addOrder(std::move(order)));

    // The original unique_ptr should now be empty
    assert(order == nullptr);

    // OrderBook should still own and provide access to the order
    assert(book.getOrder(101) == rawOrder);
    assert(book.getOrder(101)->getId() == 101);
}

// Generic test runner with execution time
template <typename Func>
void runTest(const std::string& testName, Func test) {
    auto start = std::chrono::steady_clock::now();

    test();

    auto end = std::chrono::steady_clock::now();

    double duration =
        std::chrono::duration<double, std::milli>(
            end - start
        ).count();

    std::cout << "[PASS] "
              << std::left << std::setw(38) << testName
              << std::right << std::fixed
              << std::setprecision(4)
              << duration << " ms\n";
}

int main() {
    auto totalStart = std::chrono::steady_clock::now();

    runTest("Add Buy Order", testAddBuyOrder);
    runTest("Add Sell Order", testAddSellOrder);
    runTest("Null Order", testNullOrder);
    runTest("Duplicate Order ID", testDuplicateOrderId);
    runTest("Multiple Tickers", testMultipleTickers);
    runTest("Multiple Orders Same Ticker", testMultipleOrdersSameTicker);
    runTest("Invalid Quantity", testInvalidQuantity);
    runTest("Cancelled Order", testCancelledOrder);
    runTest("Get Non-existing Order", testGetNonExistingOrder);
    runTest("Ownership Transfer", testOwnershipTransfer);

    auto totalEnd = std::chrono::steady_clock::now();

    double totalDuration =
        std::chrono::duration<double, std::milli>(
            totalEnd - totalStart
        ).count();

    std::cout << "\n==============================================\n";
    std::cout << "All OrderBook tests passed!\n";
    std::cout << "Total execution time: "
              << std::fixed << std::setprecision(4)
              << totalDuration << " ms\n";
    std::cout << "==============================================\n";

    return 0;
}
