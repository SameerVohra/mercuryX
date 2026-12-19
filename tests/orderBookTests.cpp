#include <iostream>
#include <cassert>
#include <memory>

#include "orderBook.h"
#include "order.h"
#include "enums.h"

using namespace std;

unique_ptr<Order> makeOrder(
    int id,
    int price,
    int qty,
    const string& ticker,
    OrderType type
) {
    return make_unique<Order>(id, price, qty, ticker, type);
}

void testStoreAndLookup() {
    OrderBook book;

    assert(book.storeOrder(makeOrder(1, 100, 10, "AAPL", OrderType::Buy)));

    Order* order = book.getOrder(1);
    assert(order != nullptr);
    assert(order->getId() == 1);
    assert(order->getPrice() == 100);
    assert(order->getRemainingQty() == 10);

    // Duplicate ID should be rejected.
    assert(!book.storeOrder(makeOrder(1, 105, 5, "AAPL", OrderType::Buy)));

    // Unknown ID should return nullptr.
    assert(book.getOrder(999) == nullptr);

    cout << "testStoreAndLookup passed\n";
}

void testAddToBookAndBestPrices() {
    OrderBook book;

    assert(book.storeOrder(makeOrder(1, 100, 10, "AAPL", OrderType::Buy)));
    assert(book.storeOrder(makeOrder(2, 105, 10, "AAPL", OrderType::Buy)));
    assert(book.storeOrder(makeOrder(3, 110, 10, "AAPL", OrderType::Sell)));
    assert(book.storeOrder(makeOrder(4, 108, 10, "AAPL", OrderType::Sell)));

    assert(book.addToBook(1));
    assert(book.addToBook(2));
    assert(book.addToBook(3));
    assert(book.addToBook(4));

    // Best bid should be highest buy price.
    assert(book.getBestBuy("AAPL")->getId() == 2);

    // Best ask should be lowest sell price.
    assert(book.getBestSell("AAPL")->getId() == 4);

    // Adding an already active order should fail.
    assert(!book.addToBook(1));

    // Unknown order should fail.
    assert(!book.addToBook(999));

    cout << "testAddToBookAndBestPrices passed\n";
}

void testRemoveFromBookKeepsOwnership() {
    OrderBook book;

    assert(book.storeOrder(makeOrder(10, 100, 20, "MSFT", OrderType::Buy)));
    assert(book.addToBook(10));

    assert(book.getBestBuy("MSFT")->getId() == 10);

    assert(book.removeFromBook(10));

    // Order is no longer active.
    assert(book.getBestBuy("MSFT") == nullptr);

    // But OrderBook still owns and can retrieve it.
    assert(book.getOrder(10) != nullptr);
    assert(book.getOrder(10)->getRemainingQty() == 20);

    // Removing again should fail.
    assert(!book.removeFromBook(10));

    cout << "testRemoveFromBookKeepsOwnership passed\n";
}

void testMultipleSymbols() {
    OrderBook book;

    assert(book.storeOrder(makeOrder(20, 100, 10, "AAPL", OrderType::Buy)));
    assert(book.storeOrder(makeOrder(21, 200, 10, "MSFT", OrderType::Buy)));

    assert(book.addToBook(20));
    assert(book.addToBook(21));

    assert(book.hasSymbol("AAPL"));
    assert(book.hasSymbol("MSFT"));
    assert(!book.hasSymbol("GOOG"));

    assert(book.getBestBuy("AAPL")->getId() == 20);
    assert(book.getBestBuy("MSFT")->getId() == 21);

    cout << "testMultipleSymbols passed\n";
}

void testRemoveOrder() {
    OrderBook book;

    assert(book.storeOrder(makeOrder(30, 150, 15, "NVDA", OrderType::Buy)));
    assert(book.addToBook(30));

    assert(book.removeOrder(30));

    // Completely removed.
    assert(book.getOrder(30) == nullptr);
    assert(book.getBestBuy("NVDA") == nullptr);

    // Removing again should fail.
    assert(!book.removeOrder(30));

    cout << "testRemoveOrder passed\n";
}

void testRemoveInactiveOrder() {
    OrderBook book;

    assert(book.storeOrder(makeOrder(40, 90, 5, "TSLA", OrderType::Sell)));

    // Stored but never added to active book.
    assert(book.getOrder(40) != nullptr);

    assert(book.removeOrder(40));

    assert(book.getOrder(40) == nullptr);
    assert(book.getBestSell("TSLA") == nullptr);

    cout << "testRemoveInactiveOrder passed\n";
}

int main() {
    testStoreAndLookup();
    testAddToBookAndBestPrices();
    testRemoveFromBookKeepsOwnership();
    testMultipleSymbols();
    testRemoveOrder();
    testRemoveInactiveOrder();

    cout << "\nAll OrderBook tests passed!\n";
    return 0;
}
