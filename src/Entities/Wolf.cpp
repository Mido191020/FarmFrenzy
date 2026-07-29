#include "Wolf.h"
#include "../Config/GameConfig.h"
#include "../Core/Game.h"
#include <cstdlib>
#include <string>

using namespace std;

Wolf::Wolf(Game* pGame, int x, int y, float speed)
    : Drawable(pGame, {x, y}, 60, 60), speedMultiplier(speed) {
    curr_pos = {x, y};
    int velocity = (int)(2 * speedMultiplier);
    if (velocity < 1) velocity = 1;
    curr_vel.x = (rand() % 2 == 0) ? velocity : -velocity;
    curr_vel.y = (rand() % 2 == 0) ? velocity : -velocity;
}

void Wolf::draw() const {
    window* pWind = pGame->getWind();
    int x = RefPoint.x;
    int y = RefPoint.y;

    pWind->SetPen(color(55, 55, 55), 1);
    pWind->SetBrush(color(70, 70, 70));
    pWind->DrawEllipse(x + 4, y + height - 5, x + width - 3, y + height + 3, FILLED);

    pWind->SetPen(BLACK, 2);
    pWind->SetBrush(DARKGRAY);
    pWind->DrawEllipse(x + 5, y + 20, x + width - 5, y + height - 4, FILLED);

    pWind->SetBrush(GRAY);
    pWind->DrawEllipse(x + 18, y + 10, x + 52, y + 43, FILLED);
    pWind->SetBrush(DARKGRAY);
    pWind->DrawTriangle(x + 16, y + 18, x + 24, y, x + 32, y + 18, FILLED);
    pWind->DrawTriangle(x + 38, y + 18, x + 46, y, x + 54, y + 18, FILLED);

    pWind->SetBrush(RED);
    pWind->DrawCircle(x + 29, y + 26, 3, FILLED);
    pWind->DrawCircle(x + 42, y + 26, 3, FILLED);
    pWind->SetBrush(WHITE);
    pWind->DrawTriangle(x + 32, y + 35, x + 36, y + 43, x + 40, y + 35, FILLED);

    pWind->SetPen(RED, 1);
    pWind->SetBrush(LIGHTGOLDENRODYELLOW);
    pWind->DrawRectangle(x + 7, y - 16, x + 54, y - 2, FILLED);
    pWind->SetPen(RED, 2);
    for (int i = 0; i < health; ++i) {
        int hx = x + 11 + i * 8;
        pWind->DrawLine(hx, y - 12, hx + 3, y - 6);
        pWind->DrawLine(hx + 6, y - 12, hx + 3, y - 6);
    }
}

void Wolf::moveStep() {
    curr_pos.x += (int)curr_vel.x;
    curr_pos.y += (int)curr_vel.y;
    
    // Boundary check
    if (curr_pos.x <= 0 || curr_pos.x >= config.windWidth - width) {
        curr_vel.x = -curr_vel.x;
    }
    if (curr_pos.y <= config.toolBarHeight + config.budgetBarHeight || 
        curr_pos.y >= config.windHeight - config.statusBarHeight - height) {
        curr_vel.y = -curr_vel.y;
    }
    RefPoint = curr_pos;
}

void Wolf::takeDamage() {
    health--;
}

bool Wolf::isDead() const {
    return health <= 0;
}

bool Wolf::collidesWith(point p, int radius) {
    int centerX = curr_pos.x + width / 2;
    int centerY = curr_pos.y + height / 2;
    int dx = centerX - p.x;
    int dy = centerY - p.y;
    return (dx*dx + dy*dy) <= (40 + radius) * (40 + radius);
}
