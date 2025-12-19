#ifndef ORDERBOOK_HPP
#define ORDERBOOK_HPP

#include "Order.hpp"
#include <map>
#include <list>
#include <unordered_map>
#include <vector>

class OrderBook {
private:
    // A PriceLevel is just a list of orders sitting at that price
    using PriceLevel = std::list<Order>;

    // Bids: Highest price first (std::greater)
    std::map<int64_t, PriceLevel, std::greater<int64_t>> bids;
    // Asks: Lowest price first (std::less)
    std::map<int64_t, PriceLevel, std::less<int64_t>> asks;

    // Fast lookup: OrderID -> Iterator to the order in the list (O(1) cancel)
    std::unordered_map<uint64_t, PriceLevel::iterator> orderMap;

public:
    void display() const;
    void addOrder(Order order);
    void cancelOrder(uint64_t orderId);
    // We will add matching logic in the next step
};
struct Trade {
    uint64_t buyerId;
    uint64_t sellerId;
    int64_t price;
    uint32_t quantity;
};

#endif