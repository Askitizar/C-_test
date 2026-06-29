#include "Misc.h"
#include <iostream>

using namespace std;

Misc::Misc(int id, string name, double price, int stock, string rarity)
    : Product(id, name, price, stock), rarity(rarity) {}

void Misc::showInfo() const {
    cout << "[Разное] ID: " << id << " | Название: " << name 
         << " | Цена: " << price << " руб. | На складе: " << stock 
         << " шт. | Редкость: " << rarity << endl;
}

string Misc::getType() const { return "Misc"; }

bool Misc::sell(int quantity) {
    if (stock >= quantity) { stock -= quantity; return true; }
    return false;
}

void Misc::processPayment() const {
    cout << "Оплата артефакта '" << name << "'. Вы чувствуете, как мир вокруг слегка изменился..." << endl;
}

string Misc::calculateDelivery() const {
    if (name == "Поющая рыба") {
        return "Доставка курьером-музыкантом. Он вручит её, напевая мотив.";
    } else if (name == "Библия Пастафарианства") {
        return "Доставка осуществляется невидимым Летающим Макаронным Монстром (прямо в почтовый ящик).";
    }
    return "Доставка почтой в коробке с неопознанными знаками. Риск потери: присутствует.";
}