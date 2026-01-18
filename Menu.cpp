#include "Menu.h"
#include "Utils.h"
#include <iostream>
#include <windows.h>

	
void Menu::draw(bool color) const {
	cls();
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    for (size_t i = 0; i < MAX_Y; ++i) {

        if (color) {
            SetConsoleTextAttribute(hConsole, 9); // Blue
        }
        else {
            SetConsoleTextAttribute(hConsole, 7); // Default 
        }

        cout << Menu_screen[i] << endl;
    }

    // reset color
    SetConsoleTextAttribute(hConsole, 7);
    cout.flush();



}
