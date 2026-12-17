// Food Ordering System — console application
// Author: Rumman Saqib
// Menu browsing, cart, order placement and final bill with tax and discount.
// Orders are appended to orders.txt so the history survives restarts.

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
#include <ctime>

using namespace std;

class MenuItem {
public:
    int id; string name; string category; double price;
    MenuItem(int i, string n, string c, double p) : id(i), name(n), category(c), price(p) {}
};

class CartLine {
public:
    const MenuItem* item; int qty;
    double total() const { return item->price * qty; }
};

class Restaurant {
    vector<MenuItem> menu;
    vector<CartLine> cart;
    const double TAX = 0.16;  // 16% GST

public:
    Restaurant() {
        menu = {
            {1, "Chicken Burger", "Burgers", 550}, {2, "Zinger Burger", "Burgers", 650},
            {3, "Beef Burger", "Burgers", 750},    {4, "Chicken Karahi (half)", "Desi", 1200},
            {5, "Chicken Biryani", "Desi", 450},   {6, "Seekh Kabab (4 pcs)", "Desi", 600},
            {7, "Pizza Fajita (M)", "Pizza", 1300}, {8, "Fries", "Sides", 250},
            {9, "Soft Drink", "Drinks", 120},      {10, "Mint Margarita", "Drinks", 350},
        };
    }

    void showMenu() const {
        cout << "\n" << left << setw(5) << "ID" << setw(24) << "Item" << setw(10) << "Category" << right << setw(8) << "Rs" << "\n";
        cout << string(47, '-') << "\n";
        for (auto& m : menu)
            cout << left << setw(5) << m.id << setw(24) << m.name << setw(10) << m.category << right << setw(8) << fixed << setprecision(0) << m.price << "\n";
    }

    const MenuItem* find(int id) const {
        for (auto& m : menu) if (m.id == id) return &m;
        return nullptr;
    }

    void add(int id, int qty) {
        const MenuItem* m = find(id);
        if (!m) { cout << "No item with that ID.\n"; return; }
        if (qty <= 0) { cout << "Quantity must be at least 1.\n"; return; }
        for (auto& l : cart) if (l.item == m) { l.qty += qty; cout << "Updated " << m->name << " x" << l.qty << "\n"; return; }
        cart.push_back({m, qty});
        cout << "Added " << m->name << " x" << qty << "\n";
    }

    void remove(int id) {
        for (size_t i = 0; i < cart.size(); ++i)
            if (cart[i].item->id == id) { cout << "Removed " << cart[i].item->name << "\n"; cart.erase(cart.begin() + i); return; }
        cout << "That item is not in your cart.\n";
    }

    double subtotal() const { double s = 0; for (auto& l : cart) s += l.total(); return s; }

    void showCart() const {
        if (cart.empty()) { cout << "Your cart is empty.\n"; return; }
        cout << "\n" << left << setw(24) << "Item" << right << setw(5) << "Qty" << setw(10) << "Total" << "\n" << string(39, '-') << "\n";
        for (auto& l : cart)
            cout << left << setw(24) << l.item->name << right << setw(5) << l.qty << setw(10) << fixed << setprecision(0) << l.total() << "\n";
        cout << string(39, '-') << "\n" << left << setw(29) << "Subtotal" << right << setw(10) << subtotal() << "\n";
    }

    void checkout(const string& customer) {
        if (cart.empty()) { cout << "Add something to your cart first.\n"; return; }
        double sub = subtotal();
        double discount = sub >= 3000 ? sub * 0.10 : 0;  // 10% off orders of Rs 3000+
        double tax = (sub - discount) * TAX;
        double total = sub - discount + tax;

        time_t t = time(nullptr); char date[20]; strftime(date, sizeof(date), "%Y-%m-%d %H:%M", localtime(&t));
        cout << "\n=========== BILL ===========\nCustomer: " << customer << "\nDate: " << date << "\n";
        showCart();
        cout << fixed << setprecision(0);
        if (discount > 0) cout << left << setw(29) << "Discount (10%)" << right << setw(10) << -discount << "\n";
        cout << left << setw(29) << "GST (16%)" << right << setw(10) << tax << "\n";
        cout << left << setw(29) << "TOTAL" << right << setw(10) << total << "\n============================\n";

        ofstream out("orders.txt", ios::app);
        out << date << '|' << customer << '|' << cart.size() << " items|" << fixed << setprecision(0) << total << '\n';
        cart.clear();
        cout << "Order placed. Thank you!\n";
    }

    void history() const {
        ifstream in("orders.txt"); string line; bool any = false;
        while (getline(in, line)) { cout << line << "\n"; any = true; }
        if (!any) cout << "No previous orders.\n";
    }
};

int readInt(const string& p) {
    int v; while (true) { cout << p; if (cin >> v) { cin.ignore(numeric_limits<streamsize>::max(), '\n'); return v; }
        cout << "Please enter a number.\n"; cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); }
}

int main() {
    Restaurant r;
    while (true) {
        cout << "\n===== FOOD ORDERING SYSTEM =====\n1. View menu\n2. Add to cart\n3. Remove from cart\n4. View cart\n5. Checkout\n6. Order history\n0. Exit\n";
        int ch = readInt("Choose an option: ");
        if (ch == 0) { cout << "Goodbye!\n"; break; }
        switch (ch) {
            case 1: r.showMenu(); break;
            case 2: { int id = readInt("Item ID: "); r.add(id, readInt("Quantity: ")); break; }
            case 3: r.remove(readInt("Item ID to remove: ")); break;
            case 4: r.showCart(); break;
            case 5: { string name; cout << "Your name: "; getline(cin, name); r.checkout(name); break; }
            case 6: r.history(); break;
            default: cout << "Invalid option.\n";
        }
    }
}
