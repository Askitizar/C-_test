#pragma once
#include <vector>
#include <memory>
#include "../models/Product.h"

class ShopManager {
private:
    std::vector<std::shared_ptr<Product>> storage; 
    std::vector<std::shared_ptr<Product>> cart;  

    void initStorage();

public:
    ShopManager();
    
    void run();   
    void showMenu() const;  
    
    void addProduct();      
    void showProducts() const; 
    void addToCart();       
    void createOrder();      
};