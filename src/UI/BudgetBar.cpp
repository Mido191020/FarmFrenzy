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
	bool selected = (label == "Water" && pGame->isWaterModeSelected()) ||
		(label == "Cure" && pGame->isAntidoteModeSelected());
	int price = 0;
	if (label == "Chick") price = config.chickCost;
	else if (label == "Cow") price = config.cowCost;
	else if (label == "Water") price = config.waterCost;
	else if (label == "Cure") price = config.antidoteCost;
	else if (label == "Hay") price = config.hayBundleCost;
	else price = config.guardCallCost;
	bool locked = (label == "Hay" && pGame->getLevel() < 2) ||
		(label == "Guard" && pGame->getLevel() < 3);
	bool affordable = !locked && pGame->budget >= price;
	color itemBg = selected ? color(255, 247, 157) : color(248, 238, 206);
	if (!affordable) itemBg = color(205, 205, 190);
	color itemBorder = selected ? ORANGE : color(117, 86, 45);

	pWind->SetPen(itemBorder, selected ? 4 : 2);
	pWind->SetBrush(itemBg);
	pWind->DrawRectangle(RefPoint.x + 4, RefPoint.y + 4, RefPoint.x + width - 4, RefPoint.y + height - 4, FILLED);

	if (label == "Chick") {
		int cx = RefPoint.x + width / 2;
		int cy = RefPoint.y + 22;
		pWind->SetPen(color(145, 92, 10), 2);
		pWind->SetBrush(color(255, 216, 67));
		pWind->DrawEllipse(cx - 17, cy - 10, cx + 11, cy + 13, FILLED);
		pWind->SetBrush(color(255, 235, 120));
		pWind->DrawEllipse(cx + 3, cy - 17, cx + 20, cy, FILLED);
		pWind->SetBrush(DARKORANGE);
		pWind->DrawTriangle(cx + 17, cy - 9, cx + 26, cy - 5, cx + 17, cy, FILLED);
		pWind->SetBrush(BLACK);
		pWind->DrawCircle(cx + 12, cy - 10, 2, FILLED);
	}
	else if (label == "Cow") {
		int cx = RefPoint.x + width / 2;
		int cy = RefPoint.y + 23;
		pWind->SetPen(color(62, 42, 28), 2);
		pWind->SetBrush(WHITE);
		pWind->DrawEllipse(cx - 20, cy - 10, cx + 15, cy + 12, FILLED);
		pWind->SetBrush(BLACK);
		pWind->DrawEllipse(cx - 12, cy - 7, cx - 3, cy + 2, FILLED);
		pWind->SetBrush(WHITE);
		pWind->DrawEllipse(cx + 8, cy - 14, cx + 28, cy + 6, FILLED);
		pWind->SetBrush(LIGHTPINK);
		pWind->DrawEllipse(cx + 14, cy + 3, cx + 28, cy + 13, FILLED);
		pWind->SetBrush(BLACK);
		pWind->DrawCircle(cx + 16, cy - 6, 2, FILLED);
	}
	else {
		int cx = RefPoint.x + width / 2;
		int cy = RefPoint.y + 20;
		if (label == "Water") {
			pWind->SetPen(color(38, 111, 180), 2);
			pWind->SetBrush(color(84, 165, 218));
			pWind->DrawEllipse(cx - 15, cy - 13, cx + 15, cy + 16, FILLED);
			pWind->SetPen(LIGHTBLUE, 2);
			pWind->DrawArc(cx - 8, cy - 9, cx + 11, cy + 7, 30, 150);
			pWind->SetPen(color(93, 64, 36), 3);
			pWind->DrawLine(cx + 13, cy - 10, cx + 24, cy - 20);
			pWind->DrawLine(cx + 22, cy - 20, cx + 29, cy - 14);
		}
		else if (label == "Cure") {
			pWind->SetPen(color(142, 32, 42), 2);
			pWind->SetBrush(WHITE);
			pWind->DrawEllipse(cx - 15, cy - 13, cx + 15, cy + 16, FILLED);
			pWind->SetPen(RED, 4);
			pWind->DrawLine(cx, cy - 8, cx, cy + 10);
			pWind->DrawLine(cx - 9, cy + 1, cx + 9, cy + 1);
			pWind->SetPen(color(45, 110, 54), 2);
			pWind->DrawLine(cx + 11, cy + 10, cx + 22, cy + 20);
		}
		else if (label == "Hay") {
			pWind->SetPen(color(139, 92, 26), 2);
			pWind->SetBrush(color(234, 188, 65));
			pWind->DrawRectangle(cx - 18, cy - 10, cx + 18, cy + 13, FILLED);
			pWind->SetPen(color(170, 112, 31), 2);
			pWind->DrawLine(cx - 15, cy - 2, cx + 15, cy - 2);
			pWind->DrawLine(cx - 8, cy - 10, cx - 8, cy + 13);
			pWind->DrawLine(cx + 8, cy - 10, cx + 8, cy + 13);
		}
		else {
			pWind->SetPen(color(41, 72, 95), 2);
			pWind->SetBrush(color(190, 210, 220));
			pWind->DrawEllipse(cx - 16, cy - 13, cx + 16, cy + 15, FILLED);
			pWind->SetPen(DARKBLUE, 3);
			pWind->DrawLine(cx - 9, cy + 5, cx, cy - 8);
			pWind->DrawLine(cx, cy - 8, cx + 12, cy + 9);
			pWind->SetPen(BLACK, 2);
			pWind->DrawLine(cx - 14, cy + 14, cx + 14, cy + 14);
		}
	}

	pWind->SetPen(BLACK, 1);
	pWind->SetFont(11, BOLD, BY_NAME, "Arial");
	pWind->DrawString(RefPoint.x + 8, RefPoint.y + height - 15, label);
	pWind->SetPen(affordable ? color(32, 97, 39) : RED, 1);
	pWind->SetFont(10, BOLD, BY_NAME, "Arial");
	pWind->DrawString(RefPoint.x + width - 33, RefPoint.y + height - 15, locked ? "LOCK" : "$" + to_string(price));

	if (!affordable) {
		pWind->SetPen(RED, 3);
		pWind->DrawLine(RefPoint.x + 9, RefPoint.y + 8, RefPoint.x + width - 9, RefPoint.y + height - 9);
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

HayIcon::HayIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : BudgetbarIcon(r_pGame, r_point, r_width, r_height, img_path, "Hay")
{}

void HayIcon::onClick()
{
	pGame->buyHayBundle();
}

GuardIcon::GuardIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : BudgetbarIcon(r_pGame, r_point, r_width, r_height, img_path, "Guard")
{}

void GuardIcon::onClick()
{
	pGame->callGuard();
}



Budgetbar::Budgetbar(Game* r_pGame, point r_point, int r_width, int r_height) : Drawable(r_pGame, r_point, r_width, r_height)
{
	//First prepare List of images for each icon
	//To control the order of these images in the menu, reoder them in enum ICONS above	
	iconsImages[ICON_CHICK] = "images\\chick.jpg";
	iconsImages[ICON_COW] = "images\\cow.jpg";
	iconsImages[ICON_WATER] = "";
	iconsImages[ICON_ANTIDOTE] = "";
	iconsImages[ICON_HAY] = "";
	iconsImages[ICON_GUARD] = "";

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
	p.x += config.iconWidth;
	iconsList[ICON_HAY] = new HayIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_HAY]);
	p.x += config.iconWidth;
	iconsList[ICON_GUARD] = new GuardIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_GUARD]);
}

Budgetbar::~Budgetbar()
{
	for (int i = 0; i < ANIMAL_COUNT; i++)
		delete iconsList[i];
	delete[] iconsList;
}

void Budgetbar::draw() const
{
	window* pWind = pGame->getWind();
	pWind->SetPen(color(112, 83, 43), 1);
	pWind->SetBrush(color(235, 211, 158));
	pWind->DrawRectangle(0, config.toolBarHeight, config.windWidth, config.toolBarHeight + config.budgetBarHeight, FILLED);

	for (int i = 0; i < ANIMAL_COUNT; i++)
		iconsList[i]->draw();

	pWind->SetPen(color(69, 52, 28), 1);
	pWind->SetBrush(LIGHTGOLDENRODYELLOW);
	pWind->DrawRectangle(ANIMAL_COUNT * config.iconWidth + 20, config.toolBarHeight + 8, ANIMAL_COUNT * config.iconWidth + 435, config.toolBarHeight + 42, FILLED);
	pWind->SetFont(16, BOLD, BY_NAME, "Arial");
	pWind->DrawString(ANIMAL_COUNT * config.iconWidth + 32, config.toolBarHeight + 16, "Shop: animals, grass, cure, hay, guard");

	pWind->SetPen(color(34, 86, 45), 2);
	pWind->SetBrush(color(210, 246, 215));
	pWind->DrawRectangle(config.windWidth - 255, config.toolBarHeight + 8, config.windWidth - 25, config.toolBarHeight + 42, FILLED);
	pWind->SetPen(color(20, 80, 35), 1);
	pWind->SetFont(20, BOLD, BY_NAME, "Arial");
	pWind->DrawString(config.windWidth - 235, config.toolBarHeight + 14, "Budget: $" + to_string(pGame->budget));

	pWind->SetPen(color(89, 56, 27), 3);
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
