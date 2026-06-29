#pragma once
#include "Product.h"
#include "../interfaces/ISellable.h"
#include "../interfaces/IPayable.h"
#include "../interfaces/IDeliverable.h"
#include "../interfaces/IReturnable.h"

class Clothing : public Product, public ISellable, public IPayable, public IDeliverable, public IReturnable {
private:
    std::string size;

public:
    Clothing(int id, std::string name, double price, int stock, std::string size);

    void showInfo() const override;
    std::string getType() const override;

    bool sell(int quantity) override;
    void processPayment() const override;
    std::string calculateDelivery() const override;
    bool processReturn() override;
};