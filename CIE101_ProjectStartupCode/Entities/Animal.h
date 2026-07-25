#pragma once
#include "../Core/Drawable.h"
#include "Product.h"

class Animal :public Drawable
{
private:
	string image_path;
public:
	point curr_pos;
	point curr_vel;
    
	// PRODUCTION SYSTEM
	int productionCounter = 0;
	int productionMax = 10;     // frames
	int productCount = 0;       // products made (for disease trigger)
	int productsReady = 0;
    
	// DISEASE SYSTEM
	bool isSick = false;
	int sickTimer = 0;          // frames remaining before death

	Animal(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);
	virtual void draw() const override;
	virtual void moveStep() = 0;   //The action that should be taken each time step
    
	// NEW METHODS
	void tick();                        // update production, sickness
	void produce();                     // called when productionCounter reaches max
	void getSick();
	bool isDead() const;
	void cure();                        // from antidote
	bool collidesWith(point p, int radius) const;
	ProductType getProductType() const;
	void setProductionSeconds(int seconds);
};

class Chick : public Animal
{
public:
	Chick(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);
	virtual void moveStep();
};

class Cow : public Animal
{
public:
	Cow(Game* r_pGame, point r_point, int r_width, int r_height, string img_path);
	virtual void moveStep();
};
