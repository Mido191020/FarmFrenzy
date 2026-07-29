#include "Timer.h"
#include "../Config/GameConfig.h"

Timer::Timer() {
    framesPerSecond = config.framesPerSecond;
    initializeByLevel(1);
}

void Timer::initializeByLevel(int level) {
    currentLevel = level;
    timeRemaining = (config.baseLevelTime + (level - 1) * config.timePerLevel) * framesPerSecond;
}

void Timer::tick() {
    if (timeRemaining > 0) timeRemaining--;
}

bool Timer::isTimeUp() const {
    return timeRemaining <= 0;
}

int Timer::getSecondsRemaining() const {
    return timeRemaining / framesPerSecond;
}

int Timer::getFramesRemaining() const {
    return timeRemaining;
}

int Timer::getCurrentLevel() const {
    return currentLevel;
}

void Timer::setFramesRemaining(int frames) {
    timeRemaining = frames;
}

void Timer::addTime(int frames) {
    timeRemaining += frames;
}

void Timer::reset() {
    initializeByLevel(currentLevel);
}
