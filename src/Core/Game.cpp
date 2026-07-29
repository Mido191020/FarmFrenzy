#include "Game.h"
#include "../Config/GameConfig.h"
#include "../CMUgraphicsLib/auxil.h"
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <utility>

using namespace std;

Game::Game()
{
	srand((unsigned int)time(0));
	paused = false;
	waitingForWaterDrop = false;
	waitingForAntidoteDrop = false;
	gameOver = false;
	level = 1;
	goalBudget = getBudgetGoalForLevel(level);
	wolfSpawnCounter = 0;
	wolvesDefeated = 0;
	effectPoint = { 0, 0 };
	effectFrames = 0;
	effectText = "";
	statusMessage = "Buy animals, plant grass, collect products, then sell in warehouse.";

	//1 - Create the main window
	pWind = CreateWind(config.windWidth, config.windHeight, config.wx, config.wy);
	pWind->SetBuffering(true);

	//2 - create and draw the toolbar
	createToolbar();
	createBudgetbar();
	createStatusbar();
	warehouse = new Warehouse(this, config.windWidth - 150, config.toolBarHeight + config.budgetBarHeight + 20);
	drawAll();
}

Game::~Game()
{
	clearDynamicObjects();
	delete warehouse;
	delete gameStatusbar;
	delete gameBudgetbar;
	delete gameToolbar;
	delete pWind;
}

clicktype Game::getMouseClick(int& x, int& y) const
{
	return pWind->WaitMouseClick(x, y);	//Wait for mouse click

}

string Game::getSrting() const
{
	string Label;
	char Key;
	keytype ktype;
	pWind->FlushKeyQueue();
	while (1)
	{
		ktype = pWind->WaitKeyPress(Key);
		if (ktype == ESCAPE)	//ESCAPE key is pressed
			return "";	//returns nothing as user has cancelled label
		if (Key == 13)	//ENTER key is pressed
			return Label;
		if (Key == 8)	//BackSpace is pressed
			if (Label.size() > 0)
				Label.resize(Label.size() - 1);
			else
				Key = '\0';
		else
			Label += Key;
		printMessage(Label);
	}
}

window* Game::CreateWind(int w, int h, int x, int y) const
{
	window* pW = new window(w, h, x, y);
	pW->SetBrush(config.bkGrndColor);
	pW->SetPen(config.bkGrndColor, 1);
	pW->DrawRectangle(0, 0, w, h);
	return pW;
}

void Game::createToolbar() 
{
	point toolbarUpperleft;
	toolbarUpperleft.x = 0;
	toolbarUpperleft.y = 0;

	gameToolbar = new Toolbar(this, toolbarUpperleft, 0, config.toolBarHeight);
	gameToolbar->draw();
}

void Game::createBudgetbar()
{
	point budgetbarUpperleft;
	budgetbarUpperleft.x = 0;
	budgetbarUpperleft.y = config.toolBarHeight;

	gameBudgetbar = new Budgetbar(this, budgetbarUpperleft, 0, config.budgetBarHeight);
	gameBudgetbar->draw();
}

void Game::createStatusbar()
{
	gameStatusbar = new StatusBar(this);
}

void Game::clearBudget() const
{
	//Clear Status bar by drawing a filled rectangle
	pWind->SetPen(config.bkGrndColor, 1);
	pWind->SetBrush(config.bkGrndColor);
	pWind->DrawRectangle(config.windWidth - 500, config.toolBarHeight, config.windWidth, 2*config.toolBarHeight);
}

void Game::printBudget(string msg) const
{
	clearBudget();	//First clear the status bar

	pWind->SetPen(config.penColor, 50);
	pWind->SetFont(24, BOLD, BY_NAME, "Arial");
	pWind->DrawString(config.windWidth-200, config.toolBarHeight + 10, msg);

}

void Game::clearStatusBar() const
{
	//Clear Status bar by drawing a filled rectangle
	pWind->SetPen(config.statusBarColor, 1);
	pWind->SetBrush(config.statusBarColor);
	pWind->DrawRectangle(0, config.windHeight - config.statusBarHeight, config.windWidth, config.windHeight);
}

void Game::printMessage(string msg) const
{
	statusMessage = msg;
	clearStatusBar();	//First clear the status bar

	pWind->SetPen(config.penColor, 50);
	pWind->SetFont(24, BOLD, BY_NAME, "Arial");
	pWind->DrawString(10, config.windHeight - (int)(0.85 * config.statusBarHeight), msg);

}

window* Game::getWind() const
{
	return pWind;
}

bool Game::isWaterModeSelected() const
{
	return waitingForWaterDrop;
}

bool Game::isAntidoteModeSelected() const
{
	return waitingForAntidoteDrop;
}

int Game::getLevel() const
{
	return level;
}

int Game::getBudgetGoalForLevel(int levelNumber) const
{
	switch (levelNumber) {
	case 1: return 3000;
	case 2: return 4200;
	case 3: return 5600;
	case 4: return 7200;
	default: return 9000 + (levelNumber - 5) * 1800;
	}
}

string Game::getLevelName() const
{
	switch (level) {
	case 1: return "Morning Start";
	case 2: return "Milk Order";
	case 3: return "Busy Barn";
	case 4: return "Wolf Season";
	default: return "Market Rush";
	}
}

string Game::getLevelStory() const
{
	switch (level) {
	case 1: return "Grandpa left you a small farm. Build the first steady income.";
	case 2: return "The village cafe needs milk before sunset.";
	case 3: return "More customers arrive. Balance eggs, milk, and animal care.";
	case 4: return "Wolves are circling the pasture. Protect the herd.";
	default: return "The farm is famous now. Keep production moving under pressure.";
	}
}

string Game::getLevelObjective() const
{
	switch (level) {
	case 1: return "Goal: reach $" + to_string(goalBudget);
	case 2: return "Goal: $" + to_string(goalBudget) + " and milk " + to_string(warehouse != nullptr ? warehouse->getProductCount(MILK) : 0) + "/3";
	case 3: return "Goal: $" + to_string(goalBudget) + ", animals " + to_string(getAnimalCount()) + "/4, eggs " + to_string(warehouse != nullptr ? warehouse->getProductCount(EGG) : 0) + "/4";
	case 4: return "Goal: $" + to_string(goalBudget) + " and wolves " + to_string(wolvesDefeated) + "/3";
	default: return "Goal: $" + to_string(goalBudget) + " and keep producing";
	}
}

bool Game::isLevelComplete() const
{
	if (budget < goalBudget) return false;
	switch (level) {
	case 1:
		return true;
	case 2:
		return warehouse != nullptr && warehouse->getProductCount(MILK) >= 3;
	case 3:
		return getAnimalCount() >= 4 && warehouse != nullptr && warehouse->getProductCount(EGG) >= 4;
	case 4:
		return wolvesDefeated >= 3;
	default:
		return true;
	}
}

point Game::randomFieldPoint(int objectWidth, int objectHeight) const
{
	point p;
	int minY = config.toolBarHeight + config.budgetBarHeight + 10;
	int maxX = config.windWidth - objectWidth - 10;
	int maxY = config.windHeight - config.statusBarHeight - objectHeight - 10;
	p.x = 10 + rand() % (maxX - 10 + 1);
	p.y = minY + rand() % (maxY - minY + 1);
	return p;
}

bool Game::isInsideField(int x, int y) const
{
	return x >= 0 &&
		x <= config.windWidth &&
		y >= config.toolBarHeight + config.budgetBarHeight &&
		y <= config.windHeight - config.statusBarHeight;
}

void Game::clearDynamicObjects()
{
	for (size_t i = 0; i < animals.size(); ++i) delete animals[i];
	for (size_t i = 0; i < foodAreas.size(); ++i) delete foodAreas[i];
	for (size_t i = 0; i < wolves.size(); ++i) delete wolves[i];
	animals.clear();
	foodAreas.clear();
	wolves.clear();
	fieldProducts.clear();
	if (warehouse != nullptr) warehouse->clear();
}

void Game::drawBackground() const
{
	int top = config.toolBarHeight + config.budgetBarHeight;
	int bottom = config.windHeight - config.statusBarHeight;

	color grassColor(58, 164, 83);
	color lightGrass(93, 190, 104);
	color darkGrass(40, 128, 64);
	color dirtColor(178, 128, 72);
	color fenceColor(128, 78, 42);

	pWind->SetPen(grassColor, 1);
	pWind->SetBrush(grassColor);
	pWind->DrawRectangle(0, top, config.windWidth, bottom, FILLED);

	for (int y = top + 12; y < bottom; y += 52) {
		pWind->SetPen((y / 52) % 2 == 0 ? lightGrass : darkGrass, 1);
		pWind->DrawLine(0, y, config.windWidth, y + 24);
	}
	for (int x = 40; x < config.windWidth - 20; x += 95) {
		pWind->SetPen(color(48, 145, 66), 1);
		pWind->DrawLine(x, top + 55, x + 18, top + 35);
		pWind->DrawLine(x + 6, top + 62, x + 27, top + 42);
		pWind->DrawLine(x + 20, bottom - 95, x + 35, bottom - 116);
		pWind->DrawLine(x + 27, bottom - 88, x + 45, bottom - 110);
	}

	pWind->SetPen(dirtColor, 1);
	pWind->SetBrush(dirtColor);
	pWind->DrawEllipse(config.windWidth / 2 - 195, top + 205, config.windWidth / 2 + 195, bottom - 95, FILLED);
	pWind->DrawEllipse(config.windWidth - 285, top + 175, config.windWidth - 105, bottom - 118, FILLED);
	pWind->SetPen(color(142, 98, 55), 1);
	for (int x = config.windWidth / 2 - 135; x < config.windWidth / 2 + 145; x += 35) {
		pWind->DrawLine(x, top + 230, x + 20, bottom - 115);
	}

	pWind->SetPen(color(49, 132, 184), 2);
	pWind->SetBrush(color(92, 177, 220));
	pWind->DrawEllipse(80, top + 70, 235, top + 145, FILLED);
	pWind->SetPen(color(36, 109, 157), 2);
	pWind->DrawEllipse(92, top + 78, 224, top + 137, FRAME);
	pWind->SetPen(LIGHTBLUE, 2);
	pWind->DrawArc(112, top + 89, 204, top + 129, 25, 150);

	pWind->SetPen(fenceColor, config.penWidth);
	pWind->DrawLine(0, top, config.windWidth, top);
	pWind->DrawLine(0, bottom, config.windWidth, bottom);
	for (int x = 12; x < config.windWidth; x += 48) {
		pWind->SetBrush(fenceColor);
		pWind->DrawRectangle(x, top - 8, x + 8, top + 9, FILLED);
		pWind->DrawRectangle(x, bottom - 9, x + 8, bottom + 8, FILLED);
	}
}

void Game::drawProducts() const
{
	for (size_t i = 0; i < fieldProducts.size(); ++i) {
		point p = fieldProducts[i].second;
		if (fieldProducts[i].first.type == MILK) {
			pWind->SetPen(color(70, 70, 70), 1);
			pWind->SetBrush(color(70, 70, 70));
			pWind->DrawEllipse(p.x + 2, p.y + 32, p.x + 24, p.y + 38, FILLED);
			pWind->SetPen(color(35, 95, 190), 2);
			pWind->SetBrush(WHITE);
			pWind->DrawRectangle(p.x, p.y + 9, p.x + 22, p.y + 35, FILLED);
			pWind->SetBrush(color(65, 135, 230));
			pWind->DrawRectangle(p.x + 4, p.y, p.x + 18, p.y + 9, FILLED);
			pWind->SetPen(color(65, 135, 230), 1);
			pWind->DrawLine(p.x + 5, p.y + 19, p.x + 17, p.y + 19);
		}
		else {
			pWind->SetPen(color(70, 70, 70), 1);
			pWind->SetBrush(color(70, 70, 70));
			pWind->DrawEllipse(p.x + 2, p.y + 27, p.x + 25, p.y + 34, FILLED);
			pWind->SetPen(color(133, 86, 36), 2);
			pWind->SetBrush(LIGHTGOLDENRODYELLOW);
			pWind->DrawEllipse(p.x, p.y, p.x + 25, p.y + 30, FILLED);
		}
	}
}

void Game::drawAll() const
{
	pWind->SetPen(config.bkGrndColor, 1);
	pWind->SetBrush(config.bkGrndColor);
	pWind->DrawRectangle(0, 0, config.windWidth, config.windHeight, FILLED);

	drawBackground();
	pWind->SetPen(color(77, 53, 30), 2);
	pWind->SetBrush(color(246, 234, 188));
	pWind->DrawRectangle(22, config.toolBarHeight + config.budgetBarHeight + 14, 470,
		config.toolBarHeight + config.budgetBarHeight + 82, FILLED);
	pWind->SetPen(color(95, 58, 27), 1);
	pWind->SetFont(18, BOLD, BY_NAME, "Arial");
	pWind->DrawString(38, config.toolBarHeight + config.budgetBarHeight + 21,
		"Level " + to_string(level) + ": " + getLevelName());
	pWind->SetFont(13, BOLD, BY_NAME, "Arial");
	pWind->DrawString(38, config.toolBarHeight + config.budgetBarHeight + 45, getLevelObjective());
	pWind->SetFont(11, BOLD, BY_NAME, "Arial");
	pWind->DrawString(38, config.toolBarHeight + config.budgetBarHeight + 64, getLevelStory());
	if (warehouse != nullptr) warehouse->draw();
	for (size_t i = 0; i < foodAreas.size(); ++i) {
		if (foodAreas[i] != nullptr) foodAreas[i]->draw();
	}
	drawProducts();
	for (size_t i = 0; i < animals.size(); ++i) {
		if (animals[i] != nullptr) animals[i]->draw();
	}
	for (size_t i = 0; i < wolves.size(); ++i) {
		if (wolves[i] != nullptr) wolves[i]->draw();
	}
	if (effectFrames > 0) {
		int radius = 8 + (18 - effectFrames) * 2;
		pWind->SetPen(YELLOW, 2);
		pWind->DrawCircle(effectPoint.x, effectPoint.y, radius, FRAME);
		pWind->SetPen(WHITE, 1);
		pWind->SetBrush(color(52, 73, 54));
		pWind->DrawRectangle(effectPoint.x - 45, effectPoint.y - 34, effectPoint.x + 45, effectPoint.y - 12, FILLED);
		pWind->SetFont(13, BOLD, BY_NAME, "Arial");
		pWind->DrawString(effectPoint.x - 34, effectPoint.y - 31, effectText);
	}
	if (waitingForWaterDrop || waitingForAntidoteDrop) {
		pWind->SetPen(color(102, 74, 35), 2);
		pWind->SetBrush(LIGHTGOLDENRODYELLOW);
		pWind->DrawRectangle(config.windWidth / 2 - 230, config.toolBarHeight + config.budgetBarHeight + 12,
			config.windWidth / 2 + 230, config.toolBarHeight + config.budgetBarHeight + 48, FILLED);
		pWind->SetPen(color(65, 42, 28), 1);
		pWind->SetFont(17, BOLD, BY_NAME, "Arial");
		if (waitingForWaterDrop) {
			pWind->DrawString(config.windWidth / 2 - 170, config.toolBarHeight + config.budgetBarHeight + 21,
				"Water selected: click the field to grow grass");
		}
		else {
			pWind->DrawString(config.windWidth / 2 - 180, config.toolBarHeight + config.budgetBarHeight + 21,
				"Cure selected: click near sick cows");
		}
	}
	gameToolbar->draw();
	gameBudgetbar->draw();
	gameStatusbar->updateTimer(timer.getSecondsRemaining());
	gameStatusbar->updateLevel(level);
	gameStatusbar->updateGoal(goalBudget);
	gameStatusbar->updateAnimalCount(getAnimalCount());
	gameStatusbar->draw();
	if (!statusMessage.empty()) {
		pWind->SetPen(color(230, 210, 130), 1);
		pWind->SetBrush(color(53, 75, 86));
		pWind->DrawRectangle(825, config.windHeight - 42, config.windWidth - 18, config.windHeight - 8, FILLED);
		pWind->SetPen(WHITE, 1);
		pWind->SetFont(14, BOLD, BY_NAME, "Arial");
		pWind->DrawString(835, config.windHeight - 34, statusMessage);
	}
	if (paused) {
		pWind->SetPen(YELLOW, 1);
		pWind->SetFont(18, BOLD, BY_NAME, "Arial");
		pWind->DrawString(835, config.windHeight - 34, "Paused");
	}
	if (gameOver) {
		pWind->SetPen(RED, 1);
		pWind->SetFont(18, BOLD, BY_NAME, "Arial");
		pWind->DrawString(835, config.windHeight - 34, "Game Over");
	}
	pWind->UpdateBuffer();
}

void Game::updateGame()
{
	if (paused || gameOver) return;

	timer.tick();
	if (effectFrames > 0) effectFrames--;
	if (timer.isTimeUp()) {
		gameOver = true;
		return;
	}

	for (size_t i = 0; i < foodAreas.size(); ++i) {
		foodAreas[i]->tick();
	}

	for (size_t i = 0; i < animals.size(); ++i) {
		Animal* animal = animals[i];
		if (animal == nullptr) continue;

		bool fed = false;
		FoodArea* nearestFood = nullptr;
		int nearestDistance = 2147483647;
		Wolf* nearestWolf = nullptr;
		int nearestWolfDistance = 2147483647;

		point animalPoint = animal->getRefPoint();
		animalPoint.x += config.animalSize / 2;
		animalPoint.y += config.animalSize / 2;

		for (size_t w = 0; w < wolves.size(); ++w) {
			Wolf* wolf = wolves[w];
			if (wolf == nullptr) continue;
			point wolfPoint = wolf->getRefPoint();
			wolfPoint.x += 30;
			wolfPoint.y += 30;
			int dx = wolfPoint.x - animalPoint.x;
			int dy = wolfPoint.y - animalPoint.y;
			int distance = dx * dx + dy * dy;
			if (distance < nearestWolfDistance) {
				nearestWolfDistance = distance;
				nearestWolf = wolf;
			}
		}

		for (size_t f = 0; f < foodAreas.size(); ++f) {
			FoodArea* food = foodAreas[f];
			if (food == nullptr || food->isConsumed()) continue;
			point foodPoint = food->getRefPoint();
			foodPoint.x += config.foodRadius;
			foodPoint.y += config.foodRadius;
			int dx = foodPoint.x - animalPoint.x;
			int dy = foodPoint.y - animalPoint.y;
			int distance = dx * dx + dy * dy;
			if (distance < nearestDistance) {
				nearestDistance = distance;
				nearestFood = food;
			}
			if (animal->collidesWith(foodPoint, config.foodRadius + 25)) {
				if (rand() % 10 == 0) food->consumeFood();
				fed = true;
				break;
			}
		}

		if (nearestWolf != nullptr && nearestWolfDistance < 170 * 170) {
			point wolfPoint = nearestWolf->getRefPoint();
			wolfPoint.x += 30;
			wolfPoint.y += 30;
			int dx = animalPoint.x - wolfPoint.x;
			int dy = animalPoint.y - wolfPoint.y;
			int speed = animal->getProductType() == EGG ? 3 : 2;
			animal->curr_vel.x = (abs(dx) < 8) ? ((rand() % 2 == 0) ? speed : -speed) : ((dx > 0) ? speed : -speed);
			animal->curr_vel.y = (abs(dy) < 8) ? ((rand() % 2 == 0) ? speed : -speed) : ((dy > 0) ? speed : -speed);
		}
		else if (nearestFood != nullptr) {
			point foodPoint = nearestFood->getRefPoint();
			foodPoint.x += config.foodRadius;
			foodPoint.y += config.foodRadius;
			int dx = foodPoint.x - animalPoint.x;
			int dy = foodPoint.y - animalPoint.y;
			int speed = animal->getProductType() == EGG ? 2 : 1;
			animal->curr_vel.x = (abs(dx) < 8) ? 0 : ((dx > 0) ? speed : -speed);
			animal->curr_vel.y = (abs(dy) < 8) ? 0 : ((dy > 0) ? speed : -speed);
		}
		else if (rand() % 45 == 0 || (animal->curr_vel.x == 0 && animal->curr_vel.y == 0)) {
			int speed = animal->getProductType() == EGG ? 2 : 1;
			do {
				animal->curr_vel.x = ((rand() % 3) - 1) * speed;
				animal->curr_vel.y = ((rand() % 3) - 1) * speed;
			} while (animal->curr_vel.x == 0 && animal->curr_vel.y == 0);
		}
		if (fed) {
			animal->tick();
			while (animal->productsReady > 0) {
				point productPoint = animal->getRefPoint();
				productPoint.y += 45;
				fieldProducts.push_back(make_pair(Product(animal->getProductType(), animal->getProductType() == MILK ? config.cowPrice : config.eggPrice), productPoint));
				animal->productsReady--;
			}
		}
		animal->moveStep();
	}

	if (!animals.empty() && level >= 3) wolfSpawnCounter++;
	int currentWolfInterval = 700 - (level - 3) * 90;
	if (currentWolfInterval < 220) currentWolfInterval = 220;
	int maxWolvesOnField = (level < 6) ? 1 : (2 + level / 3);
	if (!animals.empty() && level >= 3 && (int)wolves.size() < maxWolvesOnField && wolfSpawnCounter >= currentWolfInterval) {
		wolfSpawnCounter = 0;
		point p = randomFieldPoint(60, 60);
		wolves.push_back(new Wolf(this, p.x, p.y, 1.0f + (level - 1) * 0.25f));
		printMessage("Wolf attack! Click a wolf 5 times to defeat it.");
	}

	for (size_t w = 0; w < wolves.size(); ++w) {
		Wolf* wolf = wolves[w];
		if (wolf == nullptr) continue;
		Animal* target = nullptr;
		int targetDistance = 2147483647;
		point wolfPoint = wolf->getRefPoint();
		wolfPoint.x += 30;
		wolfPoint.y += 30;

		for (size_t a = 0; a < animals.size(); ++a) {
			Animal* animal = animals[a];
			if (animal == nullptr) continue;
			point animalPoint = animal->getRefPoint();
			animalPoint.x += config.animalSize / 2;
			animalPoint.y += config.animalSize / 2;
			int dx = animalPoint.x - wolfPoint.x;
			int dy = animalPoint.y - wolfPoint.y;
			int distance = dx * dx + dy * dy;
			if (distance < targetDistance) {
				targetDistance = distance;
				target = animal;
			}
		}

		if (target != nullptr) {
			point targetPoint = target->getRefPoint();
			targetPoint.x += config.animalSize / 2;
			targetPoint.y += config.animalSize / 2;
			int dx = targetPoint.x - wolfPoint.x;
			int dy = targetPoint.y - wolfPoint.y;
			int chaseRange = 420 + level * 40;
			if (targetDistance < chaseRange * chaseRange) {
				int speed = 1 + level / 2;
				if (speed > 4) speed = 4;
				wolf->curr_vel.x = (abs(dx) < 8) ? 0 : ((dx > 0) ? speed : -speed);
				wolf->curr_vel.y = (abs(dy) < 8) ? 0 : ((dy > 0) ? speed : -speed);
			}
		}

		wolf->moveStep();
		for (size_t a = 0; a < animals.size(); ++a) {
			Animal* animal = animals[a];
			if (animal != nullptr && wolf->collidesWith(animal->getRefPoint(), 35)) {
				delete animals[a];
				animals[a] = nullptr;
			}
		}
	}

	removeDeadObjects();
	advanceLevelIfNeeded();
}

void Game::handleFieldClick(int x, int y)
{
	if (!isInsideField(x, y)) return;

	if (waitingForWaterDrop) {
		if (budget >= config.waterCost) {
			budget -= config.waterCost;
			foodAreas.push_back(new FoodArea(this, x, y));
			effectPoint = { x, y };
			effectFrames = 18;
			effectText = "GRASS";
			printMessage("Grass planted. Animals will move toward it.");
		}
		else {
			printMessage("Not enough budget for water.");
		}
		waitingForWaterDrop = false;
		return;
	}

	if (waitingForAntidoteDrop) {
		if (budget >= config.antidoteCost) {
			budget -= config.antidoteCost;
			int cured = 0;
			point drop = { x, y };
			for (size_t i = 0; i < animals.size() && cured < config.antidoteCapacity; ++i) {
				if (animals[i] != nullptr && animals[i]->isSick && animals[i]->collidesWith(drop, config.antidoteCureRange)) {
					animals[i]->cure();
					cured++;
				}
			}
			effectPoint = { x, y };
			effectFrames = 18;
			effectText = "CURE";
			printMessage("Antidote used. Cured animals: " + to_string(cured));
		}
		else {
			printMessage("Not enough budget for antidote.");
		}
		waitingForAntidoteDrop = false;
		return;
	}

	if (warehouse != nullptr && x >= warehouse->getLeft() && x <= warehouse->getRight() && y >= warehouse->getTop() && y <= warehouse->getBottom()) {
		openWarehouseWindow();
		return;
	}

	for (size_t i = 0; i < wolves.size(); ++i) {
		if (wolves[i] != nullptr && wolves[i]->collidesWith({ x, y }, 20)) {
			wolves[i]->takeDamage();
			effectPoint = { x, y };
			effectFrames = 18;
			if (wolves[i]->isDead()) {
				wolvesDefeated++;
				effectText = "CAUGHT";
				printMessage("Wolf defeated! Total defeated this level: " + to_string(wolvesDefeated));
			}
			else {
				effectText = "HIT!";
				printMessage("Wolf hit. Keep clicking until it disappears.");
			}
			return;
		}
	}

	for (size_t i = 0; i < fieldProducts.size(); ++i) {
		point p = fieldProducts[i].second;
		if (x >= p.x - 5 && x <= p.x + 30 && y >= p.y - 5 && y <= p.y + 40) {
			warehouse->addProduct(fieldProducts[i].first);
			fieldProducts.erase(fieldProducts.begin() + i);
			effectPoint = { x, y };
			effectFrames = 18;
			effectText = "+ITEM";
			printMessage("Product collected in warehouse.");
			return;
		}
	}
}

void Game::openWarehouseWindow()
{
	window warehouseWindow(420, 260, 160, 160);
	warehouseWindow.SetPen(color(49, 67, 80), 1);
	warehouseWindow.SetBrush(color(235, 229, 206));
	warehouseWindow.DrawRectangle(0, 0, 420, 260, FILLED);

	warehouseWindow.SetPen(color(120, 67, 36), 2);
	warehouseWindow.SetBrush(color(190, 95, 52));
	int roofX[3] = { 18, 210, 402 };
	int roofY[3] = { 58, 12, 58 };
	warehouseWindow.DrawPolygon(roofX, roofY, 3, FILLED);

	warehouseWindow.SetPen(color(65, 42, 28), 2);
	warehouseWindow.SetBrush(color(245, 236, 197));
	warehouseWindow.DrawRectangle(25, 55, 395, 232, FILLED);

	warehouseWindow.SetPen(color(65, 42, 28), 1);
	warehouseWindow.SetFont(24, BOLD, BY_NAME, "Arial");
	warehouseWindow.DrawString(145, 27, "Warehouse");

	int milkCount = warehouse->getProductCount(MILK);
	int eggCount = warehouse->getProductCount(EGG);

	warehouseWindow.SetPen(color(86, 59, 34), 1);
	warehouseWindow.SetBrush(WHITE);
	warehouseWindow.DrawRectangle(45, 78, 375, 122, FILLED);
	warehouseWindow.DrawRectangle(45, 137, 375, 181, FILLED);

	warehouseWindow.SetPen(color(35, 95, 190), 2);
	warehouseWindow.SetBrush(WHITE);
	warehouseWindow.DrawRectangle(61, 91, 79, 113, FILLED);
	warehouseWindow.SetBrush(color(65, 135, 230));
	warehouseWindow.DrawRectangle(64, 84, 76, 91, FILLED);

	warehouseWindow.SetPen(color(133, 86, 36), 2);
	warehouseWindow.SetBrush(LIGHTGOLDENRODYELLOW);
	warehouseWindow.DrawEllipse(58, 147, 82, 174, FILLED);

	warehouseWindow.SetPen(BLACK, 1);
	warehouseWindow.SetFont(17, BOLD, BY_NAME, "Arial");
	warehouseWindow.DrawString(95, 91, "Milk: " + to_string(milkCount) + " x $" + to_string(config.cowPrice));
	warehouseWindow.DrawString(95, 150, "Eggs: " + to_string(eggCount) + " x $" + to_string(config.eggPrice));

	warehouseWindow.SetPen(color(21, 102, 42), 2);
	warehouseWindow.SetBrush(color(91, 194, 93));
	warehouseWindow.DrawRectangle(280, 84, 356, 116, FILLED);
	warehouseWindow.DrawRectangle(280, 143, 356, 175, FILLED);
	warehouseWindow.SetPen(WHITE, 1);
	warehouseWindow.SetFont(17, BOLD, BY_NAME, "Arial");
	warehouseWindow.DrawString(302, 91, "Sell");
	warehouseWindow.DrawString(302, 150, "Sell");

	warehouseWindow.SetPen(color(65, 42, 28), 1);
	warehouseWindow.SetFont(14, BOLD, BY_NAME, "Arial");
	warehouseWindow.DrawString(48, 205, "Total value: $" + to_string(warehouse->getTotalValue()));
	warehouseWindow.DrawString(48, 225, "Click Sell, or click anywhere else to close.");

	int x, y;
	warehouseWindow.WaitMouseClick(x, y);
	if (x >= 280 && x <= 356 && y >= 84 && y <= 116) {
		vector<Product> sold = warehouse->removeAllProducts(MILK);
		for (size_t i = 0; i < sold.size(); ++i) budget += sold[i].getPrice();
		printMessage("Sold milk bottles: " + to_string((int)sold.size()));
	}
	else if (x >= 280 && x <= 356 && y >= 143 && y <= 175) {
		vector<Product> sold = warehouse->removeAllProducts(EGG);
		for (size_t i = 0; i < sold.size(); ++i) budget += sold[i].getPrice();
		printMessage("Sold eggs: " + to_string((int)sold.size()));
	}
}

void Game::removeDeadObjects()
{
	for (size_t i = 0; i < animals.size();) {
		if (animals[i] == nullptr || animals[i]->isDead()) {
			delete animals[i];
			animals.erase(animals.begin() + i);
		}
		else {
			++i;
		}
	}
	for (size_t i = 0; i < foodAreas.size();) {
		if (foodAreas[i] == nullptr || foodAreas[i]->isConsumed()) {
			delete foodAreas[i];
			foodAreas.erase(foodAreas.begin() + i);
		}
		else {
			++i;
		}
	}
	for (size_t i = 0; i < wolves.size();) {
		if (wolves[i] == nullptr || wolves[i]->isDead()) {
			delete wolves[i];
			wolves.erase(wolves.begin() + i);
		}
		else {
			++i;
		}
	}
}

void Game::advanceLevelIfNeeded()
{
	if (!isLevelComplete()) return;
	level++;
	goalBudget = getBudgetGoalForLevel(level);
	timer.initializeByLevel(level);
	wolfSpawnCounter = 0;
	wolvesDefeated = 0;
	effectPoint = { config.windWidth / 2, config.toolBarHeight + config.budgetBarHeight + 120 };
	effectFrames = 18;
	effectText = "LEVEL UP";
	printMessage("Level " + to_string(level) + ": " + getLevelName());
}

int Game::getAnimalCount() const
{
	return (int)animals.size();
}

void Game::showWelcomeScreen()
{
	pWind->SetPen(color(125, 198, 230), 1);
	pWind->SetBrush(color(125, 198, 230));
	pWind->DrawRectangle(0, 0, config.windWidth, config.windHeight, FILLED);
	
	pWind->SetPen(color(52, 156, 75), 1);
	pWind->SetBrush(color(52, 156, 75));
	pWind->DrawRectangle(0, config.windHeight / 2, config.windWidth, config.windHeight, FILLED);

	pWind->SetPen(color(96, 58, 32), 2);
	pWind->SetBrush(color(244, 230, 176));
	pWind->DrawRectangle(config.windWidth / 2 - 390, config.windHeight / 2 - 155,
		config.windWidth / 2 + 390, config.windHeight / 2 + 135, FILLED);
	
	pWind->SetPen(color(95, 58, 27), 1);
	pWind->SetFont(58, BOLD, BY_NAME, "Verdana");
	pWind->DrawString(config.windWidth / 2 - 250, config.windHeight / 2 - 125, "FARM FRENZY");
	
	pWind->SetFont(22, BOLD, BY_NAME, "Arial");
	pWind->DrawString(config.windWidth / 2 - 260, config.windHeight / 2 - 42,
		"Story: prepare the farm for the Harvest Festival.");
	pWind->SetFont(18, BOLD, BY_NAME, "Arial");
	pWind->DrawString(config.windWidth / 2 - 300, config.windHeight / 2 - 5,
		"Buy animals, feed them, collect products, sell goods, and defend the herd.");
	pWind->DrawString(config.windWidth / 2 - 225, config.windHeight / 2 + 32,
		"New shop tools unlock as levels progress.");

	pWind->SetPen(color(34, 86, 45), 2);
	pWind->SetBrush(color(210, 246, 215));
	pWind->DrawRectangle(config.windWidth / 2 - 160, config.windHeight / 2 + 75,
		config.windWidth / 2 + 160, config.windHeight / 2 + 118, FILLED);
	pWind->SetPen(color(20, 80, 35), 1);
	pWind->SetFont(24, BOLD, BY_NAME, "Verdana");
	pWind->DrawString(config.windWidth / 2 - 132, config.windHeight / 2 + 84, "Click to Start");
	
	pWind->UpdateBuffer();
	
	int x, y;
	pWind->WaitMouseClick(x, y);
}

void Game::showGameOverScreen()
{
	// Semi-transparent overlay simulation
	for(int i=0; i<config.windWidth; i+=4) {
		pWind->SetPen(BLACK, 1);
		pWind->DrawLine(i, 0, i, config.windHeight);
	}
	
	pWind->SetPen(WHITE, 1);
	pWind->SetFont(64, BOLD, BY_NAME, "Verdana");
	pWind->DrawString(config.windWidth / 2 - 200, config.windHeight / 2 - 100, "GAME OVER");
	
	pWind->SetPen(LIGHTGOLDENRODYELLOW, 1);
	pWind->SetFont(24, BOLD, BY_NAME, "Verdana");
	pWind->DrawString(config.windWidth / 2 - 150, config.windHeight / 2 + 20, "Click anywhere to restart...");
	
	pWind->UpdateBuffer();
	
	int x, y;
	pWind->WaitMouseClick(x, y);
	restart();
}

void Game::go()
{
	//This function reads the position where the user clicks to determine the desired operation
	int x, y;
	bool isExit = false;

	//Change the title
	pWind->ChangeTitle("- - - - - - - - - - Farm Frenzy (CIE101-project) - - - - - - - - - -");

	showWelcomeScreen();

	do
	{
		updateGame();
		drawAll();

		clicktype click = pWind->GetMouseClick(x, y);
		if (click == LEFT_CLICK && y >= 0 && y < config.toolBarHeight)
		{
			isExit = gameToolbar->handleClick(x, y);
		}
		else if (click == LEFT_CLICK && y >= config.toolBarHeight && y < config.toolBarHeight + config.budgetBarHeight)
		{
			isExit = gameBudgetbar->handleClick(x, y);
		}
		else if (click == LEFT_CLICK)
		{
			handleFieldClick(x, y);
		}
		if (gameOver) {
			showGameOverScreen();
			continue;
		}
		
		Pause(1000 / config.framesPerSecond);

	} while (!isExit);
}

void Game::buyChick()
{
	if (budget < config.chickCost) {
		printMessage("Not enough budget for chick.");
		return;
	}
	budget -= config.chickCost;
	point p = randomFieldPoint(config.animalSize, config.animalSize);
	Chick* chick = new Chick(this, p, config.animalSize, config.animalSize, "images\\chick.jpg");
	chick->setProductionSeconds(config.chickProductionTime);
	animals.push_back(chick);
	effectPoint = p;
	effectFrames = 18;
	effectText = "CHICK";
	printMessage("Chick added to the field.");
}

void Game::buyCow()
{
	if (budget < config.cowCost) {
		printMessage("Not enough budget for cow.");
		return;
	}
	budget -= config.cowCost;
	point p = randomFieldPoint(config.animalSize, config.animalSize);
	Cow* cow = new Cow(this, p, config.animalSize, config.animalSize, "images\\cow.jpg");
	cow->setProductionSeconds(config.cowProductionTime);
	animals.push_back(cow);
	effectPoint = p;
	effectFrames = 18;
	effectText = "COW";
	printMessage("Cow added to the field.");
}

void Game::buyHayBundle()
{
	if (level < 2) {
		printMessage("Hay bundles unlock in Level 2.");
		return;
	}
	if (budget < config.hayBundleCost) {
		printMessage("Not enough budget for hay bundle.");
		return;
	}
	budget -= config.hayBundleCost;

	if (animals.empty()) {
		point p = { config.windWidth / 2, config.toolBarHeight + config.budgetBarHeight + config.playingAreaHeight / 2 };
		foodAreas.push_back(new FoodArea(this, p.x, p.y));
		effectPoint = p;
	}
	else {
		for (size_t i = 0; i < animals.size() && i < 3; ++i) {
			point p = animals[i]->getRefPoint();
			p.x += config.animalSize / 2 + (int)i * 25 - 25;
			p.y += config.animalSize / 2 + (int)i * 15 - 15;
			if (isInsideField(p.x, p.y)) {
				foodAreas.push_back(new FoodArea(this, p.x, p.y));
				effectPoint = p;
			}
		}
	}
	effectFrames = 18;
	effectText = "HAY";
	printMessage("Hay bundle dropped near the herd.");
}

void Game::callGuard()
{
	if (level < 3) {
		printMessage("Guard call unlocks when wolves appear in Level 3.");
		return;
	}
	if (budget < config.guardCallCost) {
		printMessage("Not enough budget to call the guard.");
		return;
	}
	budget -= config.guardCallCost;
	int removed = (int)wolves.size();
	for (size_t i = 0; i < wolves.size(); ++i) {
		delete wolves[i];
	}
	wolves.clear();
	wolvesDefeated += removed;
	wolfSpawnCounter = 0;
	effectPoint = { config.windWidth - 250, config.toolBarHeight + config.budgetBarHeight + 90 };
	effectFrames = 18;
	effectText = "GUARD";
	printMessage("Guard cleared wolves: " + to_string(removed));
}

void Game::selectWater()
{
	waitingForWaterDrop = true;
	waitingForAntidoteDrop = false;
	printMessage("Click the field to plant grass.");
}

void Game::selectAntidote()
{
	waitingForAntidoteDrop = true;
	waitingForWaterDrop = false;
	printMessage("Click near sick cows to cure them.");
}

void Game::pause()
{
	paused = true;
}

void Game::resume()
{
	paused = false;
}

void Game::restart()
{
	clearDynamicObjects();
	budget = 2000;
	level = 1;
	goalBudget = getBudgetGoalForLevel(level);
	timer.initializeByLevel(level);
	wolfSpawnCounter = 0;
	wolvesDefeated = 0;
	effectFrames = 0;
	effectText = "";
	paused = false;
	gameOver = false;
	waitingForWaterDrop = false;
	waitingForAntidoteDrop = false;
	printMessage("Game restarted.");
}

void Game::saveGame(const std::string& fileName) const
{
	ofstream out(fileName.c_str());
	if (!out) return;

	out << budget << ' ' << level << ' ' << goalBudget << ' ' << timer.getFramesRemaining() << '\n';
	out << wolvesDefeated << '\n';
	out << animals.size() << '\n';
	for (size_t i = 0; i < animals.size(); ++i) {
		Animal* animal = animals[i];
		out << (animal->getProductType() == MILK ? "COW" : "CHICK") << ' '
			<< animal->getRefPoint().x << ' ' << animal->getRefPoint().y << ' '
			<< animal->productCount << ' ' << animal->productionCounter << ' '
			<< animal->isSick << ' ' << animal->sickTimer << '\n';
	}
	out << foodAreas.size() << '\n';
	for (size_t i = 0; i < foodAreas.size(); ++i) {
		out << foodAreas[i]->getRefPoint().x + config.foodRadius << ' '
			<< foodAreas[i]->getRefPoint().y + config.foodRadius << ' '
			<< foodAreas[i]->getFoodRemaining() << '\n';
	}
	out << warehouse->getProductCount(MILK) << ' ' << warehouse->getProductCount(EGG) << '\n';
}

void Game::loadGame(const std::string& fileName)
{
	ifstream in(fileName.c_str());
	if (!in) {
		printMessage("No saved game found.");
		return;
	}

	clearDynamicObjects();
	int frames = 0;
	in >> budget >> level >> goalBudget >> frames;
	if (!(in >> wolvesDefeated)) {
		wolvesDefeated = 0;
		printMessage("Save file is too old for campaign progress.");
		return;
	}
	timer.initializeByLevel(level);
	timer.setFramesRemaining(frames);

	size_t animalCount = 0;
	in >> animalCount;
	for (size_t i = 0; i < animalCount; ++i) {
		string type;
		point p;
		int productCount, productionCounter, sickTimer;
		bool sick;
		in >> type >> p.x >> p.y >> productCount >> productionCounter >> sick >> sickTimer;
		Animal* animal = nullptr;
		if (type == "COW") {
			animal = new Cow(this, p, config.animalSize, config.animalSize, "images\\cow.jpg");
			animal->setProductionSeconds(config.cowProductionTime);
		}
		else {
			animal = new Chick(this, p, config.animalSize, config.animalSize, "images\\chick.jpg");
			animal->setProductionSeconds(config.chickProductionTime);
		}
		animal->productCount = productCount;
		animal->productionCounter = productionCounter;
		animal->isSick = sick;
		animal->sickTimer = sickTimer;
		animals.push_back(animal);
	}

	size_t foodCount = 0;
	in >> foodCount;
	for (size_t i = 0; i < foodCount; ++i) {
		int x, y, count;
		in >> x >> y >> count;
		FoodArea* food = new FoodArea(this, x, y);
		while (food->getFoodRemaining() > count) food->consumeFood();
		foodAreas.push_back(food);
	}

	int milkCount = 0;
	int eggCount = 0;
	in >> milkCount >> eggCount;
	for (int i = 0; i < milkCount; ++i) warehouse->addProduct(Product(MILK, config.cowPrice));
	for (int i = 0; i < eggCount; ++i) warehouse->addProduct(Product(EGG, config.eggPrice));
	gameOver = false;
}


