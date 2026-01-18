#include "Utils.h"
#include <iostream>
#include "Room2.h"

using std::cout, std::endl;

Room2::Room2() {
    setRoomLight(true);
    // keys in room1
    keys[0] = Key(Point(5, 8, 0, 0, 'K'));
    keys[1] = Key(Point(44, 14, 0, 0, 'K'));
    keys[2] = Key(Point(18, 9, 0, 0, 'K'));
    keys[3] = Key(Point(28, 13, 0, 0, 'K'));
    keys[4] = Key(Point(5, 15, 0, 0, 'K'));
    keys[5] = Key(Point(39, 17, 0, 0, 'K'));
    numKeys = 6;

    //doors in room1
    doors[0] = Door(Point(3, 19, 0, 0, '2'), 2, 4, 3, 1); // דלת שמובילה לחדר 3
    numDoors = 1;

    // swithces in room1
    switches[0] = Switch(Point(7, 8, 0, 0, '\\'));
    switches[1] = Switch(Point(42, 9, 0, 0, '\\'));
    switches[2] = Switch(Point(27, 19, 0, 0, '\\'));
    numSwitches = 3;

    //bombs in room1
    bombs[0] = Bomb(Point(5, 13, 0, 0, '@'), 3);
    bombs[1] = Bomb(Point(38, 19, 0, 0, '@'), 3);
    bombs[2] = Bomb(Point(32,14, 0, 0, '@'), 3);
    bombs[3] = Bomb(Point(76, 9, 0, 0, '@'), 3);
    bombs[4] = Bomb(Point(70, 13, 0, 0, '@'), 3);
    numBombs = 5;

    //Q1
    const char opts0[4][80] = { "Argentina", "France", "Brazil", "Germany" };
    const char* q0 = "Which team won the 2022 FIFA World Cup?";
    riddles[0] = Riddle(Point(68, 14, 0, 0, '?'), q0, opts0, 1);
   
    numRiddle = 1;
}


void Room2::draw() const {
    cls();
    
    for (int i = 0; i < MAX_Y; i++)
    {
        for (int j = 0; j < MAX_X; j++)
        {
            if ((!getRoomLight()) && (Room2_screen[i][j] == 'W' || Room2_screen[i][j] == 'w'))
            {
                setColor(BLACK);
                cout << Room2_screen[i][j];
                setDefaultColor();
            }
            else
            {
                cout << Room2_screen[i][j];

            }
        }
        cout << endl;
        //cout << Room1_screen[i] << endl;
    }

    //draw keys
    for (int i = 0; i < numKeys; i++)
        keys[i].draw();

    //draw doors
    for (int i = 0; i < numDoors; i++)
        doors[i].draw();

    //draw switchws
    for (int i = 0; i < numSwitches; i++)
        switches[i].draw();

    //draw bombs
    for (int i = 0; i < numBombs; i++)
        bombs[i].draw();

    //draw riddles
    for (int i = 0; i < numRiddle; i++)
        riddles[i].draw();
    //draw springs
    for (int i = 0; i < numSprings; i++)
        springs[i].draw();

    //draw torches
    for (int i = 0; i < numTorches; i++)
        torches[i].draw();
}

char Room2::getCharAt(const Point& p) const {
    return Room2_screen[p.getY()][p.getX()];
}
