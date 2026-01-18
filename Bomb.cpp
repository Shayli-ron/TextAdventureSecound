#include "Bomb.h"
#include "Room.h"   // חובה! אחרת Room הוא incomplete type
#include "Player.h"

void Bomb::draw() const
{
    if (!collected && !active)
    {
        if (getGameColor())
        {
            setColor(color);
        }
        p.draw('@');
        setDefaultColor();
    }
    /*if (active)
    {
        if (getGameColor())
        {
            setColor(color);
        }
        p.draw('B');
        setDefaultColor();
    }*/

}

void Bomb::setPointBomb(Point newpoint)
{
    p = newpoint;
    collected = false;
    active = true;
    //gotoxy(p.getX(), p.getY());
    //std::cout << 'B';   // draw the active bomb



}


void Bomb::tick(Room& room, Player& otherPlayer, Player& firstPlayer)
{
    if (!active || exploded) return;

    DWORD now = GetTickCount();
    if (now - lastTime < 1000)  // חכה שנייה
        return;

    lastTime = now;

    //הדפסת הספירה לאחור מעל הפצצה
    gotoxy(p.getX(), p.getY());
    if (getGameColor())
    {
        setColor(color);
    }
    std::cout << timer << endl;
    setDefaultColor();

    timer--;


    if (timer <= 0) {
        gotoxy(p.getX(), p.getY());
        std::cout << ' ' << endl;
        explode(room, otherPlayer, firstPlayer);
        exploded = true;
        active = false;
    }
}

void Bomb::explode(Room& room, Player& otherPlayer, Player& firstPlayer)
{
    exploded = true;
    active = false;
    collected = true;
    // מוחק את ציור הפצצה
    gotoxy(p.getX(), p.getY());
    std::cout << ' ';

    // מדפיס BOOM
    gotoxy(p.getX(), p.getY());
    std::cout << "BOOM!";
    Sleep(100);
    gotoxy(p.getX(), p.getY());
    std::cout << "     ";

    /////////////////////////////////////////////////


    //  משמיד קירות ברדיוס ומוריד חיים לשחקנים
    for (int y = -radius; y <= radius; y++) {
        for (int x = -radius; x <= radius; x++) {

            int ax = p.getX() + x;
            int ay = p.getY() + y;

            Point checkp = Point(ax, ay, 0, 0, ' ');
            if (room.isWall(checkp)) {
                room.destroyWall(checkp);
            }
            if (firstPlayer.getPosition().getX() == ax && firstPlayer.getPosition().getY() == ay)
            {
                firstPlayer.reduceLife();
                firstPlayer.drawLife(Point(3, Room::MAX_Y - 2, 0, 0, ' '));
            }
            if (otherPlayer.getPosition().getX() == ax && otherPlayer.getPosition().getY() == ay)
            {

                otherPlayer.reduceLife();
                otherPlayer.drawLife(Point(20, Room::MAX_Y - 2, 0, 0, ' '));
            }
        }
    }
}

void Bomb::activate() {
    active = true;
    exploded = false;
    lastTime = GetTickCount();  // אפס את טיימר הריצה
    timer = 5;                  // איפוס סופר החזרה
}