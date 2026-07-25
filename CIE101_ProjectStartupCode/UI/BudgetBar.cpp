#include "Budgetbar.h"
#include "../Config/GameConfig.h"
#include "../Core/Game.h"
#include <fstream>
#include <iostream>
using namespace std;


BudgetbarIcon::BudgetbarIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path, string text) : Drawable(r_pGame, r_point, r_width, r_height)
{
	image_path = img_path;
	label = text;
}

void BudgetbarIcon::draw() const
{
	window* pWind = pGame->getWind();
	ifstream img(image_path.c_str());
	if (img.good()) {
		pWind->DrawImage(image_path, RefPoint.x, RefPoint.y, width, height);
	}
	else {
		pWind->SetPen(BLACK, 2);
		pWind->SetBrush(WHITE);
		pWind->DrawRectangle(RefPoint.x, RefPoint.y, RefPoint.x + width, RefPoint.y + height, FILLED);
		pWind->SetPen(BLACK, 1);
		pWind->SetFont(14, BOLD, BY_NAME, "Arial");
		pWind->DrawString(RefPoint.x + 6, RefPoint.y + 18, label);
	}
}

ChickIcon::ChickIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : BudgetbarIcon(r_pGame, r_point, r_width, r_height, img_path, "Chick")
{}

void ChickIcon::onClick()
{
	pGame->buyChick();
}

CowIcon::CowIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : BudgetbarIcon(r_pGame, r_point, r_width, r_height, img_path, "Cow")
{}

void CowIcon::onClick()
{
	pGame->buyCow();
}

WaterIcon::WaterIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : BudgetbarIcon(r_pGame, r_point, r_width, r_height, img_path, "Water")
{}

void WaterIcon::onClick()
{
	pGame->selectWater();
}

AntidoteIcon::AntidoteIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : BudgetbarIcon(r_pGame, r_point, r_width, r_height, img_path, "Cure")
{}

void AntidoteIcon::onClick()
{
	pGame->selectAntidote();
}



Budgetbar::Budgetbar(Game* r_pGame, point r_point, int r_width, int r_height) : Drawable(r_pGame, r_point, r_width, r_height)
{
	//First prepare List of images for each icon
	//To control the order of these images in the menu, reoder them in enum ICONS above	
	iconsImages[ICON_CHICK] = "images\\chick.jpg";
	iconsImages[ICON_COW] = "images\\cow.jpg";
	iconsImages[ICON_WATER] = "";
	iconsImages[ICON_ANTIDOTE] = "";

	point p;
	p.x = 0;
	p.y = config.toolBarHeight;

	iconsList = new BudgetbarIcon * [ANIMAL_COUNT];

	//For each icon in the tool bar create an object 
	iconsList[ICON_CHICK] = new ChickIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_CHICK]);
	p.x += config.iconWidth;
	iconsList[ICON_COW] = new CowIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_COW]);
	p.x += config.iconWidth;
	iconsList[ICON_WATER] = new WaterIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_WATER]);
	p.x += config.iconWidth;
	iconsList[ICON_ANTIDOTE] = new AntidoteIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_ANTIDOTE]);
}

Budgetbar::~Budgetbar()
{
	for (int i = 0; i < ANIMAL_COUNT; i++)
		delete iconsList[i];
	delete[] iconsList;
}

void Budgetbar::draw() const
{
	for (int i = 0; i < ANIMAL_COUNT; i++)
		iconsList[i]->draw();
	window* pWind = pGame->getWind();
	pWind->SetPen(BLACK, 3);
	pWind->SetPen(BLACK, 1);
	pWind->SetFont(18, BOLD, BY_NAME, "Arial");
	pWind->DrawString(config.windWidth - 260, config.toolBarHeight + 16, "Budget: $" + to_string(pGame->budget));
	pWind->DrawString(ANIMAL_COUNT * config.iconWidth + 25, config.toolBarHeight + 16, "Chick $100  Cow $500  Water $100  Cure $500");
	pWind->SetPen(BLACK, 3);
	pWind->DrawLine(0, config.toolBarHeight + config.budgetBarHeight, pWind->GetWidth(), config.toolBarHeight + config.budgetBarHeight);
}

bool Budgetbar::handleClick(int x, int y)
{
	if (x >= ANIMAL_COUNT * config.iconWidth)	//click outside toolbar boundaries
		return false;


	//Check whick icon was clicked
	//==> This assumes that menu icons are lined up horizontally <==
	//Divide x co-ord of the point clicked by the icon width (int division)
	//if division result is 0 ==> first icon is clicked, if 1 ==> 2nd icon and so on

	int clickedIconIndex = (x / config.iconWidth);
	iconsList[clickedIconIndex]->onClick();	//execute onClick action of clicled icon

	//if (clickedIconIndex == ICON_EXIT) return true;

	return false;

}
