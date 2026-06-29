#include "Food.h"
#include <iostream>

using namespace std;

Food::Food(int id, string name, double price, int stock, string expDate)
    : Product(id, name, price, stock), expirationDate(expDate) {}

void Food::showInfo() const {
    cout << "[Еда] ID: " << id << " | Название: " << name 
         << " | Цена: " << price << " руб. | На складе: " << stock 
         << " шт. | Срок годности: " << expirationDate << endl;
}

string Food::getType() const { return "Food"; }

bool Food::sell(int quantity) {
    if (stock >= quantity) {
        stock -= quantity;
        return true;
    }
    return false;
}

void Food::processPayment() const {
    cout << "Оплата еды '" << name << "' прошла успешно через гастро-транзакцию." << endl;
}