#include "Toolbar.h"
#include "../Config/GameConfig.h"
#include "../Core/Game.h"
#include <fstream>

ToolbarIcon::ToolbarIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path, string text) : Drawable(r_pGame, r_point, r_width, r_height)
{
	image_path = img_path;
	label = text;
}

void ToolbarIcon::draw() const
{
	window* pWind = pGame->getWind();
	color buttonBg(104, 72, 43);
	color buttonLight(171, 119, 66);
	color buttonBorder(61, 40, 24);
	int cx = RefPoint.x + width / 2;
	int cy = RefPoint.y + 22;

	pWind->SetPen(buttonBorder, 2);
	pWind->SetBrush(buttonBg);
	pWind->DrawRectangle(RefPoint.x + 3, RefPoint.y + 4, RefPoint.x + width - 3, RefPoint.y + height - 5, FILLED);
	pWind->SetPen(buttonLight, 1);
	pWind->DrawLine(RefPoint.x + 7, RefPoint.y + 8, RefPoint.x + width - 8, RefPoint.y + 8);

	pWind->SetPen(WHITE, 2);
	pWind->SetBrush(color(230, 218, 176));
	pWind->DrawCircle(cx, cy, 15, FILLED);
	pWind->SetPen(color(39, 65, 83), 3);

	if (label == "Restart") {
		pWind->DrawArc(cx - 11, cy - 11, cx + 11, cy + 11, 35, 310);
		pWind->DrawTriangle(cx - 11, cy - 7, cx - 4, cy - 7, cx - 9, cy - 14, FILLED);
	}
	else if (label == "Pause") {
		pWind->DrawLine(cx - 5, cy - 8, cx - 5, cy + 8);
		pWind->DrawLine(cx + 5, cy - 8, cx + 5, cy + 8);
	}
	else if (label == "Resume") {
		pWind->SetBrush(color(39, 65, 83));
		pWind->DrawTriangle(cx - 5, cy - 9, cx - 5, cy + 9, cx + 9, cy, FILLED);
	}
	else if (label == "Save") {
		pWind->DrawRectangle(cx - 9, cy - 9, cx + 9, cy + 9, FRAME);
		pWind->DrawLine(cx - 5, cy + 4, cx + 5, cy + 4);
		pWind->DrawRectangle(cx - 5, cy - 8, cx + 6, cy - 3, FRAME);
	}
	else if (label == "Load") {
		pWind->DrawLine(cx, cy - 10, cx, cy + 6);
		pWind->SetBrush(color(39, 65, 83));
		pWind->DrawTriangle(cx - 8, cy + 2, cx + 8, cy + 2, cx, cy + 11, FILLED);
	}
	else {
		pWind->SetPen(DARKRED, 3);
		pWind->DrawLine(cx - 8, cy - 8, cx + 8, cy + 8);
		pWind->DrawLine(cx + 8, cy - 8, cx - 8, cy + 8);
	}

	pWind->SetPen(WHITE, 1);
	pWind->SetFont(11, BOLD, BY_NAME, "Arial");
	pWind->DrawString(RefPoint.x + 8, RefPoint.y + height - 16, label);
}

RestartIcon::RestartIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : ToolbarIcon(r_pGame, r_point, r_width, r_height, img_path, "Restart")
{}

void RestartIcon::onClick()
{
	pGame->restart();
}

PauseIcon::PauseIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : ToolbarIcon(r_pGame, r_point, r_width, r_height, img_path, "Pause")
{}

void PauseIcon::onClick()
{
	pGame->pause();
}

ResumeIcon::ResumeIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : ToolbarIcon(r_pGame, r_point, r_width, r_height, img_path, "Resume")
{}

void ResumeIcon::onClick()
{
	pGame->resume();
}

SaveIcon::SaveIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : ToolbarIcon(r_pGame, r_point, r_width, r_height, img_path, "Save")
{}

void SaveIcon::onClick()
{
	pGame->saveGame("farm_save.txt");
}

LoadGameIcon::LoadGameIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : ToolbarIcon(r_pGame, r_point, r_width, r_height, img_path, "Load")
{}

void LoadGameIcon::onClick()
{
	pGame->loadGame("farm_save.txt");
}

ExitIcon::ExitIcon(Game* r_pGame, point r_point, int r_width, int r_height, string img_path) : ToolbarIcon(r_pGame, r_point, r_width, r_height, img_path, "Exit")
{}

void ExitIcon::onClick()
{
	//TO DO: add code for cleanup and game exit here
}

Toolbar::Toolbar(Game* r_pGame, point r_point, int r_width, int r_height) : Drawable(r_pGame, r_point, r_width, r_height)
{
	//First prepare List of images for each icon
	//To control the order of these images in the menu, reoder them in enum ICONS above	
	iconsImages[ICON_RESTART] = "images\\RESTART.jpg";
	iconsImages[ICON_PAUSE] = "";
	iconsImages[ICON_RESUME] = "";
	iconsImages[ICON_SAVE] = "";
	iconsImages[ICON_LOAD] = "";
	iconsImages[ICON_EXIT] = "images\\EXIT.jpg";
	point p;
	p.x = 0;
	p.y = 0;

	iconsList = new ToolbarIcon * [ICON_COUNT];

	//For each icon in the tool bar create an object 
	iconsList[ICON_RESTART] = new RestartIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_RESTART]);
	p.x += config.iconWidth;
	iconsList[ICON_PAUSE] = new PauseIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_PAUSE]);
	p.x += config.iconWidth;
	iconsList[ICON_RESUME] = new ResumeIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_RESUME]);
	p.x += config.iconWidth;
	iconsList[ICON_SAVE] = new SaveIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_SAVE]);
	p.x += config.iconWidth;
	iconsList[ICON_LOAD] = new LoadGameIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_LOAD]);
	p.x += config.iconWidth;
	iconsList[ICON_EXIT] = new ExitIcon(pGame, p, config.iconWidth, config.toolBarHeight, iconsImages[ICON_EXIT]);
	//p.x += config.iconWidth;
}

Toolbar::~Toolbar()
{
	for (int i = 0; i < ICON_COUNT; i++)
		delete iconsList[i];
	delete[] iconsList;
}

void Toolbar::draw() const
{
	window* pWind = pGame->getWind();
	pWind->SetPen(color(75, 48, 28), 1);
	pWind->SetBrush(color(118, 78, 43));
	pWind->DrawRectangle(0, 0, config.windWidth, config.toolBarHeight, FILLED);
	pWind->SetPen(color(174, 125, 72), 1);
	for (int x = 0; x < config.windWidth; x += 80) {
		pWind->DrawLine(x, 5, x + 45, config.toolBarHeight - 8);
	}

	for (int i = 0; i < ICON_COUNT; i++)
		iconsList[i]->draw();

	pWind->SetPen(color(58, 38, 22), 3);
	pWind->DrawLine(0, config.toolBarHeight, pWind->GetWidth(), config.toolBarHeight);
}

bool Toolbar::handleClick(int x, int y)
{
	if (x >= ICON_COUNT * config.iconWidth)	//click outside toolbar boundaries
		return false;


	//Check whick icon was clicked
	//==> This assumes that menu icons are lined up horizontally <==
	//Divide x co-ord of the point clicked by the icon width (int division)
	//if division result is 0 ==> first icon is clicked, if 1 ==> 2nd icon and so on

	int clickedIconIndex = (x / config.iconWidth);
	iconsList[clickedIconIndex]->onClick();	//execute onClick action of clicled icon

	if (clickedIconIndex == ICON_EXIT) return true;

	return false;

}

