#pragma once
#include <string>

class Product {
protected:
    int id;
    std::string name;
    double price;
    int stock;

public:
    Product(int id, std::string name, double price, int stock);
    virtual ~Product() {}

    // Чисто виртуальные методы (делают класс абстрактным)
    virtual void showInfo() const = 0;
    virtual std::string getType() const = 0;

    // Геттеры и сеттеры
    int getId() const;
    std::string getName() const;
    double getPrice() const;
    int getStock() const;
    void setStock(int newStock);
};