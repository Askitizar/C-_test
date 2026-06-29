#include "Product.h"
using namespace std;
Product::Product(int id, string name, double price, int stock)
    : id(id), name(name), price(price), stock(stock) {}

int Product::getId() const { return id; }
string Product::getName() const { return name; }
double Product::getPrice() const { return price; }
int Product::getStock() const { return stock; }
void Product::setStock(int newStock) { stock = newStock; }