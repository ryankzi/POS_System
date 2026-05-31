#pragma once
#include <vector>
#include <memory>
#include "PhysicalProduct.h"

class InventoryManager {
private:
    // Използвам std::shared_ptr (умен указател), за да може един и същ продукт 
    // да съществува и в Склада, и в Количката на клиента едновременно.
    std::vector<std::shared_ptr<PhysicalProduct>> products;

public:
    void addProduct(std::shared_ptr<PhysicalProduct> product); // Добавяне (Функц. 1)
    
    // Търсене и филтриране (Функц. 4)
    std::shared_ptr<PhysicalProduct> findProductById(const std::string& id) const;
    std::vector<std::shared_ptr<PhysicalProduct>> filterByCategory(const std::string& cat) const;

    void checkLowStockAlerts() const; // Аларма за малко стока (Функц. 8)
    void displayInventory() const;
};