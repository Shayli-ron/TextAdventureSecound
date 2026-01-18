#include "Switch.h"

void Switch::draw() const {

    if (getGameColor())
    {
        setColor(color);
    }
    if (on)
    {
        p.draw('/');
    }
    else
    {
        p.draw('\\');
    }
    setDefaultColor();

}