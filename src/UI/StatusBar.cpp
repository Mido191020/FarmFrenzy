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
    pWind->SetPen(color(25, 38, 48), 1);
    pWind->SetBrush(color(32, 50, 62));
    pWind->DrawRectangle(0, y, config.windWidth, config.windHeight, FILLED);

    pWind->SetPen(color(229, 207, 139), 2);
    pWind->DrawLine(0, y, config.windWidth, y);

    const int cardW = 160;
    const int cardH = 34;
    const int startX = 18;
    const int gap = 10;
    string labels[4] = {
        "Timer: " + to_string(currentTimer) + "s",
        "Goal: $" + to_string(currentGoal),
        "Level: " + to_string(currentLevel),
        "Animals: " + to_string(currentAnimalCount)
    };

    for (int i = 0; i < 4; ++i) {
        int x = startX + i * (cardW + gap);
        pWind->SetPen(color(18, 31, 40), 1);
        pWind->SetBrush(color(241, 238, 211));
        pWind->DrawRectangle(x, y + 8, x + cardW, y + 8 + cardH, FILLED);
        pWind->SetPen(color(35, 55, 65), 1);
        pWind->SetFont(18, BOLD, BY_NAME, "Arial");
        pWind->DrawString(x + 14, y + 16, labels[i]);
    }

    int progressX = startX + 4 * (cardW + gap) + 5;
    int progressW = config.windWidth - progressX - 390;
    if (progressW > 80) {
        int filled = currentGoal > 0 ? (pGame->budget * progressW) / currentGoal : 0;
        if (filled > progressW) filled = progressW;
        pWind->SetPen(color(18, 31, 40), 1);
        pWind->SetBrush(color(241, 238, 211));
        pWind->DrawRectangle(progressX, y + 10, progressX + progressW, y + 38, FILLED);
        pWind->SetBrush(color(91, 194, 93));
        pWind->DrawRectangle(progressX + 3, y + 13, progressX + 3 + filled, y + 35, FILLED);
        pWind->SetPen(color(35, 55, 65), 1);
        pWind->SetFont(13, BOLD, BY_NAME, "Arial");
        pWind->DrawString(progressX + 8, y + 17, "Goal progress");
    }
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
