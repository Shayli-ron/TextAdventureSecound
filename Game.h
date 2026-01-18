  #pragma once
#include "Room.h"
#include "Player.h"

class Game {
    Room room; // מנהל את החדרים
    int needToRedraw = 1;

public:
    Player player1;
    Player player2;
    bool useColorinGame = false;
    Game();

    void setColorGame(bool iscolor);

    void newGame();
    void printPlayerStatus(Player& player, int startX, int startY, int color, int playerNumber);
    void showGameOver();
    void setRedraw();
    bool isPlayersOnDoor();

    
};
