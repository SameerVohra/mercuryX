#include <bits/stdc++.h>
#include "matchingEngine.h"
#include "enums.h"
#include "trade.h"
#include <vector>
#include <iostream>
#include <iomanip>
using namespace std;

MatchingEngine::MatchingEngine(OrderBook& book): orderBook(book), nextTradeId(1) {}

void MatchingEngine::processOrder(Order* order){
    if(order==nullptr) return ;

    if(order->getType()==OrderType::Buy){
        matchBuy(order);
    }
    else if(order->getType()==OrderType::Sell){
        matchSell(order);
    }
}
const std::vector<Trade>& MatchingEngine::getTrades() const{
    return trades;
}

void MatchingEngine::printTrades() const {
    if (trades.empty()) {
        std::cout << "\nNo trades executed yet.\n";
        return;
    }

    std::cout << "\n";
    std::cout << "==========================================================================\n";
    std::cout << "                         MERCURYX TRADE HISTORY                          \n";
    std::cout << "==========================================================================\n";

    std::cout << std::left
              << std::setw(10) << "TRADE ID"
              << std::setw(12) << "TICKER"
              << std::setw(14) << "BUY ORDER"
              << std::setw(14) << "SELL ORDER"
              << std::setw(12) << "PRICE"
              << std::setw(12) << "QUANTITY"
              << "\n";

    std::cout << "--------------------------------------------------------------------------\n";

    for (const auto& trade : trades) {
        std::cout << std::left
                  << std::setw(10) << trade.getTradeId()
                  << std::setw(12) << trade.getTicker()
                  << std::setw(14) << trade.getBuyOrderId()
                  << std::setw(14) << trade.getSellOrderId()
                  << std::setw(12) << trade.getPrice()
                  << std::setw(12) << trade.getQty()
                  << "\n";
    }

    std::cout << "==========================================================================\n";
    std::cout << "Total Trades: " << trades.size() << "\n";
    std::cout << "==========================================================================\n";
}

void MatchingEngine::matchBuy(Order* order){
    std::string ticker = order->getTicker();
    while(order->getRemainingQty()>0){      
        Order* bestSellOrder = orderBook.getBestSell(ticker);

        if(!bestSellOrder) break;

        int buyQty = order->getRemainingQty();
        int sellQty = bestSellOrder->getRemainingQty();

        int fillQty = std::min(buyQty, sellQty);
        if(bestSellOrder->getPrice()>order->getPrice()) break;

        bool fillBuy = order->applyFill(fillQty);
        bool fillSell = bestSellOrder->applyFill(fillQty);

        if(!fillBuy || !fillSell) break;

        if(bestSellOrder->getRemainingQty()==0){
            orderBook.removeFromBook(bestSellOrder->getId());
        }

        Trade trade(
            nextTradeId++,
            order->getId(), 
            bestSellOrder->getId(), 
            order->getTicker(), 
            bestSellOrder->getPrice(), 
            fillQty
        );

        trades.push_back(trade);
    }

    if(order->getRemainingQty()>0) orderBook.addToBook(order->getId());
}

void MatchingEngine::matchSell(Order* order){
    std::string ticker = order->getTicker();
    while(order->getRemainingQty()>0){
        Order* bestBuyOrder = orderBook.getBestBuy(ticker);

        if(!bestBuyOrder) break;

        int sellQty = order->getRemainingQty();
        int buyQty = bestBuyOrder->getRemainingQty();
        int fillQty = std::min(sellQty, buyQty);

        if(bestBuyOrder->getPrice()<order->getPrice()) break;

        bool fillSell = order->applyFill(fillQty);
        bool fillBuy = bestBuyOrder->applyFill(fillQty);

        if(!fillSell || !fillBuy) break;

        if(bestBuyOrder->getRemainingQty()==0){
            orderBook.removeFromBook(bestBuyOrder->getId());
        }

        Trade trade(
                nextTradeId++,
                bestBuyOrder->getId(),
                order->getId(),
                order->getTicker(),
                bestBuyOrder->getPrice(),
                fillQty
                );
        trades.push_back(trade);
    }
    
    if(order->getRemainingQty()>0) orderBook.addToBook(order->getId());
}
