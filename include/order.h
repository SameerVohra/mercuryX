#include <string>
#include <chrono>

#include "enums.h"
#pragma once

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
    void update(int qty, int price);
    void markFilled(int filledQty);
    void print();

    Order(int id, int price, int qty, const std::string &ticker, OrderType type)
    {
        auto now = std::chrono::system_clock::now();
        this->id = id;
        this->ticker = ticker;
        this->type = type;
        this->timestamp = now;
        this->orgPrice = price;
        this->price = price;
        this->orgQty = qty;
        this->remQty = qty;
        this->status = OrderStatus::Open;
    }
};