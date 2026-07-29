#pragma once
#include <string>
using namespace std;

enum ProductType { MILK, EGG };

struct Product {
    ProductType type;
    int value;      // sell price
    
    Product(ProductType t = MILK, int price = 50) : type(t), value(price) {}
    
    int getPrice() const { return value; }
    string getName() const { return type == MILK ? "Milk" : "Egg"; }
};
