#pragma once
#include "../CMUgraphicsLib/CMUgraphics.h"
#include "../UI/Toolbar.h"
#include "../UI/BudgetBar.h"
#include "../UI/StatusBar.h"
#include "../Managers/Timer.h"
#include "../Entities/Animal.h"
#include "../Entities/FoodArea.h"
#include "../Entities/Warehouse.h"
#include "../Entities/Wolf.h"
#include <string>
#include <utility>
#include <vector>

class Game
{
private:
	window* pWind;	//Pointer to the CMU graphics window
	Toolbar* gameToolbar;
	Budgetbar* gameBudgetbar;
	StatusBar* gameStatusbar;
	Timer timer;
	Warehouse* warehouse;
	std::vector<Animal*> animals;
	std::vector<FoodArea*> foodAreas;
	std::vector<Wolf*> wolves;
	std::vector<std::pair<Product, point> > fieldProducts;
	mutable std::string statusMessage;
	point effectPoint;
	int effectFrames;
	std::string effectText;
	bool paused;
	bool waitingForWaterDrop;
	bool waitingForAntidoteDrop;
	bool gameOver;
	int level;
	int goalBudget;
	int wolfSpawnCounter;
	int wolvesDefeated;

	point randomFieldPoint(int objectWidth, int objectHeight) const;
	bool isInsideField(int x, int y) const;
	std::string getLevelName() const;
	std::string getLevelObjective() const;
	std::string getLevelStory() const;
	int getBudgetGoalForLevel(int levelNumber) const;
	bool isLevelComplete() const;
	void clearDynamicObjects();
	void drawBackground() const;
	void drawProducts() const;
	void drawAll() const;
	void updateGame();
	void handleFieldClick(int x, int y);
	void openWarehouseWindow();
	void removeDeadObjects();
	void advanceLevelIfNeeded();
	int getAnimalCount() const;

public:
	int budget = 2000;
	Game();
	~Game();

	clicktype getMouseClick(int& x, int& y) const; //Get coordinate where user clicks and returns click type (left/right)
	string getSrting() const;	 //Returns a string entered by the user


	window* CreateWind(int, int, int, int) const; //creates the game window
	void createToolbar();
	void createBudgetbar();
	void createStatusbar();
	void clearBudget() const;
	void printBudget(string msg) const;
	void clearStatusBar() const;	//Clears the status bar

	void showWelcomeScreen();
	void showGameOverScreen();


	void printMessage(string msg) const;	//Print a message on Status bar

	void go();
	void buyChick();
	void buyCow();
	void selectWater();
	void selectAntidote();
	void buyHayBundle();
	void callGuard();
	void pause();
	void resume();
	void restart();
	void saveGame(const std::string& fileName) const;
	void loadGame(const std::string& fileName);
	bool isWaterModeSelected() const;
	bool isAntidoteModeSelected() const;
	int getLevel() const;

	window* getWind() const;		//returns a pointer to the graphics window
};

