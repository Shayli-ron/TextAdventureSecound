#include "Room.h"
#include "Torch.h"
#include "Utils.h"

void Torch::illuminate(Room& room)
{
    //collected = true;
    //if the room already lighted
    if (getRoomLight())
        return;

    // if not , than lighted the items in radius
    for (int y = -(radius+1); y <= (radius+1); y++) {
        for (int x = -(radius+1); x <= (radius+1); x++) {

            int ax = p.getX() + x;
            int ay = p.getY() + y;

            bool change_to_dark = false;
            int right_border = p.getX() + (radius + 1);;
            int left_border = p.getX()-(radius+1);
            int upper_border = p.getY() - (radius + 1);
            int bottom_border = p.getY() + (radius + 1);
           
            // if it inside room frame
            if (!room.isInside(ax, ay))
                continue;
            
            //if it is on the outer frame of radius the make it dark
            if (ax==right_border || ax==left_border || ay==upper_border || ay== bottom_border)
            {
                //change it to dark again;
                change_to_dark = true;
            }
            if (!collected)//if not collected so dark all
            {
                change_to_dark = true;
            }
            Point check_wall = Point(ax, ay, 0, 0, ' ');
            if (room.getCharAt(check_wall) == 'W' || room.getCharAt(check_wall) == 'w' || room.getCharAt(check_wall) == '*')
            {
                if (change_to_dark)
                {
                    gotoxy(ax, ay);
                    setColor(BLACK);
                    cout<< room.getCharAt(check_wall);
                    setDefaultColor();
                }
                else {
                    gotoxy(ax, ay);
                    setDefaultColor();
                    cout << room.getCharAt(check_wall);
                }

            }
            //run over bombs
            for (int i = 0; i < room.bombs.size();  i++)
            {
                if (room.bombs[i].getPointKey().getX() == ax &&
                    room.bombs[i].getPointKey().getY() == ay)
                {
                    if (change_to_dark)
                    {
                        room.bombs[i].getPointKey().setDarkPoint();
                    }
                    else room.bombs[i].getPointKey().setLightPoint();
                    room.bombs[i].draw();
                }
            }
            //run over doors
            for (int i = 0; i < room.doors.size(); i++)
            {
                if (room.doors[i].getPosition().getX() == ax &&
                    room.doors[i].getPosition().getY() == ay)
                {
                    if (change_to_dark)
                    {
                        room.doors[i].getPointKey().setDarkPoint();
                    }
                    else room.doors[i].getPointKey().setLightPoint();
                    room.doors[i].draw();
                }
            }
            //run over keys
            for (int i = 0; i < room.keys.size(); i++)
            {
                if (room.keys[i].getPosition().getX() == ax &&
                    room.keys[i].getPosition().getY() == ay)
                {
                    if (change_to_dark)
                    {
                        room.keys[i].getPointKey().setDarkPoint();
                    }
                    else room.keys[i].getPointKey().setLightPoint();
                    room.keys[i].draw();
                }
            }
            
            //run over riddles
            for (int i = 0; i < room.riddles.size(); i++)
            {
                if (room.riddles[i].getPosition().getX() == ax &&
                    room.riddles[i].getPosition().getY() == ay)
                {
                    if (change_to_dark)
                    {
                        room.riddles[i].getPointKey().setDarkPoint();
                    }
                    else room.riddles[i].getPointKey().setLightPoint();
                    room.riddles[i].draw();
                }
            }

            //run over switches
            for (int i = 0; i < room.switches.size();  i++)
            {
                if (room.switches[i].getPosition().getX() == ax &&
                    room.switches[i].getPosition().getY() == ay)
                {
                    if (change_to_dark)
                    {
                        room.switches[i].getPointKey().setDarkPoint();
                    }
                    else room.switches[i].getPointKey().setLightPoint();
                    room.switches[i].draw();
                }
            }

            //run over springs
            for (int i = 0; i < room.springs.size(); i++)
            {
                int remaining = room.springs[i].getReminedSpring();
                for (int j = 0; j < remaining; j++)
                {
                    if (room.springs[i].getCellsSpring()[j].getX() == ax &&
                        room.springs[i].getCellsSpring()[j].getY() == ay)
                    {
                        if (change_to_dark)
                        {
                            room.springs[i].getCellsSpring()[j].setDarkPoint();
                        }
                        else room.springs[i].getCellsSpring()[j].setLightPoint();
                        room.springs[i].draw();
                    }
                }
            }

            




        }
    }
    return;
}

void Torch::setPointKey(Point newpoint)
{
    
    p = newpoint;
    //drop();
    if (!collected) {
        draw();
    }
   
}

void::Torch::draw()const
{
    if (!collected)
    {
        if (getGameColor())
        {
            setColor(color);
        }
        p.draw('!');
        setDefaultColor();
    }
    
}
