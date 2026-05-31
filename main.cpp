#include <iostream>
#include <windows.h> // ДОБАВЕНО ЗА КИРИЛИЦАТА
#include "InventoryManager.h"
#include "Transaction.h"

int main() {
    SetConsoleOutputCP(65001); 
    SetConsoleCP(65001);

   InventoryManager inventory;

    // 1. ДОБАВЯНЕ НА ПРОДУКТИ (Функционалност 1 & 2)
    // Параметри: ID, Име, Цена, Категория, Тегло, Количество, Аларма при X бройки
    auto milk = std::make_shared<PhysicalProduct>("P01", "Мляко 1Л", 3.20, "Млечни", 1.0, 15, 5);
    auto bread = std::make_shared<PhysicalProduct>("P02", "Хляб Добруджа", 1.80, "Печива", 0.5, 20, 10);
    auto cheese = std::make_shared<PhysicalProduct>("P03", "Сирене 400гр", 8.50, "Млечни", 0.4, 3, 5); // Това ще светне като "Low Stock"

    inventory.addProduct(milk);
    inventory.addProduct(bread);
    inventory.addProduct(cheese);

    inventory.displayInventory();

    // 2. ТЪРСЕНЕ И ФИЛТРИРАНЕ (Функционалност 4)
    std::cout << "\n--- Търсене в категория 'Млечни' ---\n";
    auto dairyItems = inventory.filterByCategory("Млечни");
    for (const auto& item : dairyItems) {
        std::cout << "Намерено: " << item->getName() << "\n";
    }

    // 3. ЗАРЕЖДАНЕ НА СКЛАД (Функционалност 3)
    bread->restock(10); // Доставяме още 10 хляба

    // 4. ТРАНЗАКЦИЯ И КАЛИЧНОСТИ (Функционалност 5)
    Transaction cart;
    cart.addItem(milk, 2);      // Успешно (остават 13)
    cart.addItem(cheese, 2);    // Успешно (остава 1 - ще задейства алармата после)
    cart.addItem(bread, 50);    // Грешка: Имаме само 30 хляба

    // 5. ОТСТЪПКИ (Функционалност 7)
    cart.applyDiscount(10.0); // 10% намаление на сметката

    // 6. КАСОВА БЕЛЕЖКА И ДДС (Функционалност 6)
    cart.printReceipt();

    // 7. СИСТЕМА ЗА НИСКА НАЛИЧНОСТ (Функционалност 8)
    inventory.checkLowStockAlerts();

    return 0;
}