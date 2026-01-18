#pragma once
#include <iostream>
#include <cstring>
#include <windows.h>

#include "Utils.h"
#include "Point.h"

class Riddle {
	Point p;
	bool Solved = false; // tracks if player solve it 
	char question[80];
	char options[4][80];
	int answer=0;
	bool touched = false;
    int color = CYAN;

public:
    Riddle() {};
    Riddle(const Point& point, const char q[], const char opts[4][80], int ans);

    void draw() const;//draw riddle
    bool checkAnswer(int playerAnswer);
    void showAtPos(const Point& startPos) const;
    void clearAtPos(const Point& startPos) const;
    //check answer

    void TrueAnswer() { Solved = true; }
    bool isSolved() const { return Solved; }
    void setTouched() { touched = true; }
    bool isTouched() const { return touched; } 

    Point& getPointKey() { return p; }
    const Point& getPosition() const { return p; }//get riddle position

    
    //void showAtTop() const;//print riddle at the top of the screen
    void clearRiddleFromScreen() const;//clear the riddle question from top of screen
};