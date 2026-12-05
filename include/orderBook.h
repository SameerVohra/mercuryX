#include <string>
#include <unordered_map>
#include <map>
#include <deque>
#pragma once
#include "order.h"

class SymbolOrderBook
{
private:
    // buy order book
    std::map<int, std::deque<Order *>, std::greater<int>> buyBook;

    // sell order book
    std::map<int, std::deque<Order *>> sellBook;
};

class OrderBook
{
public:
    class addOrder(Order::Order);
private:
    // ticker based order book
    std::unordered_map<std::string, SymbolOrderBook> tickerBook;

    // based on id
    std::unordered_map<int, Order *> orderIdx;
};  
