#include "Instructions.h"
#include <iostream>
#include <conio.h>
#include "Utils.h"

void printInstructions(bool useColor) {
    cls();
    setDefaultColor();
    if (useColor)
    {
        setColor(9);//set to blue
    }
    std::cout <<
        "################################################################################\n"
        "#______________________________________________________________________________#\n"
        "#                                INSTRUCTIONS                                  #\n"
        "#______________________________________________________________________________#\n"
        "# Players: $ = P1   & = P2                                                     #\n"
        "#______________________________________________________________________________#\n"
        "# Movement: P1: W A X D (S=stay)  E - dispose                                  #\n"
        "#           P2: I J M L (K=stay)  O - dispose                                  #\n"
        "#______________________________________________________________________________#\n"
        "# Collect/Dispose: P1=E   P2=O                                                 #\n"
        "#______________________________________________________________________________#\n"
        "# Elements: @ Bomb   K Key   W Wall                                            #\n"
        "#______________________________________________________________________________#\n"
        "#                                                                              #\n"
        "# Bomb: explodes after 5 cycles, destroys walls/objs                           #\n"
        "# Key: opens doors, disappears after use                                       #\n"
        "# Wall: blocks movement                                                        #\n"
        "# Riddle (?): must solve to pass                                               #\n"
        "# Door (1-9): needs keys/switches to open                                      #\n"
        "# Switch (/\\): toggle to open doors                                            #\n"
        "# Obstacle (*): blocks movement                                                #\n"
        "#                                                                              #\n"
        "#______________________________________________________________________________#\n"
        "#                     Press any key to return to menu...                       #\n"
        "################################################################################\n";
    _getch();
    cls();
}
