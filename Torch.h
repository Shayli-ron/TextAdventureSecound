#pragma once
#include "Point.h"
#include <iostream>
#include "Utils.h"
#include <windows.h>
class Room;
class Torch {
    Point p;          
    int radius = 5;
    int dropped_radius = 0;
    bool collected = false;
    int color = YELLOW;
        

public:

    Torch() {}
    Torch(const Point& point) : p(point) {}

    void illuminate(Room& room);//made the chars on the torch radius seen

    Point& getPointKey() { return p; }
    const Point& getPosition() const { return p; }//return position of key
    void collect() { collected = true; }   // change key to collected
    void drop() { collected = false; }     // change key to not collected
    bool isCollected() const { return collected; } // return if key collected

    
    void setPointKey(Point newpoint);//set xy coords of the key after disposing
    void draw() const;

};
