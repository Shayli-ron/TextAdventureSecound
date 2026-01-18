#include "Room1.h"
#include "Utils.h"
#include <iostream>

using std::cout, std::endl;

Room1::Room1() {
    //==========
    setRoomLight(false);
    //==========
    //keys in room1
    keys[0] = Key(Point(30, 19, 0, 0, 'K'));
    keys[1] = Key(Point(10, 8, 0, 0, 'K'));
    numKeys = 2;

    //doors in room1
    doors[0] = Door(Point(69, 19, 0, 0, '1'), 1, 1,0,0); // דלת שמובילה לחדר 2
    numDoors = 1;

    //swithces in room1
    switches[0] = Switch(Point(12, 9, 0, 0, '\\'));
    switches[1] = Switch(Point(47, 17, 0, 0, '\\'));
    numSwitches = 2;

    //bombs in room1
    bombs[0] = Bomb(Point(38, 13, 0, 0, '@'), 3);
    bombs[1] = Bomb(Point(36, 9, 0, 0, '@'), 3);
    bombs[2] = Bomb(Point(76, 8, 0, 0, '@'), 3);
    bombs[3] = Bomb(Point(76, 9, 0, 0, '@'), 3);
    numBombs = 4;

    //------------Spring------------------//
    springs[0] = Spring(Point(3, 19, 0, 0, 'S'), Direction::RIGHT, 3);//הייתה בעיה כשיוצר ומעתיק את המערך לתוך ספינגס אז יצרתי אותו ישירות שם
    springs[1] = Spring(Point(60, 8, 0, 0, 'S'), Direction::DOWN, 3);//הייתה בעיה כשיוצר ומעתיק את המערך לתוך ספינגס אז יצרתי אותו ישירות שם
    numSprings = 2;
    //----------------------------

    torches[0] = Torch(Point(3, 8, 0, 0, '!'));
    numTorches = 1;

    

    //Q1
    const char opts0[4][80] = { "2", "3", "4", "467" };
    const char* q0 =  "1+2=?";
    riddles[0] = Riddle(Point(75, 11, 0, 0, '?'),q0,opts0,2);
    //Q2
    const char opts1[4][80] = { " Australia ", " Canada ", " New Zealand ", " France " };
    const char* q1 = "Which country lets you register  a car with an ocean adress? ";
    riddles[1] = Riddle(Point(76, 11, 0, 0, '?'), q1, opts1, 3);

    numRiddle = 2;
}




void Room1::draw() const {
    cls();
    
    for (int i = 0; i < MAX_Y; i++)
    {
        for (int j = 0; j < MAX_X; j++)
        {
            char toPrint = Room1_screen[i][j];
            if ((!getRoomLight()) && (toPrint == 'W' || toPrint == 'w' ||toPrint == '*'))
            {
                setColor(BLACK);
                cout <<toPrint;
                setDefaultColor();
            }
            else
            {
                cout << toPrint;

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

char Room1::getCharAt(const Point& p) const {
    return Room1_screen[p.getY()][p.getX()];
}
