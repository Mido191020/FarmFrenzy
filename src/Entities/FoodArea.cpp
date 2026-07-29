#include "FoodArea.h"
#include "../Core/Game.h"
#include "../Config/GameConfig.h"
#include <string>

using namespace std;

FoodArea::FoodArea(Game* pGame, int x, int y)
    : Drawable(pGame, {x - config.foodRadius, y - config.foodRadius}, config.foodRadius * 2, config.foodRadius * 2) {
    foodCounter = config.foodInitialCounter;
    decayInterval = config.foodDecayRate;
}

void FoodArea::draw() const {
    window* pWind = pGame->getWind();
    int centerX = RefPoint.x + width / 2;
    int centerY = RefPoint.y + height / 2;
    int radius = width / 2;

    pWind->SetPen(color(65, 65, 65), 1);
    pWind->SetBrush(color(75, 75, 75));
    pWind->DrawEllipse(centerX - radius + 12, centerY + radius - 18, centerX + radius - 12, centerY + radius - 4, FILLED);

    pWind->SetPen(color(39, 128, 45), 2);
    pWind->SetBrush(color(86, 190, 78));
    pWind->DrawCircle(centerX, centerY, radius, FILLED);

    pWind->SetPen(color(21, 112, 38), 2);
    for (int i = -radius + 12; i <= radius - 12; i += 13) {
        pWind->DrawLine(centerX + i, centerY + 12, centerX + i + 8, centerY - radius + 12);
        pWind->DrawLine(centerX + i, centerY + 18, centerX + i - 7, centerY - radius + 22);
    }

    pWind->SetPen(color(35, 82, 35), 1);
    pWind->SetBrush(WHITE);
    pWind->DrawRectangle(centerX - 18, centerY - 12, centerX + 18, centerY + 10, FILLED);
    pWind->SetPen(BLACK, 1);
    pWind->SetFont(16, BOLD, BY_NAME, "Arial");
    pWind->DrawString(centerX - 10, centerY - 9, to_string(foodCounter));
}

void FoodArea::tick() {
    decayFrames++;
    if (decayFrames >= decayInterval) {
        foodCounter--;
        decayFrames = 0;
    }
}

void FoodArea::consumeFood(int amount) {
    foodCounter -= amount;
    if (foodCounter < 0) foodCounter = 0;
}
