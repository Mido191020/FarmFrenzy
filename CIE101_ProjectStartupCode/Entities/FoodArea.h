#pragma once
#include "../Core/Drawable.h"

class FoodArea : public Drawable {
private:
    int foodCounter = 30;   // how many "bites" of food
    int decayFrames = 0;
    int decayInterval = 2;  // decrement every 2 frames
    
public:
    FoodArea(Game* pGame, int x, int y);
    
    virtual void draw() const override;
    void tick();
    
    bool isConsumed() const { return foodCounter <= 0; }
    void consumeFood(int amount = 1);
    int getFoodRemaining() const { return foodCounter; }
    int getX() const { return RefPoint.x; }
    int getY() const { return RefPoint.y; }
};
