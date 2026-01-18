#pragma once
#include <ctime>
#include <iostream>
#include "Room1.h"
#include "Room2.h"
#include "RoomFinal.h"
#include "Key.h"
#include "Door.h"
#include "Utils.h"
#include "Switch.h"
#include "Bomb.h"
#include "Riddle.h"
#include "Spring.h"
#include "Torch.h"
#include "Obstacle.h"
#include "RiddleData.h"

using std::cout, std::endl;

class Room {
    int currentRoomNumber = 1; // מספר החדר הנוכחי
    //Room1 room1;
    //Room2 room2;
    WinScreen lastRoom;

public:
    enum { MAX_X = 80, MAX_Y = 25 };
    enum { UpperFrame = 7, LowerFrame = 20, RightFrame = 77, LeftFrame = 2 };
    //defual coords for checking # or W for frame 
    int upLimitRow = 7, downLimitRow = 20, leftLimitCol = 2, rightLimitCol = 7;
    //for saving the chars in current room
    char board[MAX_Y][MAX_X + 1];
    //create vectors of each element
    std::vector<Key> keys;
    std::vector<Door> doors;
    std::vector<Switch> switches;
    std::vector<Bomb> bombs;
    std::vector<Riddle> riddles;
    std::vector<Spring> springs;
    std::vector<Torch> torches;
    static std::vector<RiddleData> riddleBank; // כל החידות מהקובץ
    //static int riddleIndex;                    // אינדקס מעגלי

    Room() {
        // להתחיל בחדר 1
        load(1);
    }

    //void drawSelectedRoom() const;
    void draw() const;
    char getCharAt(const Point& p) const;


    bool canMoveTo(const Point& p) const;
    bool nextMoveIsRiddle(const Point& p) const;

    bool isItem(const Point& p) const;

    bool isInside(int x, int y) const;

    void nextRoom(); // מעבר לחדר הבא

    bool loadFinalRoom();

    bool loadFromFile(const std::string& filename);

    bool isWall(const Point& p) const;
    void destroyWall(const Point& p);

    void setCharAt(char c, int x, int y);

    bool isSpringAt(int x, int y) const;
    bool isKeyAt(int x, int y) const;
    bool isBombAt(int x, int y) const;
    bool isSwitchAt(int x, int y) const;
    bool isRiddleAt(int x, int y) const;

    bool isTorchAt(int x, int y) const;

    Point findPlayerStart(char playerSymbol) const;

    void findAndLoadSpring(int startCol, int startRow);

    bool loadRiddlesFromFile(const std::string& filename);

    void createRiddleAt(int x, int y);

    int getElapsedTime() const;

    //void reduceTime();

    int getRemainingTime() const;

    //bool isTimeOver() const;

    //int getTimeLimit() const;
    Point getTimerPos() const;
    int getINITIAL_TIMETime() const;
    Point findL();
    Point getMenuPos() const;
    Point getRPos() const;
    void parseChar(char c, int col, int row);

    int getNumRoom() const { return currentRoomNumber; }

    //shayli
    bool load(int roomNumber); // הפונקציה שתקרא את הקובץ


private:
    std::time_t startTime;
    const int INITIAL_TIME = 200;


    //int roomTimeLimit = 90;   // זמן מותר לחדר (בשניות)
    //int roomStartTime = 0;   // זמן התחלת החדר (time_t)
    Point timerPos;
    Point menuPos;
    Point riddlePos;

};
