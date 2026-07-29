#include "Warehouse.h"
#include "../Core/Game.h"
#include "../Config/GameConfig.h"
#include <string>

Warehouse::Warehouse(Game* pGame, int x, int y)
    : Drawable(pGame, {x, y}, 100, 100) {}

void Warehouse::draw() const {
    window* pWind = pGame->getWind();
    pWind->SetPen(color(70, 70, 70), 1);
    pWind->SetBrush(color(70, 70, 70));
    pWind->DrawRectangle(RefPoint.x + 6, RefPoint.y + 38, RefPoint.x + width + 8, RefPoint.y + height + 4, FILLED);

    pWind->SetPen(BROWN, 3);
    pWind->SetBrush(color(222, 164, 92));
    pWind->DrawRectangle(RefPoint.x, RefPoint.y + 30, RefPoint.x + width, RefPoint.y + height, FILLED);

    pWind->SetBrush(DARKRED);
    int roofX[3] = { RefPoint.x - 10, RefPoint.x + width / 2, RefPoint.x + width + 10 };
    int roofY[3] = { RefPoint.y + 30, RefPoint.y, RefPoint.y + 30 };
    pWind->DrawPolygon(roofX, roofY, 3, FILLED);

    pWind->SetPen(color(126, 75, 34), 2);
    for (int x = RefPoint.x + 12; x < RefPoint.x + width; x += 22) {
        pWind->DrawLine(x, RefPoint.y + 34, x, RefPoint.y + height);
    }

    pWind->SetPen(BLACK, 2);
    pWind->SetBrush(color(125, 74, 37));
    pWind->DrawRectangle(RefPoint.x + 34, RefPoint.y + 58, RefPoint.x + 66, RefPoint.y + height, FILLED);
    pWind->DrawLine(RefPoint.x + 50, RefPoint.y + 58, RefPoint.x + 50, RefPoint.y + height);

    pWind->SetPen(BLACK, 1);
    pWind->SetBrush(LIGHTGOLDENRODYELLOW);
    pWind->DrawRectangle(RefPoint.x + 7, RefPoint.y + 34, RefPoint.x + width - 7, RefPoint.y + 53, FILLED);
    pWind->SetFont(12, BOLD, BY_NAME, "Arial");
    pWind->DrawString(RefPoint.x + 15, RefPoint.y + 36, "WAREHOUSE");

    pWind->SetPen(color(65, 42, 28), 1);
    pWind->SetBrush(LIGHTGOLDENRODYELLOW);
    pWind->DrawRectangle(RefPoint.x - 2, RefPoint.y + height + 3, RefPoint.x + width + 2, RefPoint.y + height + 22, FILLED);
    pWind->SetPen(BLACK, 1);
    pWind->SetFont(11, BOLD, BY_NAME, "Arial");
    pWind->DrawString(RefPoint.x + 8, RefPoint.y + height + 5, "Milk " + std::to_string(getProductCount(MILK)) + "  Egg " + std::to_string(getProductCount(EGG)));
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
