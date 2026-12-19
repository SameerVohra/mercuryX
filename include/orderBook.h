#pragma once
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <map>
#include <deque>
#include <memory>
#include "order.h"
#include "symbolOrderBook.h"

class OrderBook
{
public:
    bool storeOrder(std::unique_ptr<Order> order);
    bool addToBook(int orderId);
    bool removeFromBook(int orderId);
    bool removeOrder(int orderId);
    Order* getOrder(int orderId) const;
    Order* getBestBuy(const std::string& ticker) const;
    Order* getBestSell(const std::string& ticker) const;
    bool hasSymbol(const std::string& ticker) const;
private:
    // ticker based order book
    std::unordered_map<std::string, SymbolOrderBook> symbolBooks;
    std::unordered_map<int, std::unique_ptr<Order>> ownedOrders;
    std::unordered_set<int> activeOrder;
    // based on id
    std::unordered_map<int, Order *> orderIdx;
};
