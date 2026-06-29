#pragma once
#include "Product.h"
#include "../interfaces/ISellable.h"
#include "../interfaces/IPayable.h"
#include "../interfaces/IDeliverable.h"

class Misc : public Product, public ISellable, public IPayable, public IDeliverable {
private:
    std::string rarity;

public:
    Misc(int id, std::string name, double price, int stock, std::string rarity);

    void showInfo() const override;
    std::string getType() const override;

    bool sell(int quantity) override;
    void processPayment() const override;
    std::string calculateDelivery() const override;
};