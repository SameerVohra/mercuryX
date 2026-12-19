

#include <iostream>
#include <cassert>
#include <memory>

#include "order.h"
#include "orderBook.h"
#include "matchingEngine.h"
#include "enums.h"

using namespace std;

unique_ptr<Order> makeOrder(
    int id,
    int price,
    int qty,
    const string& ticker,
    OrderType type
) {
    return make_unique<Order>(id, price, qty, ticker, type);
}

// Store order, then process it while it's inactive in the book.
Order* storeAndGet(OrderBook& book, unique_ptr<Order> order) {
    int id = order->getId();
    assert(book.storeOrder(std::move(order)));
    return book.getOrder(id);
}

// 1. Single full match
void testSingleFullMatch() {
    OrderBook book;
    MatchingEngine engine(book);

    Order* sell = storeAndGet(
        book, makeOrder(1, 100, 50, "AAPL", OrderType::Sell)
    );
    assert(book.addToBook(sell->getId()));

    Order* buy = storeAndGet(
        book, makeOrder(2, 105, 50, "AAPL", OrderType::Buy)
    );

    engine.processOrder(buy);

    assert(engine.getTrades().size() == 1);

    const Trade& trade = engine.getTrades()[0];
    assert(trade.getBuyOrderId() == 2);
    assert(trade.getSellOrderId() == 1);
    assert(trade.getPrice() == 100);
    assert(trade.getQty() == 50);

    assert(buy->getRemainingQty() == 0);
    assert(sell->getRemainingQty() == 0);
    assert(book.getBestSell("AAPL") == nullptr);

    cout << "testSingleFullMatch passed\n";
}

// 2. Partial fill of resting sell
void testPartialFill() {
    OrderBook book;
    MatchingEngine engine(book);

    Order* sell = storeAndGet(
        book, makeOrder(10, 100, 100, "AAPL", OrderType::Sell)
    );
    assert(book.addToBook(sell->getId()));

    Order* buy = storeAndGet(
        book, makeOrder(11, 105, 40, "AAPL", OrderType::Buy)
    );

    engine.processOrder(buy);

    assert(engine.getTrades().size() == 1);
    assert(engine.getTrades()[0].getQty() == 40);

    assert(buy->getRemainingQty() == 0);
    assert(sell->getRemainingQty() == 60);

    assert(book.getBestSell("AAPL")->getId() == 10);

    cout << "testPartialFill passed\n";
}

// 3. One incoming buy consumes multiple sell price levels
void testMultipleSellLevels() {
    OrderBook book;
    MatchingEngine engine(book);

    Order* sell1 = storeAndGet(
        book, makeOrder(101, 100, 40, "AAPL", OrderType::Sell)
    );
    Order* sell2 = storeAndGet(
        book, makeOrder(102, 102, 50, "AAPL", OrderType::Sell)
    );
    Order* sell3 = storeAndGet(
        book, makeOrder(103, 105, 100, "AAPL", OrderType::Sell)
    );

    assert(book.addToBook(101));
    assert(book.addToBook(102));
    assert(book.addToBook(103));

    Order* buy = storeAndGet(
        book, makeOrder(201, 103, 70, "AAPL", OrderType::Buy)
    );

    engine.processOrder(buy);

    assert(engine.getTrades().size() == 2);

    const Trade& t1 = engine.getTrades()[0];
    const Trade& t2 = engine.getTrades()[1];

    assert(t1.getSellOrderId() == 101);
    assert(t1.getPrice() == 100);
    assert(t1.getQty() == 40);

    assert(t2.getSellOrderId() == 102);
    assert(t2.getPrice() == 102);
    assert(t2.getQty() == 30);

    assert(buy->getRemainingQty() == 0);
    assert(sell1->getRemainingQty() == 0);
    assert(sell2->getRemainingQty() == 20);
    assert(sell3->getRemainingQty() == 100);

    assert(book.getBestSell("AAPL")->getId() == 102);

    cout << "testMultipleSellLevels passed\n";
}

// 4. Buy limit does not cross best ask
void testBuyLimitDoesNotCross() {
    OrderBook book;
    MatchingEngine engine(book);

    Order* sell = storeAndGet(
        book, makeOrder(301, 110, 50, "AAPL", OrderType::Sell)
    );
    assert(book.addToBook(sell->getId()));

    Order* buy = storeAndGet(
        book, makeOrder(302, 105, 50, "AAPL", OrderType::Buy)
    );

    engine.processOrder(buy);

    assert(engine.getTrades().empty());
    assert(buy->getRemainingQty() == 50);
    assert(book.getBestBuy("AAPL")->getId() == 302);
    assert(book.getBestSell("AAPL")->getId() == 301);

    cout << "testBuyLimitDoesNotCross passed\n";
}

// 5. Incoming sell matches resting buy at resting bid price
void testSellMatchesBuy() {
    OrderBook book;
    MatchingEngine engine(book);

    Order* buy = storeAndGet(
        book, makeOrder(401, 110, 60, "MSFT", OrderType::Buy)
    );
    assert(book.addToBook(buy->getId()));

    Order* sell = storeAndGet(
        book, makeOrder(402, 105, 60, "MSFT", OrderType::Sell)
    );

    engine.processOrder(sell);

    assert(engine.getTrades().size() == 1);

    const Trade& trade = engine.getTrades()[0];
    assert(trade.getBuyOrderId() == 401);
    assert(trade.getSellOrderId() == 402);
    assert(trade.getPrice() == 110);
    assert(trade.getQty() == 60);

    assert(buy->getRemainingQty() == 0);
    assert(sell->getRemainingQty() == 0);
    assert(book.getBestBuy("MSFT") == nullptr);

    cout << "testSellMatchesBuy passed\n";
}

// 6. Sell limit does not cross best bid
void testSellLimitDoesNotCross() {
    OrderBook book;
    MatchingEngine engine(book);

    Order* buy = storeAndGet(
        book, makeOrder(501, 100, 50, "MSFT", OrderType::Buy)
    );
    assert(book.addToBook(buy->getId()));

    Order* sell = storeAndGet(
        book, makeOrder(502, 105, 50, "MSFT", OrderType::Sell)
    );

    engine.processOrder(sell);

    assert(engine.getTrades().empty());
    assert(sell->getRemainingQty() == 50);
    assert(book.getBestSell("MSFT")->getId() == 502);
    assert(book.getBestBuy("MSFT")->getId() == 501);

    cout << "testSellLimitDoesNotCross passed\n";
}

// 7. Different tickers must never match
void testDifferentTickersDoNotMatch() {
    OrderBook book;
    MatchingEngine engine(book);

    Order* sell = storeAndGet(
        book, makeOrder(601, 100, 50, "AAPL", OrderType::Sell)
    );
    assert(book.addToBook(sell->getId()));

    Order* buy = storeAndGet(
        book, makeOrder(602, 110, 50, "MSFT", OrderType::Buy)
    );

    engine.processOrder(buy);

    assert(engine.getTrades().empty());
    assert(buy->getRemainingQty() == 50);
    assert(sell->getRemainingQty() == 50);

    assert(book.getBestBuy("MSFT")->getId() == 602);
    assert(book.getBestSell("AAPL")->getId() == 601);

    cout << "testDifferentTickersDoNotMatch passed\n";
}

int main() {
    testSingleFullMatch();
    testPartialFill();
    testMultipleSellLevels();
    testBuyLimitDoesNotCross();
    testSellMatchesBuy();
    testSellLimitDoesNotCross();
    testDifferentTickersDoNotMatch();

    cout << "\nAll MatchingEngine tests passed!\n";
    return 0;
}
