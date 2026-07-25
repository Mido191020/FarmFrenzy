#pragma once
#include "../Core/Drawable.h"

class Wolf : public Drawable {
private:
    int health = 5;         // clicks to kill
    float speedMultiplier = 1.0f;
    int moveFrames = 0;
    
public:
    point curr_pos;
    point curr_vel;
    
    Wolf(Game* pGame, int x, int y, float speed = 1.0f);
    
    virtual void draw() const override;
    void moveStep();
    void takeDamage();          // called on click
    bool isDead() const;
    bool collidesWith(point p, int radius = 40);
};
