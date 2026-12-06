
#include "../include/Order.h"

Order::Order(uint64_t id,
             Side s,
             OrderType t,
             int64_t p,
             uint32_t q,
             uint64_t time,
             TimeInForce policy)
{
    order_id = id;
    side = s;
    type = t;
    tif = policy;

    price = p;
    quantity = q;
    remaining_quantity = q;

    timestamp = time;
}
