#pragma once

#include <iostream>
#include <windows.h>  
#include "utils.h"
#include "Direction.h"

// Colors
constexpr int BLACK = 0;
constexpr int DARKGREEN = 2;
constexpr int DARKRED = 4;
constexpr int GOLD = 6;
constexpr int WHITE = 7;
constexpr int GREY = 8;
constexpr int BLUE = 9;
constexpr int GREEN = 10;
constexpr int CYAN = 11;
constexpr int RED = 12;
constexpr int PURPLE = 13;
constexpr int YELLOW = 14;
constexpr int GREENBWHITE = 47;
constexpr int REDBWHITE = 79;






class Point {
	int x = 1, y = 1;
	int diff_x = 1, diff_y = 0;
	char ch = 'S';
	int color=WHITE;
	int dark_color = BLACK;
	bool light = true;
	
public:
	Point() {}
	Point(int x1, int y1, int diffx, int diffy, char c) {
		x = x1;
		y = y1;
		diff_x = diffx;
		diff_y = diffy;
		ch = c;
		if (getRoomLight()==false)//if current room mode is dark
		{
			light = false;
		}
	}

	Point(int x1, int y1, int diffx, int diffy, char c, int currcolor) {
		x = x1;
		y = y1;
		diff_x = diffx;
		diff_y = diffy;
		ch = c;
		color = currcolor;
		if (getRoomLight()==false)//if current room mode is dark
		{
			light = false;
		}
	}


	void setColorPlayer(int c) { color = c; }
	int getColor() const { return color; }

	void setLightPoint() { light = true; }
	void setDarkPoint() { light = false; }
	int getLight() const { return light ; }

	void draw(char c) const;


	void draw()const {draw(ch);}

	void move();
	void setDirection(Direction dir); 
	Direction getDirection();
	int getX() const {
		return x;
	}
	int getY() const {
		return y;
	}
	int getDiffX() const { return diff_x; }
	int getDiffY() const { return diff_y; }
	void setX(int newX) { x = newX; }
	void setY(int newY) { y = newY; }

};

