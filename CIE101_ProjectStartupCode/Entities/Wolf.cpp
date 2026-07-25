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
    pWind->SetPen(BLACK, 2);
    pWind->SetBrush(GRAY);
    pWind->DrawEllipse(RefPoint.x, RefPoint.y + 12, RefPoint.x + width, RefPoint.y + height, FILLED);
    pWind->SetBrush(DARKGRAY);
    pWind->DrawTriangle(RefPoint.x + 6, RefPoint.y + 18, RefPoint.x + 18, RefPoint.y, RefPoint.x + 30, RefPoint.y + 18, FILLED);
    pWind->DrawTriangle(RefPoint.x + 30, RefPoint.y + 18, RefPoint.x + 42, RefPoint.y, RefPoint.x + 54, RefPoint.y + 18, FILLED);
    pWind->SetBrush(RED);
    pWind->DrawCircle(RefPoint.x + 20, RefPoint.y + 32, 3, FILLED);
    pWind->DrawCircle(RefPoint.x + 40, RefPoint.y + 32, 3, FILLED);
    pWind->SetPen(BLACK, 1);
    pWind->SetFont(14, BOLD, BY_NAME, "Arial");
    pWind->DrawString(RefPoint.x + 18, RefPoint.y + height + 2, to_string(health));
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
    int dx = curr_pos.x - p.x;
    int dy = curr_pos.y - p.y;
    return (dx*dx + dy*dy) <= (40 + radius) * (40 + radius);
}
