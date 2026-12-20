#include <iostream>
#include <string>
#include <memory>
#include <limits>
#include <chrono>
#include <iomanip>

#include "enums.h"
#include "order.h"
#include "trade.h"
#include "orderBook.h"
#include "matchingEngine.h"

using namespace std;
using namespace std::chrono;

class MercuryX {
private:
    OrderBook orderBook;
    MatchingEngine matchingEngine;
    int nextOrderId = 1;

public:
    MercuryX() : matchingEngine(orderBook) {}

    void placeOrder() {
        string ticker;
        char side;
        int price, quantity;

        cout << "\nTicker: ";
        cin >> ticker;

        cout << "Side (B = Buy, S = Sell): ";
        cin >> side;

        cout << "Price: ";
        cin >> price;

        cout << "Quantity: ";
        cin >> quantity;

        if (price <= 0 || quantity <= 0 ||
            (side != 'B' && side != 'b' &&
             side != 'S' && side != 's')) {
            cout << "Invalid order parameters.\n";
            return;
        }

        OrderType type =
            (side == 'B' || side == 'b')
                ? OrderType::Buy
                : OrderType::Sell;

        int orderId = nextOrderId++;

        auto order = make_unique<Order>(
            orderId,
            price,
            quantity,
            ticker,
            type
        );

        Order* orderPtr = order.get();

        if (!orderBook.storeOrder(move(order))) {
            cout << "Failed to store order.\n";
            return;
        }

        auto start = steady_clock::now();

        matchingEngine.processOrder(orderPtr);

        auto end = steady_clock::now();

        auto latency =
            duration_cast<nanoseconds>(end - start).count();

        cout << "\nOrder submitted successfully.\n";
        cout << "Order ID: " << orderId << "\n";
        cout << "Ticker: " << ticker << "\n";
        cout << "Side: "
             << (type == OrderType::Buy ? "BUY" : "SELL")
             << "\n";

        cout << "Processing latency: "
             << latency << " ns\n";

        cout << "Remaining quantity: "
             << orderPtr->getRemainingQty() << "\n";

        cout << "Status: ";
        printStatus(orderPtr->getStatus());
    }

    void cancelOrder() {
        int orderId;

        cout << "\nOrder ID to cancel: ";
        cin >> orderId;

        Order* order = orderBook.getOrder(orderId);

        if (order == nullptr) {
            cout << "Order not found.\n";
            return;
        }

        if (order->getStatus() == OrderStatus::Filled ||
            order->getStatus() == OrderStatus::Cancelled) {
            cout << "Order is already inactive.\n";
            return;
        }

        if (orderBook.removeFromBook(orderId)) {
            order->cancel();
            cout << "Order " << orderId << " cancelled.\n";
        } else {
            cout << "Could not cancel order.\n";
        }
    }

    void showBestPrices() {
        string ticker;

        cout << "\nTicker: ";
        cin >> ticker;

        Order* bestBuy = orderBook.getBestBuy(ticker);
        Order* bestSell = orderBook.getBestSell(ticker);

        cout << "\n========== " << ticker << " ==========\n";

        cout << "Best Bid: ";

        if (bestBuy != nullptr) {
            cout << bestBuy->getPrice()
                 << " | Qty: " << bestBuy->getRemainingQty()
                 << " | Order ID: " << bestBuy->getId();
        } else {
            cout << "No buy orders";
        }

        cout << "\nBest Ask: ";

        if (bestSell != nullptr) {
            cout << bestSell->getPrice()
                 << " | Qty: " << bestSell->getRemainingQty()
                 << " | Order ID: " << bestSell->getId();
        } else {
            cout << "No sell orders";
        }

        cout << "\nSpread: ";

        if (bestBuy != nullptr && bestSell != nullptr) {
            cout << bestSell->getPrice() - bestBuy->getPrice();
        } else {
            cout << "N/A";
        }

        cout << "\n";
    }

    void showOrder() {
        int orderId;

        cout << "\nOrder ID: ";
        cin >> orderId;

        Order* order = orderBook.getOrder(orderId);

        if (order == nullptr) {
            cout << "Order not found.\n";
            return;
        }

        cout << "\n========== ORDER ==========\n";
        cout << "ID: " << order->getId() << "\n";
        cout << "Ticker: " << order->getTicker() << "\n";
        cout << "Side: "
             << (order->getType() == OrderType::Buy ? "BUY" : "SELL")
             << "\n";
        cout << "Price: " << order->getPrice() << "\n";
        cout << "Remaining Qty: " << order->getRemainingQty() << "\n";
        cout << "Status: ";
        printStatus(order->getStatus());
    }

    void showTrades() {
        const auto& trades = matchingEngine.getTrades();

        cout << "\n========== TRADE HISTORY ==========\n";

        if (trades.empty()) {
            cout << "No trades executed yet.\n";
            return;
        }

        cout << left
             << setw(10) << "Trade ID"
             << setw(12) << "Ticker"
             << setw(12) << "Buy Order"
             << setw(12) << "Sell Order"
             << setw(12) << "Price"
             << setw(12) << "Quantity"
             << "\n";

        cout << string(70, '-') << "\n";

        for (const Trade& trade : trades) {
            cout << left
                 << setw(10) << trade.getTradeId()
                 << setw(12) << trade.getTicker()
                 << setw(12) << trade.getBuyOrderId()
                 << setw(12) << trade.getSellOrderId()
                 << setw(12) << trade.getPrice()
                 << setw(12) << trade.getQty()
                 << "\n";
        }
    }

    static void printStatus(OrderStatus status) {
        switch (status) {
            case OrderStatus::Open:
                cout << "OPEN\n";
                break;

            case OrderStatus::PartiallyFilled:
                cout << "PARTIALLY FILLED\n";
                break;

            case OrderStatus::Filled:
                cout << "FILLED\n";
                break;

            case OrderStatus::Cancelled:
                cout << "CANCELLED\n";
                break;
        }
    }

    void run() {
        int choice;

        cout << R"(
 __  __ ERCURYX
 |  \/  | ___ _ __ ___ _   _ _ __ _   ___  __
 | |\/| |/ _ \ '__/ __| | | | '__| | | \ \/ /
 | |  | |  __/ | | (__| |_| | |  | |_| |>  <
 |_|  |_|\___|_|  \___|\__,_|_|   \__,_/_/\_\

       C++ Exchange Simulator
)";

        while (true) {
            cout << "\n============== MENU ==============\n";
            cout << "1. Place Order\n";
            cout << "2. Cancel Order\n";
            cout << "3. Best Bid / Ask\n";
            cout << "4. View Order\n";
            cout << "5. Trade History\n";
            cout << "0. Exit\n";
            cout << "==================================\n";
            cout << "Choice: ";

            cin >> choice;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid input.\n";
                continue;
            }

            switch (choice) {
                case 1:
                    placeOrder();
                    break;

                case 2:
                    cancelOrder();
                    break;

                case 3:
                    showBestPrices();
                    break;

                case 4:
                    showOrder();
                    break;

                case 5:
                    showTrades();
                    break;

                case 0:
                    cout << "Shutting down MercuryX...\n";
                    return;

                default:
                    cout << "Invalid choice.\n";
            }
        }
    }
};

int main() {
    MercuryX exchange;
    exchange.run();
    return 0;
}
