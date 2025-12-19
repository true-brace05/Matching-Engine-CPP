#include "OrderBook.hpp"
#include <iostream>

void OrderBook::addOrder(Order order) {
    if (order.side == Side::Buy) {
        // Try to match with existing Sells (Asks)
        while (order.quantity > 0 && !asks.empty()) {
            auto it = asks.begin(); // Best Sell price (Lowest)
            int64_t bestAskPrice = it->first;
            auto& ordersAtLevel = it->second;

            if (order.price >= bestAskPrice) {
                while (!ordersAtLevel.empty() && order.quantity > 0) {
                    auto& sellOrder = ordersAtLevel.front();
                    uint32_t matchQty = std::min(order.quantity, sellOrder.quantity);

                    std::cout << "MATCH: Buy " << order.id << " & Sell " << sellOrder.id 
                              << " | Qty: " << matchQty << " @ Price: " << bestAskPrice << std::endl;

                    order.quantity -= matchQty;
                    sellOrder.quantity -= matchQty;

                    if (sellOrder.quantity == 0) {
                        orderMap.erase(sellOrder.id);
                        ordersAtLevel.pop_front();
                    }
                }
                if (ordersAtLevel.empty()) asks.erase(it);
            } else {
                break; // No more matches possible
            }
        }
        // If still have quantity, add to book
        if (order.quantity > 0) {
            bids[order.price].push_back(order);
            orderMap[order.id] = --bids[order.price].end();
        }
    } 
    else { // Sell side logic is the exact mirror...
        while (order.quantity > 0 && !bids.empty()) {
            auto it = bids.begin(); // Best Buy price (Highest)
            if (order.price <= it->first) {
                auto& ordersAtLevel = it->second;
                while (!ordersAtLevel.empty() && order.quantity > 0) {
                    auto& buyOrder = ordersAtLevel.front();
                    uint32_t matchQty = std::min(order.quantity, buyOrder.quantity);

                    std::cout << "MATCH: Sell " << order.id << " & Buy " << buyOrder.id 
                              << " | Qty: " << matchQty << " @ Price: " << it->first << std::endl;

                    order.quantity -= matchQty;
                    buyOrder.quantity -= matchQty;

                    if (buyOrder.quantity == 0) {
                        orderMap.erase(buyOrder.id);
                        ordersAtLevel.pop_front();
                    }
                }
                if (ordersAtLevel.empty()) bids.erase(it);
            } else break;
        }
        if (order.quantity > 0) {
            asks[order.price].push_back(order);
            orderMap[order.id] = --asks[order.price].end();
        }
    }
}
void OrderBook::display() const {
    std::cout << "\n========== CURRENT ORDER BOOK ==========\n";
    std::cout << "Asks (Sells):\n";
    for (auto it = asks.rbegin(); it != asks.rend(); ++it) {
        uint32_t totalQty = 0;
        for (const auto& order : it->second) totalQty += order.quantity;
        std::cout << "  Price: " << it->first << " | Qty: " << totalQty << "\n";
    }
    std::cout << "----------------------------------------\n";
    std::cout << "Bids (Buys):\n";
    for (auto it = bids.begin(); it != bids.end(); ++it) {
        uint32_t totalQty = 0;
        for (const auto& order : it->second) totalQty += order.quantity;
        std::cout << "  Price: " << it->first << " | Qty: " << totalQty << "\n";
    }
    std::cout << "========================================\n" << std::endl;
}

// Keep your cancelOrder function as it was