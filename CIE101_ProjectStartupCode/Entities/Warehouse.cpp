#include "Warehouse.h"
#include "../Core/Game.h"
#include "../Config/GameConfig.h"

Warehouse::Warehouse(Game* pGame, int x, int y)
    : Drawable(pGame, {x, y}, 100, 100) {}

void Warehouse::draw() const {
    window* pWind = pGame->getWind();
    pWind->SetPen(BROWN, 3);
    pWind->SetBrush(SANDYBROWN);
    pWind->DrawRectangle(RefPoint.x, RefPoint.y + 25, RefPoint.x + width, RefPoint.y + height, FILLED);
    pWind->SetBrush(DARKRED);
    int roofX[3] = { RefPoint.x - 10, RefPoint.x + width / 2, RefPoint.x + width + 10 };
    int roofY[3] = { RefPoint.y + 30, RefPoint.y, RefPoint.y + 30 };
    pWind->DrawPolygon(roofX, roofY, 3, FILLED);
    pWind->SetPen(BLACK, 1);
    pWind->SetFont(16, BOLD, BY_NAME, "Arial");
    pWind->DrawString(RefPoint.x + 8, RefPoint.y + height - 24, "Warehouse");
}

void Warehouse::addProduct(const Product& p) {
    if (inventory.size() < capacity) {
        inventory.push_back(p);
    }
}

std::vector<Product> Warehouse::removeAllProducts(ProductType type) {
    std::vector<Product> removed;
    std::vector<Product> remaining;
    for (const auto& p : inventory) {
        if (p.type == type) {
            removed.push_back(p);
        } else {
            remaining.push_back(p);
        }
    }
    inventory = remaining;
    return removed;
}

int Warehouse::getProductCount(ProductType type) const {
    int count = 0;
    for (const auto& p : inventory) {
        if (p.type == type) {
            count++;
        }
    }
    return count;
}

int Warehouse::getTotalValue() const {
    int total = 0;
    for (const auto& p : inventory) {
        total += p.getPrice();
    }
    return total;
}

void Warehouse::clear() {
    inventory.clear();
}
