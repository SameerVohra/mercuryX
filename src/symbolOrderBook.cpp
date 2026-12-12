#include <bits/stdc++.h>
#include "symbolOrderBook.h"
#include "order.h"
#include "enums.h"
using namespace std;

SymbolOrderBook::SymbolOrderBook(const std::string& ticker): ticker(ticker) {}

bool SymbolOrderBook::addOrder(Order* order){
    if(order){
        if(order->getRemainingQty()<=0) return false;
        if(order->getTicker()!=this->ticker) return false;
        if(order->getStatus()!=OrderStatus::Open && order->getStatus()!=OrderStatus::PartiallyFilled) return false;

        int orderPrice = order->getPrice();

        if(order->getType()==OrderType::Buy){
            SymbolOrderBook::buyBook[orderPrice].push_back(order);
        }
        else{
            SymbolOrderBook::sellBook[orderPrice].push_back(order);
        }
    }
    else{
        return false;
    }
    return true;
}

Order* SymbolOrderBook::getBestBuy() const{
    if(SymbolOrderBook::buyBook.empty()) return nullptr;
    auto it = SymbolOrderBook::buyBook.begin();
    return it->second.front();
}

Order* SymbolOrderBook::getBestSell() const{
    if(SymbolOrderBook::sellBook.empty()) return nullptr;
    auto it = SymbolOrderBook::sellBook.begin();
    return it->second.front();
}

bool SymbolOrderBook::isBuyEmpty() const{
    if(SymbolOrderBook::buyBook.empty()) return true;
    return false;
}

bool SymbolOrderBook::isSellEmpty() const{
    if(SymbolOrderBook::sellBook.empty()) return true;
    return false;
}

bool SymbolOrderBook::removeOrder(Order* order){
    if(order){
        if(order-> getTicker() != this->ticker) return false;
        if(order->getType() == OrderType::Buy){
            auto it = SymbolOrderBook::buyBook.find(order->getPrice());
            if(it!=SymbolOrderBook::buyBook.end()){
                auto bIt = std::find(it->second.begin(), it->second.end(), order);
                if(bIt == it->second.end()) return false;
                it->second.erase(bIt);
                if(it->second.empty()){
                    buyBook.erase(it);
                }
                return true;
            }
            return false;
        }
        if(order->getType() == OrderType::Sell){
            auto it = SymbolOrderBook::sellBook.find(order->getPrice());
            if(it!=SymbolOrderBook::sellBook.end()){
                auto sIt = std::find(it->second.begin(), it->second.end(), order);
                if(sIt == it->second.end()) return false;
                it->second.erase(sIt);
                if(it->second.empty()){
                    sellBook.erase(it);
                }
                return true;
            }
            return false;
        }
    }
    return false;
}
