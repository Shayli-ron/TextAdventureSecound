#include <iostream>
#include <windows.h>
#include <conio.h>

#include "Keys.h"
#include "Menu.h"
#include "Utils.h"
#include "Game.h"
#include "Player.h"
#include "Room.h"
#include "Instructions.h"


int main() {

	hideCursor();//מסתיר את הסמן
    bool useColors = false;

	Menu Menu;
	Menu.draw(useColors);
   
    

    while (true) {
        if (_kbhit()) {
            char key = _getch();
            switch (key)
            {
            case Keys::exit_game:
            {
                break;
            }
            case Keys::start:
            {
                //create new game
                Game game;
                game.setColorGame(useColors);
                game.newGame();
                
                //return to menu
                Menu.draw(useColors);
                break;
            }
            case Keys::instructions:
            {
                printInstructions(useColors);
                Menu.draw(useColors);
                break;
            }
            case '2':
            {
                useColors = !useColors;
                setGameColor(useColors);
                cls();
                Menu.draw(useColors);
                break;
            }
            default:
                break;
            }
            if (key == Keys::exit_game) {
                break;
            }
        }
        Sleep(50);
    }

	
	cls();
}

 
