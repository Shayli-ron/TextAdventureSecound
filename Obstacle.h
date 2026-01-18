#pragma once
#include "Point.h"
#include <vector>
#include <iostream>

// Forward Declaration
class Room;

class Obstacle {
    std::vector<Point> cells;
    int color = PURPLE;
public:
    // הגדרת הגבולות בתוך המחלקה בלבד
    enum { startX = 3, startY = 8, endX = 76, endY = 19 };

    // הפונקציות חייבות להיות static כדי לקרוא להן Obstacle::find...
    static std::vector<Point> findConnectedObstacle(int x, int y, Room& room);
    static bool canMoveObstacle(const std::vector<Point>& cells, Direction dir, Room& room);
    static void moveObstacle(std::vector<Point>& cells, Direction dir, Room& room);
};