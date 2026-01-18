#pragma once
#include "Point.h"
#include <iostream>

class Item {
protected:
    Point position;
    char symbol;

public:
    Item(const Point& p, char s) : position(p), symbol(s) {}

    virtual void draw() const {
        position.draw(symbol);
    }

    virtual bool isCollectible() const { return false; }
    virtual void onPickup() {}
    virtual void onUse() {}

    Point getPosition() const { return position; }
    char getSymbol() const { return symbol; }

    // Return true if player can step on this item
    virtual bool canStepOn() const { return true; }
};
