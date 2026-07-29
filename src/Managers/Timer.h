#pragma once
class Game;

class Timer {
private:
    int timeRemaining;      // in frames
    int framesPerSecond = 20;
    int currentLevel = 1;
    
public:
    Timer();
    void initializeByLevel(int level);
    void tick();                    // call every frame
    bool isTimeUp() const;
    int getSecondsRemaining() const;
    int getFramesRemaining() const;
    int getCurrentLevel() const;
    void setFramesRemaining(int frames);
    void addTime(int frames);
    void reset();
};
