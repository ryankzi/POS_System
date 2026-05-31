#include "InventoryManager.h"
#include <iostream>

void InventoryManager::addProduct(std::shared_ptr<PhysicalProduct> product) {
    if (product) products.push_back(product);
}

std::shared_ptr<PhysicalProduct> InventoryManager::findProductById(const std::string& id) const {
    for (const auto& p : products) {
        if (p->getId() == id) return p;
    }
    return nullptr;
}

std::vector<std::shared_ptr<PhysicalProduct>> InventoryManager::filterByCategory(const std::string& cat) const {
    std::vector<std::shared_ptr<PhysicalProduct>> filtered;
    for (const auto& p : products) {
        if (p->getCategory() == cat) filtered.push_back(p);
    }
    return filtered;
}

void InventoryManager::checkLowStockAlerts() const {
    std::cout << "\n[ СИСТЕМНО ИЗВЕСТИЕ ЗА НАЛИЧНОСТИ ]\n";
    for (const auto& p : products) {
        if (p->isLowStock()) {
            std::cout << "ВНИМАНИЕ: Продуктът " << p->getName() << " е на привършване! Остават: " << p->getStockQuantity() << " бр.\n";
        }
    }
    std::cout << "-----------------------------------\n";
}

void InventoryManager::displayInventory() const {
    std::cout << "\n--- СКЛАДОВА НАЛИЧНОСТ ---\n";
    for (const auto& p : products) {
        std::cout << p->getDetails() << " | Цена: " << p->getPrice() << " лв.\n";
    }
    std::cout << "--------------------------\n";
}