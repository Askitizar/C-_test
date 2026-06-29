#pragma once

class ISellable {
public:
    virtual bool sell(int quantity) = 0;
    virtual ~ISellable() {}
};