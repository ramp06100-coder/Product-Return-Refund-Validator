// Product Return & Refund Validator
// Domain: E-commerce | OOP concepts: Exception Handling, File Handling
// Compile: g++ -std=c++11 return_validator.cpp -o return_validator

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#include <map>
#include <exception>
using namespace std;

// ======================= CUSTOM EXCEPTIONS =======================
class ReturnException : public exception {
protected:
    string msg;
public:
    explicit ReturnException(const string& m) : msg(m) {}
    const char* what() const noexcept override { return msg.c_str(); }
};

class WindowExpiredException : public ReturnException {
public:
    WindowExpiredException(int days, int allowed)
        : ReturnException("Return window expired (" + to_string(days) +
                          " days since purchase, allowed " + to_string(allowed) + ")") {}
};

class NonReturnableException : public ReturnException {
public:
    explicit NonReturnableException(const string& category)
        : ReturnException("Category '" + category + "' does not allow returns") {}
};

class ProductUsedException : public ReturnException {
public:
    explicit ProductUsedException(const string& product)
        : ReturnException("Product '" + product + "' has been used") {}
};

class OrderNotFoundException : public ReturnException {
public:
    explicit OrderNotFoundException(int id)
        : ReturnException("Order #" + to_string(id) + " not found") {}
};

// ======================= DOMAIN CLASSES =======================
class Product {
    int id;
    string name;
    string category;
    double price;
public:
    Product(int i, const string& n, const string& c, double p)
        : id(i), name(n), category(c), price(p) {}
    int getId() const { return id; }
    string getName() const { return name; }
    string getCategory() const { return category; }
    double getPrice() const { return price; }
};

class Order {
    int orderId;
    Product product;
    bool used;
public:
    Order(int id, const Product& p, bool u) : orderId(id), product(p), used(u) {}
    int getOrderId() const { return orderId; }
    const Product& getProduct() const { return product; }
    bool isUsed() const { return used; }
};

// Category rule: the return window is a CONST member
class CategoryRule {
public:
    const string category;
    const int returnWindowDays;   // const member
    const bool returnable;        // const member
    CategoryRule(const string& c = "", int days = 0, bool r = false)
        : category(c), returnWindowDays(days), returnable(r) {}
    // const members block default assignment, so allow copy construction only
    CategoryRule(const CategoryRule& o)
        : category(o.category), returnWindowDays(o.returnWindowDays), returnable(o.returnable) {}
    CategoryRule& operator=(const CategoryRule&) = delete;
};

// ======================= RETURN PROCESSOR =======================
class ReturnProcessor {
    vector<Order> orders;
    vector<CategoryRule> rules;
    string logFile;

    const CategoryRule* findRule(const string& cat) const {
        for (size_t i = 0; i < rules.size(); i++)
            if (rules[i].category == cat) return &rules[i];
        return nullptr;
    }
    const Order& findOrder(int id) const {
        for (size_t i = 0; i < orders.size(); i++)
            if (orders[i].getOrderId() == id) return orders[i];
        throw OrderNotFoundException(id);
    }
    void writeLog(const string& status, const Order& o, const string& detail) const {
        ofstream out(logFile.c_str(), ios::app);
        if (!out) throw runtime_error("Cannot open log file: " + logFile);
        out << status << "|" << o.getOrderId() << "|" << o.getProduct().getName() << "|"
            << o.getProduct().getCategory() << "|" << fixed << setprecision(2)
            << o.getProduct().getPrice() << "|" << detail << "\n";
    }

public:
    explicit ReturnProcessor(const string& file) : logFile(file) {
        rules.reserve(10);
        rules.push_back(CategoryRule("Electronics", 10, true));
        rules.push_back(CategoryRule("Clothing",    30, true));
        rules.push_back(CategoryRule("Books",        7, true));
        rules.push_back(CategoryRule("Grocery",      0, false));
        rules.push_back(CategoryRule("Innerwear",    0, false));
    }

    void addOrder(const Order& o) { orders.push_back(o); }

    void listOrders() const {
        cout << "\n" << left << setw(8) << "Order" << setw(22) << "Product"
             << setw(13) << "Category" << setw(10) << "Price" << "Used\n";
        cout << string(60, '-') << "\n";
        for (size_t i = 0; i < orders.size(); i++) {
            const Product& p = orders[i].getProduct();
            cout << left << setw(8) << orders[i].getOrderId() << setw(22) << p.getName()
                 << setw(13) << p.getCategory() << setw(10) << fixed << setprecision(2)
                 << p.getPrice() << (orders[i].isUsed() ? "Yes" : "No") << "\n";
        }
    }

    // Throws specific exceptions when a rule is broken
    double validate(int orderId, int daysSincePurchase) const {
        const Order& o = findOrder(orderId);                    // OrderNotFound
        const CategoryRule* r = findRule(o.getProduct().getCategory());
        if (!r || !r->returnable)
            throw NonReturnableException(o.getProduct().getCategory());
        if (daysSincePurchase > r->returnWindowDays)
            throw WindowExpiredException(daysSincePurchase, r->returnWindowDays);
        if (o.isUsed())
            throw ProductUsedException(o.getProduct().getName());
        return o.getProduct().getPrice();                       // refund amount
    }

    // Catches each exception type separately and logs the outcome
    void processReturn(int orderId, int daysSincePurchase) {
        try {
            double refund = validate(orderId, daysSincePurchase);
            const Order& o = findOrder(orderId);
            writeLog("APPROVED", o, "Refund issued");
            cout << "[APPROVED] Order #" << orderId << " - refund Rs. "
                 << fixed << setprecision(2) << refund << "\n";
        }
        catch (const WindowExpiredException& e) {
            reject(orderId, "WindowExpired", e.what());
        }
        catch (const NonReturnableException& e) {
            reject(orderId, "NonReturnable", e.what());
        }
        catch (const ProductUsedException& e) {
            reject(orderId, "ProductUsed", e.what());
        }
        catch (const OrderNotFoundException& e) {
            cout << "[ERROR] " << e.what() << " (not logged)\n";
        }
        catch (const ReturnException& e) {            // any other business-rule error
            reject(orderId, "Other", e.what());
        }
        catch (const exception& e) {                  // e.g., file errors
            cout << "[SYSTEM ERROR] " << e.what() << "\n";
        }
    }

    void reject(int orderId, const string& type, const string& reason) {
        writeLog("REJECTED", findOrder(orderId), type + ": " + reason);
        cout << "[REJECTED] Order #" << orderId << " - " << reason << "\n";
    }

    // ---------- Read the log file and summarise ----------
    void summarise() const {
        ifstream in(logFile.c_str());
        if (!in) { cout << "\nNo log file found yet.\n"; return; }

        int approved = 0, rejected = 0;
        double totalRefund = 0;
        map<string, int> reasons;
        string line;

        while (getline(in, line)) {
            vector<string> f;
            stringstream ss(line);
            string tok;
            while (getline(ss, tok, '|')) f.push_back(tok);
            if (f.size() < 6) continue;                 // skip malformed lines

            if (f[0] == "APPROVED") {
                approved++;
                totalRefund += stod(f[4]);
            } else if (f[0] == "REJECTED") {
                rejected++;
                reasons[f[5].substr(0, f[5].find(':'))]++;
            }
        }

        cout << "\n========== RETURNS SUMMARY ==========\n";
        cout << "Total requests   : " << approved + rejected << "\n";
        cout << "Approved         : " << approved << "\n";
        cout << "Rejected         : " << rejected << "\n";
        cout << "Total refunded   : Rs. " << fixed << setprecision(2) << totalRefund << "\n";
        if (!reasons.empty()) {
            cout << "Rejection reasons:\n";
            for (map<string,int>::const_iterator it = reasons.begin(); it != reasons.end(); ++it)
                cout << "  - " << left << setw(15) << it->first << ": " << it->second << "\n";
        }
        cout << "=====================================\n";
    }
};

// ======================= MAIN =======================
int main() {
    ReturnProcessor rp("returns_log.txt");

    rp.addOrder(Order(101, Product(1, "Bluetooth Headphones", "Electronics", 2499.00), false));
    rp.addOrder(Order(102, Product(2, "Cotton T-Shirt",       "Clothing",     799.00), false));
    rp.addOrder(Order(103, Product(3, "Basmati Rice 5kg",     "Grocery",      650.00), false));
    rp.addOrder(Order(104, Product(4, "C++ Programming Book", "Books",        550.00), false));
    rp.addOrder(Order(105, Product(5, "Smart Watch",          "Electronics", 7999.00), true));
    rp.addOrder(Order(106, Product(6, "Denim Jacket",         "Clothing",    2199.00), false));

    int choice;
    do {
        cout << "\n===== Product Return & Refund Validator =====\n"
             << "1. View orders\n2. Request a return\n3. View summary (from log file)\n4. Exit\n"
             << "Choice: ";
        if (!(cin >> choice)) {                 // non-numeric input
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid choice. Please enter a number from 1 to 4.\n";
            choice = 0;
            continue;
        }

        if (choice == 1) {
            rp.listOrders();
        } else if (choice == 2) {
            int id, days;
            cout << "Order ID: ";
            cin >> id;
            cout << "Days since purchase: ";
            cin >> days;
            if (cin.fail() || days < 0) {
                cin.clear(); cin.ignore(1000, '\n');
                cout << "Invalid input.\n";
                continue;
            }
            rp.processReturn(id, days);
        } else if (choice == 3) {
            rp.summarise();
        } else if (choice != 4) {
            cout << "Invalid choice. Please enter a number from 1 to 4.\n";
        }
    } while (choice != 4);

    cout << "Goodbye!\n";
    return 0;
}
