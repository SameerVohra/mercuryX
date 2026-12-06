#pragma once

#include <string>
#include <map>
#include <deque>
#include <functional>
#include "enums.h"
#include "order.h"

class SymbolOrderBook{
    private:
        std::map<int, std::deque<Order*>, std::greater<int>> buyBook;
        std::map<int, std::deque<Order*>> sellBook;
        std::string ticker;
    public:
        explicit SymbolOrderBook(const std::string& ticker);

        bool addOrder(Order* order);
        Order* getBestBuy() const;
        Order* getBestSell() const;
        bool removeOrder(Order* order);
        bool isBuyEmpty() const;
        bool isSellEmpty() const;
 
};
