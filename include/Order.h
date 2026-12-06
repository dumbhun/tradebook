
#ifndef ORDER_H
#define ORDER_H

#include <cstdint>

enum class Side {
    BUY,
    SELL
};

enum class OrderType {
    LIMIT,
    MARKET
};

enum class TimeInForce {
    GTC,
    IOC,
    FOK
};

class Order {
public:

    uint64_t order_id;

    Side side;
    OrderType type;
    TimeInForce tif;

    int64_t price;

    uint32_t quantity;
    uint32_t remaining_quantity;

    uint64_t timestamp;

    Order(uint64_t id,
          Side s,
          OrderType t,
          int64_t p,
          uint32_t q,
          uint64_t time,
          TimeInForce policy = TimeInForce::GTC);
};

#endif
