#pragma once
#include "../Core/Drawable.h"
#include "Product.h"
#include <vector>

class Warehouse : public Drawable {
private:
    std::vector<Product> inventory;
    int capacity = 999;
    
public:
    Warehouse(Game* pGame, int x, int y);
    
    virtual void draw() const override;
    
    void addProduct(const Product& p);
    std::vector<Product> removeAllProducts(ProductType type);
    int getProductCount(ProductType type) const;
    int getTotalValue() const;
    void clear();
};
