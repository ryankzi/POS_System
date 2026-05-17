#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <iomanip>

using namespace std;

class BaseProduct {
protected:
    string id;
    string name;
    double price;

public:
    BaseProduct(string id, string name, double price) 
        : id(id), name(name), price(price) {}
    
    virtual ~BaseProduct() = default;

    string getId() const { return id; }
    string getName() const { return name; }
    double getPrice() const { return price; }

    virtual string getDetails() const = 0; 
};

class PhysicalProduct : public BaseProduct {
private:
    double weight;
    int stockQuantity;

public:
    PhysicalProduct(string id, string name, double price, double weight, int stockQuantity)
        : BaseProduct(id, name, price), weight(weight), stockQuantity(stockQuantity) {}

    int getStockQuantity() const { return stockQuantity; }

    bool reduceStock(int quantity) {
        if (stockQuantity >= quantity) {
            stockQuantity -= quantity;
            return true;
        }
        return false;
    }

    string getDetails() const override {
        return name + " (ID: " + id + ", Weight: " + to_string(weight).substr(0, 4) + "kg) - Stock: " + to_string(stockQuantity);
    }
};

class InventoryManager {
private:
    vector<shared_ptr<PhysicalProduct>> products;

public:
    void addProduct(shared_ptr<PhysicalProduct> product) {
        products.push_back(product);
        cout << "Successfully added product: " << product->getName() << endl;
    }

    void displayInventory() const {
        cout << "\n--- Current Inventory ---\n";
        for (const auto& p : products) {
            cout << p->getDetails() << " | Price: " << fixed << setprecision(2) << p->getPrice() << " lv.\n";
        }
        cout << "----------------------\n";
    }
};

class Transaction {
private:
    map<shared_ptr<PhysicalProduct>, int> items;
    double totalAmount;

public:
    Transaction() : totalAmount(0.0) {}

    void addItem(shared_ptr<PhysicalProduct> product, int quantity) {
        if (product->reduceStock(quantity)) {
            items[product] += quantity;
            totalAmount += product->getPrice() * quantity;
            cout << "Added to cart: " << quantity << "x " << product->getName() << endl;
        } else {
            cout << "Error: Not enough stock for " << product->getName() << endl;
        }
    }

    void printReceipt() const {
        cout << "\n=== RECEIPT ===\n";
        for (const auto& pair : items) {
            auto p = pair.first;
            int qty = pair.second;
            cout << p->getName() << " x" << qty << " - " << fixed << setprecision(2) << (p->getPrice() * qty) << " lv.\n";
        }
        cout << "----------------------\n";
        cout << "TOTAL TO PAY: " << fixed << setprecision(2) << totalAmount << " lv.\n";
        cout << "======================\n\n";
    }
};

int main() {
    InventoryManager inventory;

    auto apple = make_shared<PhysicalProduct>("P001", "Apples", 2.50, 1.0, 50);
    auto milk = make_shared<PhysicalProduct>("P002", "Milk", 3.20, 1.0, 20);

    inventory.addProduct(apple);
    inventory.addProduct(milk);

    inventory.displayInventory();

    Transaction currentTransaction;
    
    currentTransaction.addItem(apple, 5);  
    currentTransaction.addItem(milk, 25);  
    currentTransaction.addItem(milk, 2);   

    currentTransaction.printReceipt();
    inventory.displayInventory();

    return 0;
}