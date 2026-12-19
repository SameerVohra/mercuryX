#include <bits/stdc++.h>
#include "trade.h"
using namespace std;

Trade::Trade(int tradeId, int buyOrderId, int sellOrderId, const std::string& ticker, float price, int qty) 
    : tradeId(tradeId),
      buyOrderId(buyOrderId),
      sellOrderId(sellOrderId),
      ticker(ticker),
      price(price),
      qty(qty),
      timestamp(std::chrono::system_clock::now()) {}

int Trade::getTradeId() const{
     return tradeId;
}

int Trade::getBuyOrderId() const{
    return buyOrderId;
}

int Trade::getSellOrderId() const{
    return sellOrderId;
}

const std::string& Trade::getTicker() const{
    return ticker;
}

float Trade::getPrice() const{
    return price;
}

int Trade::getQty() const{
    return qty;
}

std::chrono::system_clock::time_point Trade::getTimestamp() const{
    return timestamp;
}
