
#ifndef TRADE_H
#define TRADE_H

#include <cstdint>

struct Trade {
    uint64_t trade_id;
    uint64_t buy_order_id;
    uint64_t sell_order_id;

    int64_t price;
    uint32_t quantity;
};

#endif
