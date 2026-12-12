

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <memory>
#include <chrono>
#include <limits>
#include <algorithm>

#include "orderBook.h"
#include "order.h"
#include "enums.h"

class OrderBookTester {
private:
    OrderBook book;

    std::vector<int> activeOrderIds;

    double totalTimeMs = 0.0;
    double addTimeMs = 0.0;
    double lookupTimeMs = 0.0;
    double removeTimeMs = 0.0;

    int totalOperations = 0;
    int successfulAdds = 0;
    int successfulLookups = 0;
    int successfulRemovals = 0;

    using Clock = std::chrono::steady_clock;

    double elapsedMs(
        Clock::time_point start,
        Clock::time_point end
    ) {
        return std::chrono::duration<double, std::milli>(
            end - start
        ).count();
    }

    void recordTime(double time, double& categoryTime) {
        totalTimeMs += time;
        categoryTime += time;
        totalOperations++;
    }

    void clearInput() {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(),
            '\n'
        );
    }

    std::string sideName(OrderType type) {
        return type == OrderType::Buy ? "BUY" : "SELL";
    }

    std::string statusName(OrderStatus status) {
        switch (status) {
            case OrderStatus::Open:
                return "OPEN";
            case OrderStatus::PartiallyFilled:
                return "PARTIALLY_FILLED";
            case OrderStatus::Filled:
                return "FILLED";
            case OrderStatus::Cancelled:
                return "CANCELLED";
        }

        return "UNKNOWN";
    }

    void printOrder(const Order* order) {
        if (!order) return;

        std::cout << std::left
                  << std::setw(10) << order->getId()
                  << std::setw(12) << order->getTicker()
                  << std::setw(10) << sideName(order->getType())
                  << std::setw(12) << order->getPrice()
                  << std::setw(12) << order->getRemainingQty()
                  << std::setw(20) << statusName(order->getStatus())
                  << '\n';
    }

    void printTableHeader() {
        std::cout << std::left
                  << std::setw(10) << "ID"
                  << std::setw(12) << "TICKER"
                  << std::setw(10) << "SIDE"
                  << std::setw(12) << "PRICE"
                  << std::setw(12) << "REMAINING"
                  << std::setw(20) << "STATUS"
                  << '\n';

        std::cout << std::string(76, '-') << '\n';
    }

public:
    void run() {
        int choice;

        while (true) {
            std::cout << "\n";
            std::cout << "============================================\n";
            std::cout << "               MERCURYX TESTER              \n";
            std::cout << "============================================\n";
            std::cout << "1. Add Order\n";
            std::cout << "2. Get Order By ID\n";
            std::cout << "3. Remove Order\n";
            std::cout << "4. Display All Orders\n";
            std::cout << "5. Display Best Bid / Ask\n";
            std::cout << "6. Performance Report\n";
            std::cout << "7. Exit\n";
            std::cout << "============================================\n";

            std::cout << "Choice: ";

            if (!(std::cin >> choice)) {
                clearInput();
                std::cout << "Invalid input.\n";
                continue;
            }

            switch (choice) {
                case 1:
                    addOrder();
                    break;

                case 2:
                    getOrder();
                    break;

                case 3:
                    removeOrder();
                    break;

                case 4:
                    displayAllOrders();
                    break;

                case 5:
                    displayBestBidAsk();
                    break;

                case 6:
                    performanceReport();
                    break;

                case 7:
                    performanceReport();
                    std::cout << "\nExiting MercuryX.\n";
                    return;

                default:
                    std::cout << "Invalid choice.\n";
            }
        }
    }

    void addOrder() {
        int id, price, quantity;
        std::string ticker, side;

        std::cout << "\n========== ADD ORDER ==========\n";

        std::cout << "Order ID: ";
        if (!(std::cin >> id)) {
            clearInput();
            std::cout << "Invalid ID.\n";
            return;
        }

        std::cout << "Ticker: ";
        std::cin >> ticker;

        std::cout << "Side (BUY/SELL): ";
        std::cin >> side;

        if (side != "BUY" && side != "buy" &&
            side != "SELL" && side != "sell") {
            std::cout << "Invalid side.\n";
            return;
        }

        std::cout << "Price: ";
        if (!(std::cin >> price)) {
            clearInput();
            std::cout << "Invalid price.\n";
            return;
        }

        std::cout << "Quantity: ";
        if (!(std::cin >> quantity)) {
            clearInput();
            std::cout << "Invalid quantity.\n";
            return;
        }

        OrderType type =
            (side == "BUY" || side == "buy")
                ? OrderType::Buy
                : OrderType::Sell;

        // Construct the order outside the timer.
        auto order = std::make_unique<Order>(
            id, price, quantity, ticker, type
        );

        // Measure only OrderBook::addOrder().
        auto start = Clock::now();

        bool added = book.addOrder(std::move(order));

        auto end = Clock::now();

        double time = elapsedMs(start, end);
        recordTime(time, addTimeMs);

        std::cout << "\n========== RESULT ==========\n";

        if (added) {
            activeOrderIds.push_back(id);
            successfulAdds++;
            std::cout << "Order added successfully.\n";
        } else {
            std::cout << "Order rejected.\n";
        }

        std::cout << std::fixed << std::setprecision(6);
        std::cout << "Processing time: " << time << " ms\n";
    }

    void getOrder() {
        int id;

        std::cout << "\nOrder ID: ";

        if (!(std::cin >> id)) {
            clearInput();
            std::cout << "Invalid ID.\n";
            return;
        }

        // Input time is excluded.
        auto start = Clock::now();

        Order* order = book.getOrder(id);

        auto end = Clock::now();

        double time = elapsedMs(start, end);
        recordTime(time, lookupTimeMs);

        std::cout << "\n========== LOOKUP RESULT ==========\n";

        if (order) {
            successfulLookups++;

            printTableHeader();
            printOrder(order);
        } else {
            std::cout << "Order not found.\n";
        }

        std::cout << std::fixed << std::setprecision(6);
        std::cout << "Processing time: " << time << " ms\n";
    }

    void removeOrder() {
        int id;

        std::cout << "\nOrder ID to remove: ";

        if (!(std::cin >> id)) {
            clearInput();
            std::cout << "Invalid ID.\n";
            return;
        }

        // Measure only OrderBook::removeOrder().
        auto start = Clock::now();

        bool removed = book.removeOrder(id);

        auto end = Clock::now();

        double time = elapsedMs(start, end);
        recordTime(time, removeTimeMs);

        std::cout << "\n========== REMOVE RESULT ==========\n";

        if (removed) {
            successfulRemovals++;

            activeOrderIds.erase(
                std::remove(
                    activeOrderIds.begin(),
                    activeOrderIds.end(),
                    id
                ),
                activeOrderIds.end()
            );

            std::cout << "Order removed successfully.\n";
        } else {
            std::cout << "Order could not be removed.\n";
        }

        std::cout << std::fixed << std::setprecision(6);
        std::cout << "Processing time: " << time << " ms\n";
    }

    void displayAllOrders() {
        std::cout << "\n================ ORDER BOOK LEDGER ================\n";

        printTableHeader();

        int count = 0;

        for (int id : activeOrderIds) {
            Order* order = book.getOrder(id);

            if (!order) continue;

            printOrder(order);
            count++;
        }

        std::cout << "\nActive orders: " << count << '\n';
        std::cout << "===================================================\n";
    }

    void displayBestBidAsk() {
        std::string ticker;

        std::cout << "\nTicker: ";
        std::cin >> ticker;

        if (!book.hasSymbol(ticker)) {
            std::cout << "Ticker not found in OrderBook.\n";
            return;
        }

        Order* bestBuy = book.getBestBuy(ticker);
        Order* bestSell = book.getBestSell(ticker);

        std::cout << "\n========== MARKET SNAPSHOT: "
                  << ticker << " ==========\n";

        std::cout << "\nBEST BID\n";

        if (bestBuy) {
            std::cout << "Price: " << bestBuy->getPrice()
                      << " | Quantity: " << bestBuy->getRemainingQty()
                      << " | Order ID: " << bestBuy->getId() << '\n';
        } else {
            std::cout << "No buy orders.\n";
        }

        std::cout << "\nBEST ASK\n";

        if (bestSell) {
            std::cout << "Price: " << bestSell->getPrice()
                      << " | Quantity: " << bestSell->getRemainingQty()
                      << " | Order ID: " << bestSell->getId() << '\n';
        } else {
            std::cout << "No sell orders.\n";
        }

        if (bestBuy && bestSell) {
            std::cout << "\nSpread: "
                      << bestSell->getPrice() - bestBuy->getPrice()
                      << '\n';

            std::cout << "Mid Price: "
                      << (bestSell->getPrice() + bestBuy->getPrice()) / 2.0
                      << '\n';
        }

        std::cout << "===============================================\n";
    }

    void performanceReport() {
        std::cout << "\n";
        std::cout << "============================================\n";
        std::cout << "             PERFORMANCE REPORT             \n";
        std::cout << "============================================\n";

        std::cout << std::fixed << std::setprecision(6);

        std::cout << "Successful additions: "
                  << successfulAdds << '\n';

        std::cout << "Successful lookups: "
                  << successfulLookups << '\n';

        std::cout << "Successful removals: "
                  << successfulRemovals << '\n';

        std::cout << "\nOperation timings:\n";

        std::cout << "Add time: "
                  << addTimeMs << " ms\n";

        std::cout << "Lookup time: "
                  << lookupTimeMs << " ms\n";

        std::cout << "Remove time: "
                  << removeTimeMs << " ms\n";

        std::cout << "\nTotal measured operations: "
                  << totalOperations << '\n';

        std::cout << "Total processing time: "
                  << totalTimeMs << " ms\n";

        if (totalOperations > 0) {
            std::cout << "Average operation latency: "
                      << totalTimeMs / totalOperations
                      << " ms\n";
        }

        std::cout << "============================================\n";
    }
};

int main() {
    OrderBookTester tester;
    tester.run();

    return 0;
}

