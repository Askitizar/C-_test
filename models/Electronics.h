#pragma once
#include "Product.h"
#include "../interfaces/ISellable.h"
#include "../interfaces/IPayable.h"
#include "../interfaces/IDeliverable.h"
#include "../interfaces/IReturnable.h"

class Electronics : public Product, public ISellable, public IPayable, public IDeliverable, public IReturnable {
private:
    int warrantyMonths;

public:
    Electronics(int id, std::string name, double price, int stock, int warranty);

    void showInfo() const override;
    std::string getType() const override;

    bool sell(int quantity) override;
    void processPayment() const override;
    std::string calculateDelivery() const override;
    bool processReturn() override;
};