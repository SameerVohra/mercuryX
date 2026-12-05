#pragma once

#include <string>
#include <chrono>

#include "enums.h"

class Order
{
private:
    int id;
    int price;
    int orgQty;
    int orgPrice;
    int remQty;

    std::string ticker;

    std::chrono::system_clock::time_point timestamp;

    OrderType type;
    OrderStatus status;

public:
    Order(int id, int price, int qty,
          const std::string& ticker, OrderType type);

    void update(int qty, int price);
    bool applyFill(int filledQty);
    bool cancel();

    void print() const;

    int getId() const;
    int getPrice() const;
    int getRemainingQty() const;
    const std::string& getTicker() const;
    OrderType getType() const;
    OrderStatus getStatus() const;
    std::chrono::system_clock::time_point getTimestamp() const;
};
