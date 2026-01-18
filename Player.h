#pragma once
#include "Point.h"
#include "Room.h"
#include "Key.h"

class Player {
    Point p;
    char keys[7]; // מקום ל-\0
    Room& room;
    Key* keyHolding = nullptr; // השחקן יכול להחזיק מפתח אחד
    Torch* torchHolding = nullptr;
    Bomb* bombHolding = nullptr;
    bool isTouchSpring = false;
    int speed = 1;
    int duration = 0;
    bool isSpringActive=false;
    bool isPlayerTouch = false;
    Direction springActiveDir = Direction::STAY;
    Spring* activeSpring = nullptr;

    bool isSpringShared = false;

    int life = 3;
    int scorePlayer = 0;

public:
    // Constructor
    Player(const Point& point, const char(&the_keys)[7], Room& the_room);

    // Delete copy constructor & assignment כדי למנוע שגיאות העתקה
    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;


    const Point& getPosition() const { return p; }

    void draw();
    //void move();
    void move(Player& otherPlayer);
    void handleKeyPressed(char key);
    void resetPosition(const Point& point);
    void color(int currColor);
    bool isHolding();

    Key* getKeyHolding() const { return keyHolding; }
    void dropKey();//dispose key
    void dropAtDoor(Door& door);// drop key at door if on it
    void pickKey(Key& key);//pick key automatically when on

    void drawUnopenDoors();//draw door

    
    void pickTorch(Torch& key);//pickTorch automatically when on 
    void dropTorch();//drop torch
    Torch* getTorchHolding() const { return torchHolding; }

    bool checkRiddlePosition(Riddle& rid, Point& nextP);

    Bomb* getBombHolding() const { return bombHolding; }
    void pickBomb(Bomb& bomb);
    //pick bomb automatically when on
    void dropBomb();

    Direction getDirection();
    void setDirection(Direction otherDirection) { p.setDirection(otherDirection); }
    void springActivate();
    bool tryCompressSpring(Spring& spring, Point next);
    Direction oppositeDir(Direction d);
    bool isNextIsntSpring(const Spring& spring, const Point& next) ;
    Point getSpringForPlayer(int dx, int dy, Direction dir);
    bool isTouchingObstacle(const std::vector<Point>& cells);
    Point PointPlayerSpringActive(Direction dir, Point next);
    //drop bomb while press dispose and explode

    int getSpeed() { return speed; }
    void setSpeed(int otherSpeed) { speed = otherSpeed; }
    int getDuration() { return duration; }
    void setDuration(int otherDuration) { duration = otherDuration; }
    void changePlayerIsTouch(){isPlayerTouch = !isPlayerTouch;}
    void setSpeedAndDiraction(int secSpeed, Direction secDir, int secDuration) {
        speed = secSpeed;
        duration = secDuration;
        p.setDirection(secDir);

    }

    void drawLife(const Point& lifePos) const {
        gotoxy(lifePos.getX(), lifePos.getY());
        std::cout << "Life: |";
        for (int i = 0; i < life; i++) {
            std::cout << "*"; // כל כוכבית היא חיים
        }
        std::cout << "|  "; // רווחים לניקוי שאריות
    }

    void addScore(int points) { scorePlayer += points; }
    int getLife() const { return life; }
    void resetLife() { life = 3; }
    void reduceLife() { life--; }
    int getScore() const { return scorePlayer; }
    void resetScore() { scorePlayer = 0; }

    void setSpringShared(bool val) { isSpringShared = val; }

};
