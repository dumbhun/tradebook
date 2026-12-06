
#ifndef ORDERBOOK_H
#define ORDERBOOK_H

#include "Order.h"
#include "Trade.h"
#include <string>
#include <map>
#include <list>
#include <vector>
#include <functional>
#include <cstdint>
#include <unordered_map>
#include <cstddef>



class OrderBook {

private:

    std::map<int64_t, std::list<Order>,
             std::greater<int64_t>> bids;

    std::map<int64_t, std::list<Order>> asks;

    std::vector<Trade> trades;

    uint64_t next_trade_id = 1;

    // Stores the location of every active order
    struct OrderLocation {
        Side side;
        int64_t price;
        std::list<Order>::iterator position;
    };

    std::unordered_map<uint64_t, OrderLocation> order_index;
bool hasEnoughLiquidity(const Order& order) const;
    void matchBuy(Order& order);
    void matchSell(Order& order);

public:

bool exportTradesToCSV(const std::string& filename) const;
    void addOrder(Order order);

    bool cancelOrder(uint64_t order_id);

    bool modifyOrder(uint64_t order_id,
                     int64_t new_price,
                     uint32_t new_quantity);

    void displayBook() const;
    void displayTrades() const;
        uint32_t getRemainingQuantity(uint64_t order_id) const;

   std::size_t getActiveOrderCount() const;
   bool getBestBid(int64_t& price) const;

bool getBestAsk(int64_t& price) const;

bool getSpread(int64_t& spread) const;

uint64_t getTotalTradedVolume() const;

const std::vector<Trade>& getTradeHistory() const;

};


#endif
