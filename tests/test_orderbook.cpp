
#include "../include/OrderBook.h"

#include <iostream>
#include <cassert>

using namespace std;

void testOrderCreation() {

    Order order(1, Side::BUY, OrderType::LIMIT,
                10000, 100, 1);

    assert(order.order_id == 1);
    assert(order.price == 10000);
    assert(order.quantity == 100);
    assert(order.remaining_quantity == 100);

    cout << "Order creation: PASSED\n";
}

void testCancellation() {

    OrderBook book;

    Order order(1, Side::BUY, OrderType::LIMIT,
                10000, 100, 1);

    book.addOrder(order);

    assert(book.getActiveOrderCount() == 1);
    assert(book.cancelOrder(1));
    assert(!book.cancelOrder(1));
    assert(book.getActiveOrderCount() == 0);

    cout << "Cancellation: PASSED\n";
}

void testPartialExecution() {

    OrderBook book;

    Order sell(1, Side::SELL, OrderType::LIMIT,
               10000, 50, 1);

    Order buy(2, Side::BUY, OrderType::LIMIT,
              10000, 30, 2);

    book.addOrder(sell);
    book.addOrder(buy);

    assert(book.getRemainingQuantity(1) == 20);
    assert(book.getActiveOrderCount() == 1);

    cout << "Partial execution: PASSED\n";
}

void testIOC() {

    OrderBook book;

    Order sell(1, Side::SELL, OrderType::LIMIT,
               10000, 50, 1);

    book.addOrder(sell);

    Order ioc(2, Side::BUY, OrderType::LIMIT,
              10000, 70, 2, TimeInForce::IOC);

    book.addOrder(ioc);

    assert(book.getRemainingQuantity(1) == 0);
    assert(book.getActiveOrderCount() == 0);

    cout << "IOC: PASSED\n";
}

void testMarketData() {

    OrderBook book;

    Order buy(1, Side::BUY, OrderType::LIMIT,
              9900, 100, 1);

    Order sell(2, Side::SELL, OrderType::LIMIT,
               10100, 100, 2);

    book.addOrder(buy);
    book.addOrder(sell);

    int64_t bid, ask, spread;

    assert(book.getBestBid(bid));
    assert(book.getBestAsk(ask));
    assert(book.getSpread(spread));

    assert(bid == 9900);
    assert(ask == 10100);
    assert(spread == 200);

    cout << "Market data tests: PASSED\n";
}

void testDuplicateOrderID() {

    OrderBook book;

    Order first(1, Side::BUY, OrderType::LIMIT,
                10000, 100, 1);

    Order duplicate(1, Side::SELL, OrderType::LIMIT,
                    10000, 50, 2);

    book.addOrder(first);
    book.addOrder(duplicate);

    assert(book.getActiveOrderCount() == 1);
    assert(book.getRemainingQuantity(1) == 100);

    cout << "Duplicate order ID: PASSED\n";
}

void testZeroQuantity() {

    OrderBook book;

    Order order(1, Side::BUY, OrderType::LIMIT,
                10000, 0, 1);

    book.addOrder(order);

    assert(book.getActiveOrderCount() == 0);

    cout << "Zero quantity: PASSED\n";
}

void testMarketOrderNoLiquidity() {

    OrderBook book;

    Order marketBuy(1, Side::BUY, OrderType::MARKET,
                    0, 50, 1);

    book.addOrder(marketBuy);

    assert(book.getActiveOrderCount() == 0);
    assert(book.getTradeHistory().empty());

    cout << "Market order without liquidity: PASSED\n";
}

void testFOKInsufficientLiquidity() {

    OrderBook book;

    Order sell(1, Side::SELL, OrderType::LIMIT,
               10000, 50, 1);

    Order fokBuy(2, Side::BUY, OrderType::LIMIT,
                 10000, 70, 2, TimeInForce::FOK);

    book.addOrder(sell);
    book.addOrder(fokBuy);

    assert(book.getRemainingQuantity(1) == 50);
    assert(book.getActiveOrderCount() == 1);
    assert(book.getTradeHistory().empty());

    cout << "FOK insufficient liquidity: PASSED\n";
}

void testFOKSufficientLiquidity() {

    OrderBook book;

    Order sell(1, Side::SELL, OrderType::LIMIT,
               10000, 50, 1);

    Order fokBuy(2, Side::BUY, OrderType::LIMIT,
                 10000, 30, 2, TimeInForce::FOK);

    book.addOrder(sell);
    book.addOrder(fokBuy);

    assert(book.getRemainingQuantity(1) == 20);
    assert(book.getActiveOrderCount() == 1);

    assert(book.getTradeHistory().size() == 1);
    assert(book.getTradeHistory()[0].quantity == 30);

    cout << "FOK sufficient liquidity: PASSED\n";
}
int main() {

    testMarketData();
    testOrderCreation();
    testCancellation();
    testPartialExecution();
    testIOC();

    testDuplicateOrderID();
    testZeroQuantity();
    testMarketOrderNoLiquidity();
    testFOKInsufficientLiquidity();
    testFOKSufficientLiquidity();

    cout << "\nALL TESTS PASSED!\n";

    return 0;
}
