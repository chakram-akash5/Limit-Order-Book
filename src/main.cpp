
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Order {
    int id;
    int price;
    int quantity;
};

class OrderBook {
private:
    vector<Order> asks;

public:
    void addSellOrder(int id, int price, int quantity) {
        asks.push_back({id, price, quantity});

        cout << "Sell order added: "
             << quantity << " shares at "
             << price << "\n";
    }

    void addBuyOrder(int id, int price, int quantity) {
        cout << "\nBuy order: "
             << quantity << " shares at "
             << price << "\n";

        while (quantity > 0 && !asks.empty()) {
            auto best = min_element(
                asks.begin(),
                asks.end(),
                [](const Order& a, const Order& b) {
                    return a.price < b.price;
                }
            );

            if (best->price > price) {
                break;
            }

            int traded = min(quantity, best->quantity);

            cout << "TRADE: "
                 << traded << " shares at "
                 << best->price << "\n";

            quantity -= traded;
            best->quantity -= traded;

            if (best->quantity == 0) {
                asks.erase(best);
            }
        }

        if (quantity > 0) {
            cout << "Buy order remaining: "
                 << quantity << "\n";
        }
    }

    void printAsks() {
        cout << "\n--- SELL ORDERS ---\n";

        for (const auto& order : asks) {
            cout << "Price: " << order.price
                 << " | Quantity: " << order.quantity
                 << "\n";
        }
    }
};

int main() {
    OrderBook book;

    book.addSellOrder(1, 102, 5);

    book.addBuyOrder(2, 100, 10);

    book.addBuyOrder(3, 102, 3);

    book.printAsks();

    return 0;
}
