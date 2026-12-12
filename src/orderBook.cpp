#include <bits/stdc++.h>
#include "orderBook.h"
#include "order.h"
#include "enums.h"
#include <memory>
using namespace std;


bool OrderBook::addOrder(std::unique_ptr<Order> order){
    if(!order) return false;
    int orderId = order->getId();
    std::string ticker = order->getTicker();


    auto it = orderIdx.find(orderId);

    if(it!=orderIdx.end()) return false;

    auto [symbolIt, inserted] = symbolBooks.try_emplace(ticker, ticker);
    Order* rawOrder = order.get();

    bool added = symbolIt->second.addOrder(rawOrder);

    if(!added) return false;

    ownedOrders[orderId] = std::move(order);
    orderIdx[orderId] = rawOrder;

    return true;
}

Order* OrderBook::getOrder(int orderId) const{
    auto it = ownedOrders.find(orderId);

    if(it==ownedOrders.end()) return nullptr;
    return it->second.get();
}

bool OrderBook::hasSymbol(const std::string& ticker) const{
    auto it = symbolBooks.find(ticker);
    if(it==symbolBooks.end()) return false;

    return true;
}

Order* OrderBook::getBestBuy(const std::string& ticker) const{
    auto it = symbolBooks.find(ticker);
    if(it==symbolBooks.end()) return nullptr;
    return it->second.getBestBuy();
}

Order* OrderBook::getBestSell(const std::string& ticker) const{
    auto it = symbolBooks.find(ticker);

    if(it==symbolBooks.end()) return nullptr;

    return it->second.getBestSell();
}

bool OrderBook::removeOrder(int orderId){
    auto it = ownedOrders.find(orderId);
    if(it==ownedOrders.end()) return false;

    auto order = orderIdx.find(it->first);
    if(order==orderIdx.end()) return false;

    string ticker = order->second->getTicker();
    auto symbol = symbolBooks.find(ticker);
    if(symbol == symbolBooks.end()) return false;

    bool removed = symbol->second.removeOrder(order->second);

    if(!removed) return false;

    orderIdx.erase(orderId);
    ownedOrders.erase(orderId);

    return true;
}
