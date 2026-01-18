#pragma once

void gotoxy(int x, int y);
void hideCursor();
void cls();
void setColor(int Color);
void setDefaultColor();
void setGameColor(bool game_Color);
bool getGameColor();

void setRoomLight(bool Room_light);
bool getRoomLight();


void setRiddleIndex(int newIndex);
void resetRiddleIndex();
int getRiddleIndex();
//static void setRiddleIndex(int newIndex);
//static void resetRiddleIndex();
//
//static int getRiddleIndex();


 //bool COLOR_GAME = false;

