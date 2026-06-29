#pragma once
#include <string>

class IDeliverable {
public:
    virtual std::string calculateDelivery() const = 0;
    virtual ~IDeliverable() {}
};