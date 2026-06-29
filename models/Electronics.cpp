#include "Electronics.h"
#include <iostream>

using namespace std;

Electronics::Electronics(int id, string name, double price, int stock, int warranty)
    : Product(id, name, price, stock), warrantyMonths(warranty) {}

void Electronics::showInfo() const {
    cout << "[Техника] ID: " << id << " | Название: " << name 
         << " | Цена: " << price << " руб. | На складе: " << stock 
         << " шт. | Гарантия: " << warrantyMonths << " мес." << endl;
}

string Electronics::getType() const { return "Electronics"; }

bool Electronics::sell(int quantity) {
    if (stock >= quantity) { stock -= quantity; return true; }
    return false;
}

void Electronics::processPayment() const {
    cout << "Оплата техники '" << name << "' проведена. Чек отправлен на email." << endl;
}

string Electronics::calculateDelivery() const {
    return "Доставка курьером в бронекоробке. Стоимость: 500 руб.";
}

bool Electronics::processReturn() {
    cout << "Товар '" << name << "' принят на диагностику для возврата по гарантии." << endl;
    stock++;
    return true;
}