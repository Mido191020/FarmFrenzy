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

    // Add a sleek top border to the status bar
    pWind->SetPen(color(200, 200, 200), 2);
    pWind->DrawLine(0, y, config.windWidth, y);

    pWind->SetPen(WHITE, 1);
    pWind->SetFont(22, BOLD, BY_NAME, "Verdana");
    pWind->DrawString(20, y + 15, "Timer: " + to_string(currentTimer));
    pWind->DrawString(220, y + 15, "Goal: $" + to_string(currentGoal));
    pWind->DrawString(440, y + 15, "Level: " + to_string(currentLevel));
    pWind->DrawString(620, y + 15, "Animals: " + to_string(currentAnimalCount));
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
