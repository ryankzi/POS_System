#pragma once
#include "BaseProduct.h"

// =========================================================================
// ООП ПРИНЦИП: НАСЛЕДЯВАНЕ
// PhysicalProduct наследява BaseProduct. Взима id, name, price и category наготово,
// като добавя свои специфични неща (тегло и наличност).
// =========================================================================
class PhysicalProduct : public BaseProduct {
private:
    // ООП ПРИНЦИП: ЕНКАПСУЛАЦИЯ (чрез private)
    // Тези са private, за да не може никой да бръкне отвън и да направи 
    // наличността отрицателна. Променя се само през специални методи.
    double weight;
    int stockQuantity;
    int minimumThreshold; // Функционалност 8: Лимит за предупреждение за малко бройки

public:
    PhysicalProduct(std::string id, std::string name, double price, std::string category, double weight, int stockQuantity, int threshold = 5)
        : BaseProduct(id, name, price, category), weight(weight), stockQuantity(stockQuantity), minimumThreshold(threshold) {}

    int getStockQuantity() const { return stockQuantity; }
    
    // Зареждане на стока (Функционалност 3)
    void restock(int quantity) {
        if (quantity > 0) stockQuantity += quantity;
    }

    // Намаляване на стока при продажба (Функционалност 3 & 5)
    bool reduceStock(int quantity) {
        if (stockQuantity >= quantity) {
            stockQuantity -= quantity;
            return true; // Има достатъчно бройки
        }
        return false; // Няма достатъчно бройки
    }

    // Проверка дали стоката е на привършване (Функционалност 8)
    bool isLowStock() const {
        return stockQuantity <= minimumThreshold;
    }

    // ООП ПРИНЦИП: ПОЛИМОРФИЗЪМ (Override)
    // Пренаписваме виртуалния метод от базовия клас, за да показва специфичната
    // информация за физически продукт (тегло и бройки).
    std::string getDetails() const override {
        return name + " [" + category + "] (ID: " + id + ") - Наличност: " + std::to_string(stockQuantity);
    }
};