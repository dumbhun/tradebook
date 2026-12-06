
#include <iostream>
#include <limits>
#include "../include/OrderBook.h"

using namespace std;

template <typename T>
bool getInput(const string& prompt, T& value) {
    cout << prompt;

    if (!(cin >> value)) {
        cout << "Invalid input! Please enter a valid value.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return false;
    }

    return true;
}

int main() {

    OrderBook book;
    int choice;

    while(true) {
cout << "\n========== TRADEBOOK ==========\n";
cout << "1. Place Order\n";
cout << "2. Cancel Order\n";
cout << "3. Modify Order\n";
cout << "4. Display Order Book\n";
cout << "5. Display Trades\n";
cout << "6. Market Data\n";
cout << "7. Export Trades to CSV\n";
cout << "8. Exit\n";

        if(!getInput("\nEnter choice: ", choice))
            continue;

        if(choice == 1) {

            uint64_t id;
            int side, type;
            int64_t price = 0;
            uint32_t quantity;

            if(!getInput("Order ID: ", id)) continue;
            if(!getInput("Side (1=BUY, 2=SELL): ", side)) continue;
            if(!getInput("Type (1=LIMIT, 2=MARKET): ", type)) continue;

            if(id == 0 || (side != 1 && side != 2) ||
               (type != 1 && type != 2)) {
                cout << "Invalid order details!\n";
                continue;
            }

            if(type == 1) {
                if(!getInput("Price (paise): ", price)) continue;

                if(price <= 0) {
                    cout << "Price must be positive!\n";
                    continue;
                }
            }

            if(!getInput("Quantity: ", quantity)) continue;

            if(quantity == 0) {
                cout << "Quantity must be positive!\n";
                continue;
            }

            Order order(
                id,
                side == 1 ? Side::BUY : Side::SELL,
                type == 1 ? OrderType::LIMIT : OrderType::MARKET,
                price,
                quantity,
                id
            );

            book.addOrder(order);

            cout << "Order submitted!\n";
        }

        else if(choice == 2) {

            uint64_t id;

            if(!getInput("Enter Order ID: ", id))
                continue;

            if(book.cancelOrder(id))
                cout << "Order cancelled successfully!\n";
            else
                cout << "Order not found!\n";
        }

        else if(choice == 3) {

            uint64_t id;
            int64_t new_price;
            uint32_t new_quantity;

            if(!getInput("Enter Order ID: ", id)) continue;
            if(!getInput("New Price (paise): ", new_price)) continue;
            if(!getInput("New Quantity: ", new_quantity)) continue;

            if(new_price <= 0 || new_quantity == 0) {
                cout << "Invalid price or quantity!\n";
                continue;
            }

            if(book.modifyOrder(id, new_price, new_quantity))
                cout << "Order modified successfully!\n";
            else
                cout << "Order modification failed!\n";
        }

        else if(choice == 4) {

            book.displayBook();
        }

        else if(choice == 5) {

            book.displayTrades();
        }

        else if(choice == 6) {

            int64_t bid, ask, spread;

            if(book.getBestBid(bid))
                cout << "Best Bid: " << bid << '\n';
            else
                cout << "No active bids\n";

            if(book.getBestAsk(ask))
                cout << "Best Ask: " << ask << '\n';
            else
                cout << "No active asks\n";

            if(book.getSpread(spread))
                cout << "Spread: " << spread << '\n';

            cout << "Total Traded Volume: "
                 << book.getTotalTradedVolume() << '\n';
        }
       else if(choice == 7) {

    string filename = "trades.csv";

    if(book.exportTradesToCSV(filename))
        cout << "Trades exported successfully to "
             << filename << '\n';
    else
        cout << "CSV export failed!\n";
}
        else if(choice == 8) {

            cout << "Closing TradeBook...\n";
            break;
        }

        else {

            cout << "Invalid choice!\n";
        }
    }

    return 0;
}
