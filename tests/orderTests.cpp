#include <cassert>
#include <iostream>
#include "order.h"

void testConstructor() {
    Order order(101, 150, 100, "AAPL", OrderType::Buy);

    assert(order.getId() == 101);
    assert(order.getPrice() == 150);
    assert(order.getRemainingQty() == 100);
    assert(order.getTicker() == "AAPL");
    assert(order.getType() == OrderType::Buy);
    assert(order.getStatus() == OrderStatus::Open);

    std::cout << "Constructor test passed\n";
}

void testPartialFill() {
    Order order(102, 150, 100, "AAPL", OrderType::Buy);

    assert(order.applyFill(30) == true);
    assert(order.getRemainingQty() == 70);
    assert(order.getStatus() == OrderStatus::PartiallyFilled);

    std::cout << "Partial fill test passed\n";
}

void testFullFill() {
    Order order(103, 150, 100, "AAPL", OrderType::Buy);

    assert(order.applyFill(100) == true);
    assert(order.getRemainingQty() == 0);
    assert(order.getStatus() == OrderStatus::Filled);

    // Cannot fill an already filled order
    assert(order.applyFill(10) == false);

    std::cout << "Full fill test passed\n";
}

void testInvalidFill() {
    Order order(104, 150, 100, "AAPL", OrderType::Buy);

    assert(order.applyFill(0) == false);
    assert(order.applyFill(-10) == false);
    assert(order.applyFill(150) == false);

    // Invalid fills must not modify the order
    assert(order.getRemainingQty() == 100);
    assert(order.getStatus() == OrderStatus::Open);

    std::cout << "Invalid fill test passed\n";
}

void testMultipleFills() {
    Order order(105, 150, 100, "AAPL", OrderType::Buy);

    assert(order.applyFill(30));
    assert(order.applyFill(20));
    assert(order.applyFill(50));

    assert(order.getRemainingQty() == 0);
    assert(order.getStatus() == OrderStatus::Filled);

    std::cout << "Multiple fills test passed\n";
}

void testCancellation() {
    Order order(106, 150, 100, "AAPL", OrderType::Buy);

    assert(order.applyFill(30));
    assert(order.cancel());

    assert(order.getStatus() == OrderStatus::Cancelled);
    assert(order.getRemainingQty() == 70);

    // Cannot cancel twice or fill after cancellation
    assert(!order.cancel());
    assert(!order.applyFill(10));

    std::cout << "Cancellation test passed\n";
}

int main() {
    testConstructor();
    testPartialFill();
    testFullFill();
    testInvalidFill();
    testMultipleFills();
    testCancellation();

    std::cout << "\nAll Order tests passed!\n";

    return 0;
}
