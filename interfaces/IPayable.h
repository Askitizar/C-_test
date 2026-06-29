#pragma once

class IPayable {
public:
    virtual void processPayment() const = 0;
    virtual ~IPayable() {}
};