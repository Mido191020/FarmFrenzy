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

    pWind->SetPen(GREEN, 2);
    pWind->SetBrush(LIGHTGREEN);
    pWind->DrawCircle(centerX, centerY, width / 2, FILLED);
    pWind->SetPen(BLACK, 1);
    pWind->SetFont(18, BOLD, BY_NAME, "Arial");
    pWind->DrawString(centerX - 10, centerY - 10, to_string(foodCounter));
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
