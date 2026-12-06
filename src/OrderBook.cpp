
#include "../include/OrderBook.h"

#include <iostream>
#include <algorithm>
#include <fstream>
using namespace std;

uint32_t OrderBook::getRemainingQuantity(uint64_t order_id) const {

    auto found = order_index.find(order_id);

    if(found == order_index.end())
        return 0;

    return found->second.position->remaining_quantity;
}

size_t OrderBook::getActiveOrderCount() const {

    return order_index.size();
}
bool OrderBook::hasEnoughLiquidity(const Order& order) const {

    uint64_t available = 0;

    if(order.side == Side::BUY) {

        for(const auto& level : asks) {

            if(order.type == OrderType::LIMIT &&
               level.first > order.price)
                break;

            for(const auto& sell : level.second) {

                available += sell.remaining_quantity;

                if(available >= order.remaining_quantity)
                    return true;
            }
        }
    }
    else {

        for(const auto& level : bids) {

            if(order.type == OrderType::LIMIT &&
               level.first < order.price)
                break;

            for(const auto& buy : level.second) {

                available += buy.remaining_quantity;

                if(available >= order.remaining_quantity)
                    return true;
            }
        }
    }

    return false;
}



void OrderBook::addOrder(Order order) {

    if(order.order_id == 0 ||
   order.quantity == 0 ||
   order.remaining_quantity == 0 ||
   order.remaining_quantity > order.quantity ||
   (order.type == OrderType::LIMIT && order.price <= 0) ||
   order_index.count(order.order_id))
    return;

    // FOK: reject unless the entire quantity can execute
    if(order.tif == TimeInForce::FOK) {

        if(!hasEnoughLiquidity(order)) {
            cout << "FOK order rejected: insufficient liquidity\n";
            return;
        }
    }

    if(order.side == Side::BUY) {

        matchBuy(order);

        if(order.remaining_quantity > 0 &&
           order.type == OrderType::LIMIT &&
           order.tif == TimeInForce::GTC) {

            bids[order.price].push_back(order);

            auto it = bids[order.price].end();
            --it;

            order_index[order.order_id] = {
                Side::BUY, order.price, it
            };
        }
    }
    else {

        matchSell(order);

        if(order.remaining_quantity > 0 &&
           order.type == OrderType::LIMIT &&
           order.tif == TimeInForce::GTC) {

            asks[order.price].push_back(order);

            auto it = asks[order.price].end();
            --it;

            order_index[order.order_id] = {
                Side::SELL, order.price, it
            };
        }
    }
}


void OrderBook::matchBuy(Order& order) {

    while(order.remaining_quantity > 0 && !asks.empty()) {

        auto it = asks.begin();

        if(order.type == OrderType::LIMIT &&
           order.price < it->first)
            break;

        auto& sellOrders = it->second;

        while(order.remaining_quantity > 0 &&
              !sellOrders.empty()) {

            Order& sell = sellOrders.front();

            uint32_t executed = min(
                order.remaining_quantity,
                sell.remaining_quantity
            );

            Trade trade;

            trade.trade_id = next_trade_id++;
            trade.buy_order_id = order.order_id;
            trade.sell_order_id = sell.order_id;
            trade.price = sell.price;
            trade.quantity = executed;

            trades.push_back(trade);

            order.remaining_quantity -= executed;
            sell.remaining_quantity -= executed;

            if(sell.remaining_quantity == 0) {

                order_index.erase(sell.order_id);
                sellOrders.pop_front();
            }
        }

        if(sellOrders.empty())
            asks.erase(it);
    }
}

void OrderBook::matchSell(Order& order) {

    while(order.remaining_quantity > 0 && !bids.empty()) {

        auto it = bids.begin();

        if(order.type == OrderType::LIMIT &&
           order.price > it->first)
            break;

        auto& buyOrders = it->second;

        while(order.remaining_quantity > 0 &&
              !buyOrders.empty()) {

            Order& buy = buyOrders.front();

            uint32_t executed = min(
                order.remaining_quantity,
                buy.remaining_quantity
            );

            Trade trade;

            trade.trade_id = next_trade_id++;
            trade.buy_order_id = buy.order_id;
            trade.sell_order_id = order.order_id;
            trade.price = buy.price;
            trade.quantity = executed;

            trades.push_back(trade);

            order.remaining_quantity -= executed;
            buy.remaining_quantity -= executed;

            if(buy.remaining_quantity == 0) {

                order_index.erase(buy.order_id);
                buyOrders.pop_front();
            }
        }

        if(buyOrders.empty())
            bids.erase(it);
    }
}

// Cancel an active order
bool OrderBook::cancelOrder(uint64_t order_id) {

    auto found = order_index.find(order_id);

    if(found == order_index.end())
        return false;

    Side side = found->second.side;
    int64_t price = found->second.price;

    auto position = found->second.position;

    if(side == Side::BUY) {

        auto level = bids.find(price);

        level->second.erase(position);

        if(level->second.empty())
            bids.erase(level);
    }
    else {

        auto level = asks.find(price);

        level->second.erase(position);

        if(level->second.empty())
            asks.erase(level);
    }

    order_index.erase(found);

    return true;
}

// Modify an active order
bool OrderBook::modifyOrder(
    uint64_t order_id,
    int64_t new_price,
    uint32_t new_quantity
) {

    auto found = order_index.find(order_id);

   if(found == order_index.end() ||
   new_quantity == 0 ||
   new_price <= 0)
    return false;

    Order updated = *(found->second.position);

    // Cancel old order first
    cancelOrder(order_id);

    updated.price = new_price;
    updated.quantity = new_quantity;
    updated.remaining_quantity = new_quantity;

    // Reinsert at the back of its new price level.
    // Modified orders lose their previous time priority.
    addOrder(updated);

    return true;
}

void OrderBook::displayBook() const {

    cout << "\n========== ORDER BOOK ==========\n";

    cout << "\nBUY ORDERS:\n";

    for(const auto& level : bids) {

        for(const auto& order : level.second) {

            cout << "ID: " << order.order_id
                 << " | Price: " << order.price
                 << " | Quantity: "
                 << order.remaining_quantity << endl;
        }
    }

    cout << "\nSELL ORDERS:\n";

    for(const auto& level : asks) {

        for(const auto& order : level.second) {

            cout << "ID: " << order.order_id
                 << " | Price: " << order.price
                 << " | Quantity: "
                 << order.remaining_quantity << endl;
        }
    }

    cout << "================================\n";
}

void OrderBook::displayTrades() const {

    cout << "\n========== EXECUTED TRADES ==========\n";

    for(const auto& trade : trades) {

        cout << "Trade ID: " << trade.trade_id
             << " | Buy Order: " << trade.buy_order_id
             << " | Sell Order: " << trade.sell_order_id
             << " | Price: " << trade.price
             << " | Quantity: " << trade.quantity
             << endl;
    }
}

bool OrderBook::exportTradesToCSV(const std::string& filename) const {

    std::ofstream file(filename);

    if(!file.is_open()) {
        std::cerr << "Error: Could not create CSV file.\n";
        return false;
    }

    // CSV header
    file << "Trade ID,Buy Order ID,Sell Order ID,Price,Quantity\n";

    for(const auto& trade : trades) {

        file << trade.trade_id << ","
             << trade.buy_order_id << ","
             << trade.sell_order_id << ","
             << trade.price << ","
             << trade.quantity << "\n";
    }

    file.close();

    return true;
}


bool OrderBook::getBestBid(int64_t& price) const {

    if(bids.empty())
        return false;

    price = bids.begin()->first;
    return true;
}

bool OrderBook::getBestAsk(int64_t& price) const {

    if(asks.empty())
        return false;

    price = asks.begin()->first;
    return true;
}

bool OrderBook::getSpread(int64_t& spread) const {

    if(bids.empty() || asks.empty())
        return false;

    spread = asks.begin()->first - bids.begin()->first;

    return true;
}

uint64_t OrderBook::getTotalTradedVolume() const {

    uint64_t volume = 0;

    for(const auto& trade : trades) {
        volume += trade.quantity;
    }

    return volume;
}

const vector<Trade>& OrderBook::getTradeHistory() const {

    return trades;
}
