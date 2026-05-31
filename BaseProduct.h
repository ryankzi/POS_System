#pragma once
#include <string>

// =========================================================================
// ООП ПРИНЦИП: АБСТРАКЦИЯ
// Този клас е "абстрактен" - той е само шаблон. Не можем да създадем просто "Продукт",
// защото в магазина всеки продукт е конкретен (Физически, Дигитален и т.н.).
// =========================================================================
class BaseProduct {
protected:
    // ООП ПРИНЦИП: ЕНКАПСУЛАЦИЯ (чрез protected)
    // Използвам protected, а не private, за да могат класовете-наследници 
    // (като PhysicalProduct) да имат директен достъп до тези данни.
    std::string id;
    std::string name;
    double price;
    std::string category; // Функционалност 2: Категории

public:
    BaseProduct(std::string id, std::string name, double price, std::string category)
        : id(id), name(name), price(price), category(category) {}
    
    // Винаги слагаме virtual деструктор в базовия клас, за да се изтриват правилно
    // обектите от паметта и да няма memory leaks (изтичане на памет).
    virtual ~BaseProduct() = default;

    // Гетъри - позволяват само четене на данните отвън, без да могат да се променят
    std::string getId() const { return id; }
    std::string getName() const { return name; }
    double getPrice() const { return price; }
    std::string getCategory() const { return category; }

    // ООП ПРИНЦИП: ПОЛИМОРФИЗЪМ (Чисто виртуален метод / Pure virtual)
    // Този метод завършва на "= 0", което задължава всеки клас, който наследява 
    // BaseProduct, да напише собствена версия на този метод.
    virtual std::string getDetails() const = 0;
};