#include "StatusBar.h"
#include "../Config/GameConfig.h"
#include "../Core/Game.h"
#include <string>

using namespace std;

StatusBar::StatusBar(Game* pGame)
    : Drawable(pGame, {0, config.windHeight - config.statusBarHeight}, config.windWidth, config.statusBarHeight) {
}

StatusBar::~StatusBar() {
}

void StatusBar::draw() const {
    window* pWind = pGame->getWind();
    int y = config.windHeight - config.statusBarHeight;
    pWind->SetPen(config.statusBarColor, 1);
    pWind->SetBrush(config.statusBarColor);
    pWind->DrawRectangle(0, y, config.windWidth, config.windHeight, FILLED);

    pWind->SetPen(WHITE, 1);
    pWind->SetFont(20, BOLD, BY_NAME, "Arial");
    pWind->DrawString(15, y + 15, "Timer: " + to_string(currentTimer));
    pWind->DrawString(210, y + 15, "Goal: $" + to_string(currentGoal));
    pWind->DrawString(430, y + 15, "Level: " + to_string(currentLevel));
    pWind->DrawString(610, y + 15, "Animals: " + to_string(currentAnimalCount));
}

void StatusBar::updateTimer(int seconds) {
    currentTimer = seconds;
}

void StatusBar::updateLevel(int level) {
    currentLevel = level;
}

void StatusBar::updateGoal(int goal) {
    currentGoal = goal;
}

void StatusBar::updateAnimalCount(int count) {
    currentAnimalCount = count;
}
