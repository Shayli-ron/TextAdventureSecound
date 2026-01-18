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

class Room2 {
public:
    enum { MAX_X = 80, MAX_Y = 25 };
    char Room2_screen[MAX_Y][MAX_X + 1] = {

        "--------------------------------------------------------------------------------",
        "|                                                        | Press ESC For Pause |",
        "|                                                                              |",
        "|                                                                              |",
        "|                                                                              |",
        "|                                                                              |",
        "|                              Room Number : 2                                 |",
        "| ############################################################################ |",
        "| #        WW   WWWWWWW        W       W     W                          WW   # |",
        "| #WWWWW   WW          W                     W      W                    W   # |",
        "| #WWWWWWWWWW    WWWWWWW               WWWWWW     WWWWWWWWWWWWW       WWWWW  # |",
        "| #W       W                                                       W    W    # |",
        "| #WWWWWW  W              WWWWWWWWWW WWWWW   WWWWWWW               WWW  W    # |",
        "| #W       W    WWWWWWWWWW      WW       W        WW               W    W    # |",
        "| #WWW WWWWWW            W WWWW   WWWWW  W         W               W WWWWWWWW# |",
        "| #W   W    W            W               W  WWWWW  W               W    W    # |",
        "| #W   W                 W                         W               WWW  WWWWW# |",
        "| #                      W               W                         W         # |",
        "| #WWWWWWW  WWWW WWWWWWWWWWWWWWWWWWWWW WWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWW  # |",
        "| # W               W           WWWWW   WWWWW        W                    W  # |",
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
    Room2();
    void draw() const;
    char getCharAt(const Point& p) const;

    void setRoomScreen2(char c, int x, int y) {
        if (x < 0 || x >= MAX_X || y < 0 || y >= MAX_Y) return;
        Room2_screen[y][x] = c;   // שימי לב: row = y, col = x
    }

};
