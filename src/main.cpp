#include "order_book.hpp"

#include <iostream>

int main() {
    std::cout << "Limit Order Book\n";
    std::cout << "C++ matching engine - under development\n\n";

    lob::OrderBook order_book;
    order_book.print();

    return 0;
}
