#include "managers/ShopManager.h"
#include <iostream>

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    
    ShopManager shop;
    shop.run();

    return 0;
}