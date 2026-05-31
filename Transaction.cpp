#include "Transaction.h"
#include <iostream>
#include <iomanip>

void Transaction::addItem(std::shared_ptr<PhysicalProduct> product, int quantity) {
    if (!product) return;
    
    // Тук системата се опитва да намали количеството в склада. Ако е успешно, добавя в количката.
    if (product->reduceStock(quantity)) {
        cartItems[product] += quantity;
        std::cout << "Добавено в количката: " << quantity << "x " << product->getName() << "\n";
    } else {
        std::cout << "Грешка: Няма достатъчно бройки от " << product->getName() << "!\n";
    }
}

void Transaction::applyDiscount(double percentage) {
    if (percentage >= 0.0 && percentage <= 100.0) {
        discountPercentage = percentage;
        std::cout << "Приложена отстъпка от " << percentage << "% на цялата сметка.\n";
    }
}

double Transaction::calculateSubtotal() const {
    double subtotal = 0.0;
    for (const auto& pair : cartItems) {
        subtotal += pair.first->getPrice() * pair.second;
    }
    return subtotal;
}

double Transaction::calculateTotal() const {
    double subtotal = calculateSubtotal();
    return subtotal * ((100.0 - discountPercentage) / 100.0);
}

void Transaction::printReceipt() const {
    std::cout << "\n====================================\n";
    std::cout << "           КАСОВА БЕЛЕЖКА           \n";
    std::cout << "====================================\n";
    
    for (const auto& pair : cartItems) {
        auto p = pair.first;
        int qty = pair.second;
        double itemTotal = p->getPrice() * qty;
        std::cout << p->getName() << " (" << qty << " бр. x " << std::fixed << std::setprecision(2) << p->getPrice() << " лв.) -> " << itemTotal << " лв.\n";
    }
    std::cout << "------------------------------------\n";
    
    double subtotal = calculateSubtotal();
    double finalTotal = calculateTotal();
    double vatAmount = finalTotal * 0.20; // 20% ДДС
    
    if (discountPercentage > 0.0) {
        std::cout << "Междинна сума: " << subtotal << " лв.\n";
        std::cout << "Отстъпка (" << discountPercentage << "%): -" << (subtotal - finalTotal) << " лв.\n";
    }
    
    std::cout << "Включено ДДС (20%): " << vatAmount << " лв.\n";
    std::cout << "ОБЩО ЗА ПЛАЩАНЕ:    " << finalTotal << " лв.\n";
    std::cout << "====================================\n\n";
}