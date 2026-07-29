#pragma once
#include "../CMUgraphicsLib/CMUgraphics.h"

__declspec(selectany) //This line to prevent "redefinition error"

struct  //contains all game configurations (MAY be loaded from a configuration file later)
{
	int	windWidth = 1200, windHeight = 600,	//Window width and height
		wx = 5, wy = 5,			//Window starting coordinates

		//The window is divded into 3 areas: toolbar, playing area, statusbar
		toolBarHeight = 50,		//Tool Bar Height (distance from top of window to bottom line of toolbar)
		toolbarItemWidth = 40,			//Width of each icon in toolbar
		statusBarHeight = 50;	//Status Bar Height

	// Remaining Height 
	int budgetBarHeight = 50;
	int playingAreaHeight = windHeight - toolBarHeight - budgetBarHeight - statusBarHeight;

	color	penColor = BLUE,			//color used to draw lines/write messages
		bkGrndColor = POWDERBLUE,		//Background color
		statusBarColor = BLACK;	//background color of the status
	int penWidth = 3;			//width of the pen that draws shapes

	int	iconWidth = 70;			//Width of each icon in toolbar 
	int	framesPerSecond = 20;

	// Level & Timing
	int baseLevelTime = 120;  // seconds for level 1
	int timePerLevel = 30;    // additional seconds per level
	int budgetGoalBase = 3000;
	int budgetGoalStep = 1500;
    
	// Animals
	int cowProductionTime = 10;      // seconds to produce milk
	int chickProductionTime = 8;
	int cowCost = 500;
	int chickCost = 100;
	int cowPrice = 50;              // sell price
	int eggPrice = 20;
	int animalSize = 65;
    
	// Antidote
	int antidoteCost = 500;
	int antidoteCapacity = 5;       // cures 5 cows
	int antidoteCureRange = 80;     // pixel radius
    
	// Water/Food
	int waterCost = 100;
	int hayBundleCost = 250;
	int foodDecayRate = 40;          // frames until counter-1
	int foodRadius = 60;
	int foodInitialCounter = 30;
    
	// Wolves
	int guardCallCost = 400;
	int baseWolfCount = 1;          // level 1 wolf count
	int wolfSpawnInterval = 320;    // frames between wolf spawns
	int wolfsPerLevel = 1;
	int wolfClicksToKill = 5;
    
	// Disease
	int diseaseProductCount = 10;   // cow gets sick after 10 products
	int diseaseDeathTime = 20;      // 20 seconds to cure or die
} config;





