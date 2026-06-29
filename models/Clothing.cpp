#include "Clothing.h"
#include <iostream>

using namespace std;

Clothing::Clothing(int id, string name, double price, int stock, string size)
    : Product(id, name, price, stock), size(size) {}

void Clothing::showInfo() const {
    cout << "[Одежда] ID: " << id << " | Название: " << name 
         << " | Цена: " << price << " руб. | На складе: " << stock 
         << " шт. | Размер: " << size << endl;
}

string Clothing::getType() const { return "Clothing"; }

bool Clothing::sell(int quantity) {
    if (stock >= quantity) { stock -= quantity; return true; }
    return false;
}

void Clothing::processPayment() const {
    cout << "Оплата одежды '" << name << "' прошла успешно." << endl;
}

string Clothing::calculateDelivery() const {
    return "Доставка в пункт выдачи с возможностью примерки. Бесплатно.";
}

bool Clothing::processReturn() {
    cout << "Одежда '" << name << "' проверена на целостность бирок и возвращена на склад." << endl;
    stock++;
    return true;
}