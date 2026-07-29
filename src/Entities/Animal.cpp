#include "Animal.h"
#include "../Config/GameConfig.h"
#include "../Core/Game.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
using namespace std;

Animal::Animal(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : Drawable(r_pGame, r_point, r_width, r_height)
{
	image_path = img_path;
	curr_pos = r_point;
	curr_vel.x = (rand() % 2 == 0) ? 1 : -1;
	curr_vel.y = (rand() % 2 == 0) ? 1 : -1;

}

void Animal::draw() const
{
	window* pWind = pGame->getWind();
	int x = RefPoint.x;
	int y = RefPoint.y;
	int centerX = x + width / 2;
	bool isCow = getProductType() == MILK;

	pWind->SetPen(color(60, 60, 60), 1);
	pWind->SetBrush(color(70, 70, 70));
	pWind->DrawEllipse(x + 5, y + height - 6, x + width - 3, y + height + 2, FILLED);

	if (isCow) {
		pWind->SetPen(color(62, 42, 28), 2);
		pWind->SetBrush(WHITE);
		pWind->DrawEllipse(x + 5, y + 13, x + width - 5, y + 43, FILLED);

		pWind->SetBrush(BLACK);
		pWind->DrawEllipse(x + 14, y + 18, x + 25, y + 29, FILLED);
		pWind->DrawEllipse(x + 31, y + 27, x + 43, y + 39, FILLED);

		pWind->SetBrush(WHITE);
		pWind->DrawEllipse(x + width - 19, y + 7, x + width + 5, y + 31, FILLED);
		pWind->SetBrush(LIGHTPINK);
		pWind->DrawEllipse(x + width - 12, y + 21, x + width + 5, y + 33, FILLED);

		pWind->SetBrush(BLACK);
		pWind->DrawCircle(x + width - 8, y + 16, 2, FILLED);
		pWind->DrawCircle(x + width - 1, y + 16, 2, FILLED);

		pWind->SetPen(color(120, 80, 42), 2);
		pWind->DrawLine(x + width - 14, y + 9, x + width - 19, y + 2);
		pWind->DrawLine(x + width - 1, y + 9, x + width + 4, y + 2);

		pWind->SetPen(BLACK, 3);
		pWind->DrawLine(x + 15, y + 39, x + 13, y + height - 3);
		pWind->DrawLine(x + 34, y + 39, x + 36, y + height - 3);
		pWind->SetPen(color(62, 42, 28), 2);
		pWind->DrawLine(x + 7, y + 27, x - 4, y + 17);
	}
	else {
		pWind->SetPen(color(145, 92, 10), 2);
		pWind->SetBrush(color(255, 216, 67));
		pWind->DrawEllipse(x + 8, y + 11, x + width - 6, y + height - 5, FILLED);
		pWind->SetBrush(color(255, 235, 120));
		pWind->DrawEllipse(x + width - 24, y + 4, x + width - 2, y + 25, FILLED);

		pWind->SetBrush(DARKORANGE);
		pWind->DrawTriangle(x + width - 4, y + 13, x + width + 8, y + 18, x + width - 4, y + 22, FILLED);
		pWind->SetBrush(BLACK);
		pWind->DrawCircle(x + width - 9, y + 13, 2, FILLED);

		pWind->SetPen(DARKORANGE, 2);
		pWind->DrawLine(centerX - 5, y + height - 8, centerX - 9, y + height);
		pWind->DrawLine(centerX + 7, y + height - 8, centerX + 11, y + height);
	}

	if (isSick) {
		pWind->SetPen(RED, 3);
		pWind->DrawRectangle(x - 4, y - 4, x + width + 4, y + height + 4, FRAME);
		pWind->SetBrush(RED);
		pWind->DrawCircle(x + 6, y + 4, 6, FILLED);
		pWind->SetPen(WHITE, 1);
		pWind->SetFont(10, BOLD, BY_NAME, "Arial");
		pWind->DrawString(x + 3, y - 2, "!");
	}

	pWind->SetPen(color(35, 55, 35), 1);
	pWind->SetBrush(LIGHTGOLDENRODYELLOW);
	pWind->DrawRectangle(x - 2, y - 22, x + width + 2, y - 5, FILLED);
	pWind->SetPen(BLACK, 1);
	pWind->SetFont(12, BOLD, BY_NAME, "Arial");
	if (isSick) {
		pWind->DrawString(x + 4, y - 20, "Sick " + to_string(sickTimer / config.framesPerSecond) + "s");
	}
	else {
		pWind->DrawString(x + 4, y - 20, to_string(productionCounter / config.framesPerSecond) + "/" + to_string(productionMax / config.framesPerSecond) + "s");
	}
}

void Animal::tick() {
    if (isSick) {
        sickTimer--;
        return;
    }
    
    productionCounter++;
    if (productionCounter >= productionMax) {
        produce();
        productionCounter = 0;
    }
}

void Animal::produce() {
    productsReady++;
    productCount++;
    if (productCount >= config.diseaseProductCount) {
        getSick();
    }
}

void Animal::getSick() {
    isSick = true;
    sickTimer = config.diseaseDeathTime * 20; // 20 FPS
    productCount = 0;
}

void Animal::cure() {
    isSick = false;
    sickTimer = 0;
}

bool Animal::isDead() const {
    return isSick && sickTimer <= 0;
}

bool Animal::collidesWith(point p, int radius) const {
	int centerX = RefPoint.x + width / 2;
	int centerY = RefPoint.y + height / 2;
	int dx = centerX - p.x;
	int dy = centerY - p.y;
	return (dx * dx + dy * dy) <= radius * radius;
}

ProductType Animal::getProductType() const {
	return productionMax == config.cowProductionTime * config.framesPerSecond ? MILK : EGG;
}

void Animal::setProductionSeconds(int seconds) {
	productionMax = seconds * config.framesPerSecond;
}

Chick::Chick(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : Animal(r_pGame, r_point, r_width, r_height, img_path)
{
	curr_vel.x *= 2;
	curr_vel.y *= 2;
}

void Chick::moveStep()
{
	curr_pos.x += curr_vel.x;
	curr_pos.y += curr_vel.y;

	int minY = config.toolBarHeight + config.budgetBarHeight;
	int maxX = config.windWidth - width;
	int maxY = config.windHeight - config.statusBarHeight - height;

	if (curr_pos.x <= 0 || curr_pos.x >= maxX) {
		curr_vel.x = -curr_vel.x;
	}
	if (curr_pos.y <= minY || curr_pos.y >= maxY) {
		curr_vel.y = -curr_vel.y;
	}
	setRefPoint(curr_pos);
}

Cow::Cow(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : Animal(r_pGame, r_point, r_width, r_height, img_path)
{}

void Cow::moveStep()
{
	curr_pos.x += curr_vel.x;
	curr_pos.y += curr_vel.y;

	int minY = config.toolBarHeight + config.budgetBarHeight;
	int maxX = config.windWidth - width;
	int maxY = config.windHeight - config.statusBarHeight - height;

	if (curr_pos.x <= 0 || curr_pos.x >= maxX) {
		curr_vel.x = -curr_vel.x;
	}
	if (curr_pos.y <= minY || curr_pos.y >= maxY) {
		curr_vel.y = -curr_vel.y;
	}
	setRefPoint(curr_pos);
}
