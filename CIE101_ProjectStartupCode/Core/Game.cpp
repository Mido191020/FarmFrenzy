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
	goalBudget = config.budgetGoalBase;
	wolfSpawnCounter = 0;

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
	clearStatusBar();	//First clear the status bar

	pWind->SetPen(config.penColor, 50);
	pWind->SetFont(24, BOLD, BY_NAME, "Arial");
	pWind->DrawString(10, config.windHeight - (int)(0.85 * config.statusBarHeight), msg);

}

window* Game::getWind() const
{
	return pWind;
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

	// Rich grass color
	color grassColor(50, 168, 82);
	pWind->SetPen(grassColor, 1);
	pWind->SetBrush(grassColor);
	pWind->DrawRectangle(0, top, config.windWidth, bottom, FILLED);
	
	// Draw a central dirt patch for visual variety
	color dirtColor(181, 126, 60);
	pWind->SetPen(dirtColor, 1);
	pWind->SetBrush(dirtColor);
	pWind->DrawEllipse(config.windWidth / 2 - 300, top + 100, config.windWidth / 2 + 300, bottom - 50, FILLED);

	pWind->SetPen(BLACK, config.penWidth);
	pWind->DrawLine(0, top, config.windWidth, top);
	pWind->DrawLine(0, bottom, config.windWidth, bottom);
}

void Game::drawProducts() const
{
	for (size_t i = 0; i < fieldProducts.size(); ++i) {
		point p = fieldProducts[i].second;
		if (fieldProducts[i].first.type == MILK) {
			pWind->SetPen(BLUE, 2);
			pWind->SetBrush(WHITE);
			pWind->DrawRectangle(p.x, p.y + 8, p.x + 20, p.y + 34, FILLED);
			pWind->SetBrush(BLUE);
			pWind->DrawRectangle(p.x + 4, p.y, p.x + 16, p.y + 8, FILLED);
		}
		else {
			pWind->SetPen(BROWN, 2);
			pWind->SetBrush(WHITE);
			pWind->DrawEllipse(p.x, p.y, p.x + 24, p.y + 30, FILLED);
		}
	}
}

void Game::drawAll() const
{
	pWind->SetPen(config.bkGrndColor, 1);
	pWind->SetBrush(config.bkGrndColor);
	pWind->DrawRectangle(0, 0, config.windWidth, config.windHeight, FILLED);

	drawBackground();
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
	gameToolbar->draw();
	gameBudgetbar->draw();
	gameStatusbar->updateTimer(timer.getSecondsRemaining());
	gameStatusbar->updateLevel(level);
	gameStatusbar->updateGoal(goalBudget);
	gameStatusbar->updateAnimalCount(getAnimalCount());
	gameStatusbar->draw();
	if (paused) printMessage("Paused");
	if (gameOver) printMessage("Game Over");
	pWind->UpdateBuffer();
}

void Game::updateGame()
{
	if (paused || gameOver) return;

	timer.tick();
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
		for (size_t f = 0; f < foodAreas.size(); ++f) {
			FoodArea* food = foodAreas[f];
			if (food == nullptr || food->isConsumed()) continue;
			point foodPoint = food->getRefPoint();
			foodPoint.x += config.foodRadius;
			foodPoint.y += config.foodRadius;
			point animalPoint = animal->getRefPoint();
			int dx = foodPoint.x - animalPoint.x;
			int dy = foodPoint.y - animalPoint.y;
			int distance = dx * dx + dy * dy;
			if (distance < nearestDistance) {
				nearestDistance = distance;
				nearestFood = food;
			}
			if (animal->collidesWith(foodPoint, config.foodRadius + 25)) {
				food->consumeFood();
				fed = true;
				break;
			}
		}
		if (nearestFood != nullptr) {
			point foodPoint = nearestFood->getRefPoint();
			foodPoint.x += config.foodRadius;
			foodPoint.y += config.foodRadius;
			point animalPoint = animal->getRefPoint();
			animal->curr_vel.x = (foodPoint.x > animalPoint.x) ? 1 : -1;
			animal->curr_vel.y = (foodPoint.y > animalPoint.y) ? 1 : -1;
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

	wolfSpawnCounter++;
	if (wolfSpawnCounter >= config.wolfSpawnInterval) {
		wolfSpawnCounter = 0;
		point p = randomFieldPoint(60, 60);
		wolves.push_back(new Wolf(this, p.x, p.y, 1.0f + (level - 1) * 0.25f));
	}

	for (size_t w = 0; w < wolves.size(); ++w) {
		Wolf* wolf = wolves[w];
		if (wolf == nullptr) continue;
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
			return;
		}
	}

	for (size_t i = 0; i < fieldProducts.size(); ++i) {
		point p = fieldProducts[i].second;
		if (x >= p.x - 5 && x <= p.x + 30 && y >= p.y - 5 && y <= p.y + 40) {
			warehouse->addProduct(fieldProducts[i].first);
			fieldProducts.erase(fieldProducts.begin() + i);
			return;
		}
	}
}

void Game::openWarehouseWindow()
{
	window warehouseWindow(420, 260, 160, 160);
	warehouseWindow.SetPen(WHITE, 1);
	warehouseWindow.SetBrush(WHITE);
	warehouseWindow.DrawRectangle(0, 0, 420, 260, FILLED);
	warehouseWindow.SetPen(BLACK, 2);
	warehouseWindow.SetFont(22, BOLD, BY_NAME, "Arial");
	warehouseWindow.DrawString(25, 25, "Warehouse");

	int milkCount = warehouse->getProductCount(MILK);
	int eggCount = warehouse->getProductCount(EGG);
	warehouseWindow.SetFont(18, BOLD, BY_NAME, "Arial");
	warehouseWindow.DrawString(25, 75, "Milk bottles: " + to_string(milkCount) + " x $" + to_string(config.cowPrice));
	warehouseWindow.DrawString(25, 125, "Eggs: " + to_string(eggCount) + " x $" + to_string(config.eggPrice));
	warehouseWindow.SetBrush(LIGHTGREEN);
	warehouseWindow.DrawRectangle(280, 70, 380, 110, FILLED);
	warehouseWindow.DrawRectangle(280, 120, 380, 160, FILLED);
	warehouseWindow.SetPen(BLACK, 1);
	warehouseWindow.DrawString(305, 82, "Sell");
	warehouseWindow.DrawString(305, 132, "Sell");
	warehouseWindow.DrawString(25, 205, "Click a Sell button or outside it to close.");

	int x, y;
	warehouseWindow.WaitMouseClick(x, y);
	if (x >= 280 && x <= 380 && y >= 70 && y <= 110) {
		vector<Product> sold = warehouse->removeAllProducts(MILK);
		for (size_t i = 0; i < sold.size(); ++i) budget += sold[i].getPrice();
	}
	else if (x >= 280 && x <= 380 && y >= 120 && y <= 160) {
		vector<Product> sold = warehouse->removeAllProducts(EGG);
		for (size_t i = 0; i < sold.size(); ++i) budget += sold[i].getPrice();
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
	if (budget < goalBudget) return;
	level++;
	goalBudget = config.budgetGoalBase + (level - 1) * config.budgetGoalStep;
	timer.initializeByLevel(level);
	wolfSpawnCounter = 0;
	printMessage("Level up!");
}

int Game::getAnimalCount() const
{
	return (int)animals.size();
}

void Game::showWelcomeScreen()
{
	pWind->SetPen(color(135, 206, 235), 1); // Sky blue
	pWind->SetBrush(color(135, 206, 235));
	pWind->DrawRectangle(0, 0, config.windWidth, config.windHeight, FILLED);
	
	pWind->SetPen(color(34, 139, 34), 1); // Forest green
	pWind->SetBrush(color(34, 139, 34));
	pWind->DrawRectangle(0, config.windHeight / 2, config.windWidth, config.windHeight, FILLED);
	
	pWind->SetPen(WHITE, 1);
	pWind->SetFont(72, BOLD, BY_NAME, "Verdana");
	pWind->DrawString(config.windWidth / 2 - 280, config.windHeight / 2 - 120, "FARM FRENZY");
	
	pWind->SetPen(BLACK, 1);
	pWind->SetFont(28, BOLD, BY_NAME, "Verdana");
	pWind->DrawString(config.windWidth / 2 - 180, config.windHeight / 2 + 50, "Click anywhere to Start!");
	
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
	goalBudget = config.budgetGoalBase;
	timer.initializeByLevel(level);
	wolfSpawnCounter = 0;
	paused = false;
	gameOver = false;
	waitingForWaterDrop = false;
	waitingForAntidoteDrop = false;
}

void Game::saveGame(const std::string& fileName) const
{
	ofstream out(fileName.c_str());
	if (!out) return;

	out << budget << ' ' << level << ' ' << goalBudget << ' ' << timer.getFramesRemaining() << '\n';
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


