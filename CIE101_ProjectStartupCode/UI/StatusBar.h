#pragma once
#include "../Core/Drawable.h"

class StatusBar : public Drawable {
private:
    int currentTimer = 0;
    int currentLevel = 1;
    int currentGoal = 5000;
    int currentAnimalCount = 0;
    
public:
    StatusBar(Game* pGame);
    ~StatusBar();
    
    virtual void draw() const override;
    
    void updateTimer(int seconds);
    void updateLevel(int level);
    void updateGoal(int goal);
    void updateAnimalCount(int count);
};
