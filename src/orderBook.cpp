#include <bits/stdc++.h>
#include "orderBook.h"
#include "order.h"
#include "enums.h"
#include <memory>
using namespace std;

bool OrderBook::addToBook(int orderId){
    auto it = orderIdx.find(orderId);
    if(it == orderIdx.end()) return false;

    std::string ticker = it->second->getTicker();

    if(activeOrder.find(orderId)!=activeOrder.end()) return false;

    Order* rawOrder = it->second;
    auto [symbolIt, inserted] = symbolBooks.try_emplace(ticker, ticker);

    if(symbolIt->second.addOrder(rawOrder)){
        activeOrder.insert(orderId);
        return true;
    }

    return false;
}

bool OrderBook::storeOrder(std::unique_ptr<Order> order){
    if(!order) return false;
    int orderId = order->getId();
    auto it = orderIdx.find(orderId);

    if(it!=orderIdx.end()) return false;

    Order* rawOrder = order.get();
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

bool OrderBook::removeFromBook(int orderId){
    auto it = orderIdx.find(orderId);
    if(it==orderIdx.end()) return false;

    if(activeOrder.find(it->second->getId())==activeOrder.end()) return false;
    std::string ticker = it->second->getTicker();
    auto symbolIt = OrderBook::symbolBooks.find(ticker);
    if(symbolIt==symbolBooks.end()) return false;
    symbolIt->second.removeOrder(it->second);
    activeOrder.erase(orderId);

    return true;
}

bool OrderBook::removeOrder(int orderId){
    auto it = ownedOrders.find(orderId);
    if(it==ownedOrders.end()) return false;

    if(activeOrder.find(orderId)!=activeOrder.end()){
        if(!removeFromBook(orderId)) return false;
    }
    orderIdx.erase(orderId);
    ownedOrders.erase(orderId);

    return true;
}
