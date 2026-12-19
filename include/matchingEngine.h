#pragma once
#include <vector>

#include "trade.h"
#include "order.h"
#include "orderBook.h"

class MatchingEngine{
    private:
        OrderBook& orderBook;
        std::vector<Trade> trades;
        int nextTradeId;

        void matchBuy(Order* incomingOrder);
        void matchSell(Order* incomingOrder);

    public:

        explicit MatchingEngine(OrderBook& orderBook);
        void processOrder(Order* order);
        const std::vector<Trade>& getTrades() const;
        void printTrades() const;

};
