#pragma once

class IReturnable {
public:
    virtual bool processReturn() = 0;
    virtual ~IReturnable() {}
};