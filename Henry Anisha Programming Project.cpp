
#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
using namespace std;

// Food class
class Food {
public:
    int id;
    string name;
    double price;

    Food(int i, string n, double p) {
        id = i;
        name = n;
        price = p;
    }
};

// Menu class
class Menu {
public:
    vector<Food> foods;

    Menu() {
        foods.push_back(Food(1, "Burger", 12.50));
        foods.push_back(Food(2, "Pizza", 18.00));
        foods.push_back(Food(3, "Fried Chicken", 15.00));
        foods.push_back(Food(4, "French Fries", 7.00));
        foods.push_back(Food(5, "Pasta", 14.50));
        foods.push_back(Food(6, "Soft Drink", 3.50));
    }

    void displayMenu() {
        cout << "\n========== RESTAURANT MENU ==========\n";
        cout << left << setw(10) << "ID"
             << setw(22) << "Food"
             << "Price (GEL)\n";

        cout << "-------------------------------------\n";

        for (Food f : foods) {
            cout << left << setw(10) << f.id
                 << setw(22) << f.name
                 << fixed << setprecision(2)
                 << f.price << endl;
        }

        cout << "=====================================\n";
    }

    Food* findFood(int id) {
        for (Food &f : foods) {
            if (f.id == id) {
                return &f;
            }
        }
        return nullptr;
    }
};

// Customer class
class Customer {
public:
    string name;
    string phone;

    void getDetails() {
        cout << "\nEnter customer name: ";
        getline(cin >> ws, name);

        cout << "Enter phone number: ";
        getline(cin, phone);
    }

    void displayDetails() {
        cout << "\nCustomer: " << name << endl;
        cout << "Phone: " << phone << endl;
    }
};

// Order class
class Order {
public:
    vector<Food> orderedFoods;
    vector<int> quantities;

    void placeOrder(Menu &menu) {
        int id, quantity;

        while (true) {
            menu.displayMenu();

            cout << "\nEnter food ID (0 to finish ordering): ";
            cin >> id;

            if (id == 0) {
                break;
            }

            Food* selectedFood = menu.findFood(id);

            if (selectedFood == nullptr) {
                cout << "Invalid food ID. Try again.\n";
                continue;
            }

            cout << "Enter quantity: ";
            cin >> quantity;

            if (quantity <= 0) {
                cout << "Quantity must be greater than zero.\n";
                continue;
            }

            orderedFoods.push_back(*selectedFood);
            quantities.push_back(quantity);

            cout << selectedFood->name
                 << " added to your order!\n";
        }
    }

    double calculateTotal() {
        double total = 0;

        for (int i = 0; i < orderedFoods.size(); i++) {
            total += orderedFoods[i].price * quantities[i];
        }

        return total;
    }

    void displayOrder() {
        cout << "\n========== YOUR ORDER ==========\n";

        cout << left << setw(20) << "Food"
             << setw(10) << "Qty"
             << "Price\n";

        for (int i = 0; i < orderedFoods.size(); i++) {
            cout << left << setw(20)
                 << orderedFoods[i].name
                 << setw(10) << quantities[i]
                 << orderedFoods[i].price * quantities[i]
                 << " GEL\n";
        }
    }
};

// Bill class
class Bill {
public:
    void generateBill(Customer &customer, Order &order) {
        double total = order.calculateTotal();

        cout << "\n\n========== RESTAURANT BILL ==========\n";

        customer.displayDetails();
        order.displayOrder();

        cout << "\n-------------------------------------\n";
        cout << fixed << setprecision(2);
        cout << "Subtotal: " << total << " GEL\n";

        double tax = total * 0.18;
        cout << "Tax (18%): " << tax << " GEL\n";

        cout << "-------------------------------------\n";
        cout << "TOTAL BILL: " << total + tax << " GEL\n";
        cout << "=====================================\n";

        cout << "\nThank you for ordering with us!\n";
    }
};

// Main function
int main() {
    Menu menu;
    Customer customer;
    Order order;
    Bill bill;

    int choice;

    cout << "=====================================\n";
    cout << "     WELCOME TO OUR RESTAURANT\n";
    cout << "=====================================\n";

    customer.getDetails();

    do {
        cout << "\n========== MAIN MENU ==========\n";
        cout << "1. Browse Restaurant Menu\n";
        cout << "2. Place an Order\n";
        cout << "3. View Current Order\n";
        cout << "4. Calculate and Print Bill\n";
        cout << "5. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                menu.displayMenu();
                break;

            case 2:
                order.placeOrder(menu);
                break;

            case 3:
                order.displayOrder();
                cout << "Current Total: "
                     << order.calculateTotal()
                     << " GEL\n";
                break;

            case 4:
                if (order.orderedFoods.empty()) {
                    cout << "You have not placed an order yet.\n";
                } else {
                    bill.generateBill(customer, order);
                }
                break;

            case 5:
                cout << "\nThank you! Have a nice day!\n";
                break;

            default:
                cout << "\nInvalid choice. Please try again.\n";
        }

    } while (choice != 5);

    return 0;
}
