#pragma once

#include <iostream>
#include "Point.h"
#include "Utils.h"

class Door {
    Point pos;
    int number;
    int keysInserted = 0;
    int requiredKeys = 1; // how many keys are needed for this door

    int openSwitches = 0;
    int requireSwitches = 0;

    int currectAnswers = 0;
    int requireAnswers = 0;
    int color = REDBWHITE;

public:
    Door() {} // default constructor

    // Constructor with position, door number, and optional requiredKeys
    Door(const Point& p, int n, int reqKeys = 1,int reqSwitches = 0, int reqAnswers = 0)
        : pos(p), number(n), requiredKeys(reqKeys) , requireSwitches(reqSwitches), requireAnswers(reqAnswers){
    }

    void draw() const;

    void setDoorRequire(int reqKeys = 0, int reqSwitches = 0, int reqAnswers = 0);

    Point& getPointKey() { return pos; }
    const Point& getPosition() const { return pos; }

    void addKey() { keysInserted++; }
    void addSwitch() { openSwitches++; }
    void subSwitch() { openSwitches--; }
    void addRiddle() { currectAnswers++; }
    void setColorDoor(int currColor) { color = currColor; }
    bool canOpen() const { return ((keysInserted >= requiredKeys)&&(openSwitches== requireSwitches)&&(currectAnswers>= requireAnswers)); }

    int getNumber() const { return number; }
    int getKeysInserted()const { return keysInserted; }
    int getrequiredKeys()const { return requiredKeys; }
    int getopenSwitches()const { return openSwitches; }
    int getrequireSwitches()const { return requireSwitches; }
    int getcurrectAnswers()const { return currectAnswers; }
    int getrequireAnswers()const { return requireAnswers; }

    
};
