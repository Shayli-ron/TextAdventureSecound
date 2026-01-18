#pragma once
#include "Point.h"
#include "Key.h"
#include "Door.h"
#include "Switch.h"
#include "Bomb.h"
#include "Riddle.h"
#include "Spring.h"
#include "Torch.h"


#define MAX_KEYS 5
#define MAX_DOORS 3

class Room1 {
public:
    enum { MAX_X = 80, MAX_Y = 25 };
    char Room1_screen[MAX_Y][MAX_X + 1] = {
       "--------------------------------------------------------------------------------",
       "|                                                                              |",
       "|                                                                              |",
       "|                                                                              |",
       "|                                                                              |",
       "|                                                                              |",
       "|                                Room Number : 1                               |",
       "| ############################################################################ |",
       "| #     W            W             W                                      W  # |",
       "| #     W            W             W                                      W  # |",
       "| #     WWWWWWWWWWWWWW             WWWWW                                  W  # |",
       "| #              W                                                        W  # |",
       "| #       W      W        WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW                 # |",
       "| #       W               W         W            W         W                 # |",
       "| #       W      W        W  W      WWWWWWWWWWW      W  WWWW                 # |",
       "| #WWWWWWWW      W        W  WWWWW  W         WWWWWWWW  W          WWWWWWWWWW# |",
       "| #              W        W      W  WWWW  W   W      W  W          W         # |",
       "| #       *  **           W   W  W        W      W      W          W  WWWW   # |",
       "| #       *         WWWWWWWWWWW  WWWWWWWWWWWWWWWWWWWWWWWW          W  W      # |",
       "| #                                                                W  W      # |",
       "| ############################################################################ |",
       "|                                                              |               |",
       "|                                                              |               |",
       "|                                                              |               |",
       "|______________________________________________________________________________|"
    };
    


    Key keys[5];
    int numKeys = 0;

    Door doors[5];
    int numDoors = 0;

    Switch switches[5];
    int numSwitches = 0;

    Bomb bombs[5];
    int numBombs = 0;

    Riddle riddles[5];
    int numRiddle = 0;

    Spring springs[5];
    int numSprings = 0;

    Torch torches[5];
    int numTorches = 0;

public:
    Room1();
    
    void draw() const;
    char getCharAt(const Point& p) const;
    //void setColor(bool isColor) { useColor = isColor; }

    void setRoomScreen(char c, int x, int y) {
        if (x < 0 || x >= MAX_X || y < 0 || y >= MAX_Y) return;
        Room1_screen[y][x] = c;   
    }

    
};
