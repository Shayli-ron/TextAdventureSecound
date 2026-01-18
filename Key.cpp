#include "Key.h"


void Key::drop()
{
    collected = false;
    if (!getRoomLight())
    {
        p.setDarkPoint();
    }
}

void Key::setPointKey(Point newpoint)
{ 
    p = newpoint;
    drop();
    draw();
}

void::Key::draw()const
{
    if (!collected)
    {
        if (getGameColor())
        {
            setColor(color);
        }
        p.draw('K');
        setDefaultColor();
    }
}
