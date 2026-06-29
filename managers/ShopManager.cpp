#include "ShopManager.h"
#include "../models/Food.h"
#include "../models/Electronics.h"
#include "../models/Clothing.h"
#include "../models/Misc.h"
#include <iostream>

using namespace std;

ShopManager::ShopManager() {
    initStorage();
}


void ShopManager::initStorage() {
    storage.push_back(make_shared<Food>(1, "Паста", 120.0, 50, "12.12.2026"));
    storage.push_back(make_shared<Food>(2, "Яблоки", 180.0, 100, "20.07.2026"));
    storage.push_back(make_shared<Food>(3, "Кальмары", 450.0, 15, "01.09.2026"));

    storage.push_back(make_shared<Electronics>(4, "Телефон", 45000.0, 10, 12));
    storage.push_back(make_shared<Electronics>(5, "Ноутбук", 75000.0, 5, 24));
    storage.push_back(make_shared<Electronics>(6, "Компьютер", 120000.0, 3, 36));

    storage.push_back(make_shared<Clothing>(7, "Мантия", 3500.0, 7, "L"));
    storage.push_back(make_shared<Clothing>(8, "Шорты", 1500.0, 25, "M"));
    storage.push_back(make_shared<Clothing>(9, "Носки", 300.0, 200, "XL"));

    storage.push_back(make_shared<Misc>(10, "Банка с червями", 250.0, 13, "Обычная"));
    storage.push_back(make_shared<Misc>(11, "Библия Пастафарианства", 999.0, 1, "Священная"));
    storage.push_back(make_shared<Misc>(12, "Поющая рыба", 1999.0, 4, "Редкая"));
}

void ShopManager::showMenu() const {
    cout << "\n================= МЕНЮ МАГАЗИНА =================" << endl;
    cout << "1. Add product (Добавить товар на склад)" << endl;
    cout << "2. Show products (Показать товары на складе)" << endl;
    cout << "3. Add to cart (Добавить товар в корзину)" << endl;
    cout << "4. Create order (Оформить и оплатить заказ)" << endl;
    cout << "5. Exit (Выход)" << endl;
    cout << "=================================================" << endl;
    cout << "Выберите действие: ";
}

void ShopManager::run() {
    int choice = 0;
    while (true) {
        showMenu();
        if (!(cin >> choice)) {
            cout << "Ошибка ввода! Введите число." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 5) {
            cout << "Спасибо за покупки в нашем магазине! Выход..." << endl;
            break;
        }

        switch (choice) {
            case 1: addProduct(); break;
            case 2: showProducts(); break;
            case 3: addToCart(); break;
            case 4: createOrder(); break;
            default: cout << "Неверный пункт меню!" << endl; break;
        }
    }
}

void ShopManager::addProduct() {
    int category, id, stock;
    string name;
    double price;

    cout << "\nВыберите категорию для добавления:\n1. Еда\n2. Техника\n3. Одежда\n4. Разное\nВыбор: ";
    cin >> category;
    
    cout << "Введите ID товара: "; cin >> id;
    cout << "Введите название: "; cin.ignore(); getline(cin, name);
    cout << "Введите цену: "; cin >> price;
    cout << "Введите количество: "; cin >> stock;

    if (category == 1) {
        string expDate;
        cout << "Введите срок годности (ДД.ММ.ГГГГ): "; cin >> expDate;
        storage.push_back(make_shared<Food>(id, name, price, stock, expDate));
    } 
    else if (category == 2) {
        int warranty;
        cout << "Введите гарантию (в месяцах): "; cin >> warranty;
        storage.push_back(make_shared<Electronics>(id, name, price, stock, warranty));
    } 
    else if (category == 3) {
        string size;
        cout << "Введите размер (S/M/L/XL): "; cin >> size;
        storage.push_back(make_shared<Clothing>(id, name, price, stock, size));
    } 
    else if (category == 4) {
        string rarity;
        cout << "Введите редкость предмета: "; cin >> rarity;
        storage.push_back(make_shared<Misc>(id, name, price, stock, rarity));
    } 
    else {
        cout << "Неверная категория!" << endl;
        return;
    }
    cout << "Товар успешно добавлен на склад!" << endl;
}

void ShopManager::showProducts() const {
    cout << "\n--- ТОВАРЫ НА СКЛАДЕ ---" << endl;
    for (const auto& product : storage) {
        product->showInfo();
    }
}

void ShopManager::addToCart() {
    int searchId;
    cout << "\nВведите ID товара, который хотите добавить в корзину: ";
    cin >> searchId;

    for (const auto& product : storage) {
        if (product->getId() == searchId) {
            if (product->getStock() > 0) {
                auto sellable = dynamic_pointer_cast<ISellable>(product);
                if (sellable && sellable->sell(1)) {
                    cart.push_back(product);
                    cout << "Товар '" << product->getName() << "' добавлен в корзину!" << endl;
                } else {
                    cout << "Ошибка при списании товара со склада!" << endl;
                }
            } else {
                cout << "Извините, товар закончился на складе!" << endl;
            }
            return;
        }
    }
    cout << "Товар с таким ID не найден!" << endl;
}

void ShopManager::createOrder() {
    if (cart.empty()) {
        cout << "\nВаша корзина пуста! Добавьте товары перед оформлением заказа." << endl;
        return;
    }

    double totalSum = 0;
    cout << "\n--- ОФОРМЛЕНИЕ ЗАКАЗА ---" << endl;
    cout << "Содержимое корзины:" << endl;
    
    for (const auto& product : cart) {
        cout << " - " << product->getName() << " | " << product->getPrice() << " руб." << endl;
        totalSum += product->getPrice();
    }
    cout << "Итого к оплате: " << totalSum << " руб." << endl;
    cout << "-------------------------" << endl;

    for (const auto& product : cart) {
        auto payable = dynamic_pointer_cast<IPayable>(product);
        if (payable) {
            payable->processPayment();
        }

        auto deliverable = dynamic_pointer_cast<IDeliverable>(product);
        if (deliverable) {
            cout << " >> Информация о доставке: " << deliverable->calculateDelivery() << endl;
        } else {
            cout << " >> Товар '" << product->getName() << "' забирается самовывозом." << endl;
        }
    }

    cart.clear(); 
    cout << "\nЗаказ успешно оформлен и оплачен! Корзина очищена." << endl;
}