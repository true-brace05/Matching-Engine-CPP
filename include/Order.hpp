#ifndef ORDER_HPP
#define ORDER_HPP

#include <cstdint>

enum class Side { Buy, Sell };

struct Order {
    uint64_t id;
    Side side;
    int64_t price;
    uint32_t quantity;

    Order(uint64_t id, Side side, int64_t price, uint32_t quantity)
        : id(id), side(side), price(price), quantity(quantity) {}
};

#endif