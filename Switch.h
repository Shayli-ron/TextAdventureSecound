#pragma once
#include "Point.h"
#include <iostream>
 
class Switch {
    Point p;
    bool on = false;
    int color = GREEN;
public:
    Switch() {}
    Switch(const Point& point, bool initial = false) : p(point), on(initial) {}

    void draw() const;
    void toggle() {
        on = !on;  // אם דולק -> כבוי, אם כבוי -> דולק
        draw();
    }
    bool isOn() const { return on; }
    Point getPosition() const { return p; }

    Point& getPointKey() { return p; }
};
