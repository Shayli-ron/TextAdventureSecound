#include "Point.h"


void Point::draw(char c) const
{
	
	if ((light==false) && (c != '!'))//if dark room and not torch so change to black
	{
		setColor(BLACK);
	}
	if (c == '&' || c=='$')//if this is player than colored him
	{
		setColor(color);
	}
	gotoxy(x, y);
	std::cout << c;
	setDefaultColor();
	
}

void Point::move() {
	x = (x + diff_x ) ;
	y = (y + diff_y ) ;
}

void Point::setDirection(Direction dir)
{
	switch (dir) {
	case Direction::UP:
		diff_x = 0;
		diff_y = -1;
		break;
	case Direction::RIGHT:
		diff_x = 1;
		diff_y = 0;
		break;
	case Direction::DOWN:
		diff_x = 0;
		diff_y = 1;
		break;
	case Direction::LEFT:
		diff_x = -1;
		diff_y = 0;
		break;
	case Direction::STAY:
		diff_x = 0;
		diff_y = 0;
		break;
	}
}

//return point direction
Direction Point::getDirection()
{
	if ((diff_x > 0) && (diff_y == 0))
		return Direction::RIGHT;
	if ((diff_x < 0) && (diff_y == 0))
		return Direction::LEFT;
	if ((diff_x == 0) && (diff_y < 0))
		return Direction::UP;
	if ((diff_x == 0) && (diff_y > 0))
		return Direction::DOWN;
	return Direction::STAY;

}