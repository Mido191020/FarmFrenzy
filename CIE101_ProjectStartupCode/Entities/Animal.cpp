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
	//draw image of this object
	window* pWind = pGame->getWind();
	pWind->DrawImage(image_path, RefPoint.x, RefPoint.y, width, height);
	
	if (isSick) {
		pWind->SetPen(RED, 3);
		pWind->DrawRectangle(RefPoint.x, RefPoint.y, RefPoint.x + width, RefPoint.y + height, FRAME);
	}

	pWind->SetPen(BLACK, 1);
	pWind->SetFont(16, BOLD, BY_NAME, "Arial");
	pWind->DrawString(RefPoint.x, RefPoint.y - 18, to_string(productionCounter / config.framesPerSecond) + "/" + to_string(productionMax / config.framesPerSecond));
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
{}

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
