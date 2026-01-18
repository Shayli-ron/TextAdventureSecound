#include "Door.h"

void Door::draw() const {
    gotoxy(pos.getX(), pos.getY());
    if (getGameColor())
    {
        setColor(color);
    }
    std::cout << number + 1;
    setDefaultColor();
}

void Door::setDoorRequire(int reqKeys, int reqSwitches, int reqAnswers) {
    requiredKeys = reqKeys;
    requireSwitches = reqSwitches;
    requireAnswers = reqAnswers;
}