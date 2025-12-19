#include "OrderBook.hpp"
#include <iostream>

int main() {
    OrderBook engine;

    std::cout << "--- Building Liquidity ---" << std::endl;
    engine.addOrder(Order(1, Side::Sell, 105, 10));
    engine.addOrder(Order(2, Side::Sell, 104, 10));
    engine.addOrder(Order(3, Side::Sell, 103, 10));
    
    engine.display();

    std::cout << "--- Large Buy Order Sweeps the Book ---" << std::endl;
    // This Buy at 110 should match with ALL three sells (103, 104, 105)
    engine.addOrder(Order(4, Side::Buy, 110, 25));

    engine.display(); // Should show 5 units remaining at Price 105

    return 0;
}