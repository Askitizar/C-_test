#pragma once
#include "Product.h"
#include "../interfaces/ISellable.h"
#include "../interfaces/IPayable.h"

class Food : public Product, public ISellable, public IPayable {
private:
    std::string expirationDate;

public:
    Food(int id, std::string name, double price, int stock, std::string expDate);

    // Переопределение методов Product
    void showInfo() const override;
    std::string getType() const override;

    // Реализация интерфейсов
    bool sell(int quantity) override;
    void processPayment() const override;
};