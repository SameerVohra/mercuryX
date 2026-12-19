#pragma once
#include <string>
#include <chrono>

class Trade{
    private:
        int tradeId;
        int buyOrderId;
        int sellOrderId;
        std::string ticker;
        float price;
        int qty;
        std::chrono::system_clock::time_point timestamp;
    public:
        Trade(
                int tradeId,
                int buyOrderId,
                int sellOrderId,
                const std::string& ticker,
                float price,
                int qty
                );

        int getTradeId() const;
        int getBuyOrderId() const;
        int getSellOrderId() const;
        const std::string& getTicker() const;
        float getPrice() const;
        int getQty() const;
        std::chrono::system_clock::time_point getTimestamp() const;
};
