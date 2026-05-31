#pragma once
#include <map>
#include <memory>
#include "PhysicalProduct.h"

class Transaction {
private:
    // Използвам map (речник), където ключа е продукта, а стойността е количеството, 
    // което клиентът купува.
    std::map<std::shared_ptr<PhysicalProduct>, int> cartItems;
    double discountPercentage; // Отстъпка (Функц. 7)

public:
    Transaction() : discountPercentage(0.0) {}

    void addItem(std::shared_ptr<PhysicalProduct> product, int quantity); // Продажба (Функц. 5)
    void applyDiscount(double percentage); // Прилагане на отстъпка (Функц. 7)
    
    double calculateSubtotal() const;
    double calculateTotal() const;

    void printReceipt() const; // Касова бележка и ДДС (Функц. 6)
};