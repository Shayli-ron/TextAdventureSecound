#include <windows.h>
#include <iostream>
#include <conio.h>
#include "Keys.h"
#include "Game.h"
#include "Utils.h"

#include <fstream>
#include <string>



// מערכי מקשים סטטיים
static char keys1[7] = "WDXASE";  // כולל \0
static char keys2[7] = "ILMJKO";  // כולל \0

Game::Game()
    : room(),
    player1(Point(3, 9, 0, 0, '$'), keys1, room),
    player2(Point(4, 9, 0, 0, '&'), keys2, room)
    
{
    needToRedraw = 1;
}

void Game::setRedraw() {
    needToRedraw = !needToRedraw;
}

//check if players at door and can be open
bool Game::isPlayersOnDoor()
{
    bool isPlayer1OnDoor = false;
    bool isPlayer2OnDoor = false;
    isPlayer1OnDoor = (player1.getPosition().getX() == room.doors[0].getPosition().getX()) && (player1.getPosition().getY() == room.doors[0].getPosition().getY());
    isPlayer2OnDoor = (player2.getPosition().getX() == room.doors[0].getPosition().getX()) && (player2.getPosition().getY() == room.doors[0].getPosition().getY());

    return(isPlayer1OnDoor && isPlayer2OnDoor);
}




void Game::setColorGame(bool iscolor)
{
    if (iscolor)
    {
        useColorinGame = TRUE;
    }
    else
    {
        useColorinGame = FALSE;
    }
}


void Game::newGame()
{
    cls();
    //load first room
    if (!room.load(1)) {
        std::cout << "Error: Load room" << std::endl;
        _getch();
        return;
    }

    //find L position
    Point Lpos = room.findL();
    if (Lpos.getX() == -1) {
        cls();
        std::cout << "Error: Base 'L' not found!" << std::endl;
        _getch();
        return;
    }

    //find players pos in txt and place them in that coords
    Point p1Start = room.findPlayerStart('$');
    Point p2Start = room.findPlayerStart('&');
    player1.resetPosition(p1Start);
    player2.resetPosition(p2Start);
    //set color 
    if (useColorinGame)
    {
        player1.color(RED);
        player2.color(BLUE);

    }
    // draw room and players
    room.draw();
    player1.draw();
    player2.draw();

    //while we dont exit
    while (true) {
        bool toExit = false;

        //check if need to draw new room
        if (needToRedraw) {
            room.draw(); 
            player1.draw();
            player2.draw();
            setRedraw();
        }
        
        
        //player moves
        player1.move(player2);
        player2.move(player1);
        
        // עדכון תחתית המסך עם סטטוס השחקנים
        if (useColorinGame)
        {
            setColor(RED);
        }


        printPlayerStatus(player1, Lpos.getX(), Lpos.getY(), RED, 1);
        printPlayerStatus(player2, Lpos.getX() + 25, Lpos.getY(), BLUE, 2);

        // בדיקה אם נגמרו החיים לאחד השחקנים
        if (player1.getLife() <= 0 || player2.getLife() <= 0) {
            showGameOver(); // מציג את קובץ הטקסט ומחכה ל-Y
            return;        // יוצא מ-newGame וחוזר לתפריט הראשי (Main Menu)
        }

        // בדיקה אם כל הדלתות פתוחות
        bool allDoorsOpen = true;
        
        for (int i = 0; i < room.doors.size(); ++i) {
            if (!room.doors[i].canOpen()) {
                allDoorsOpen = false;
                room.doors[i].setColorDoor(REDBWHITE);
                break; // מספיק אחת סגורה כדי לעצור
            }
            else
            {
                room.doors[i].setColorDoor(GREENBWHITE);
            }
        }


        // שורה 2: האם הדלת פתוחה או סגורה (במקום 58, 6)
        Point mPos = room.getMenuPos(); // המיקום של ה-M מהקובץ
        Point rpos = room.getRPos();
        // שורה 1: הודעת ה-ESC (במקום 56, 1)
        gotoxy(mPos.getX(), mPos.getY());
        if (getGameColor()) setColor(GREY);
        std::cout << " | Press ESC For Pause ";

        // שורה 2: האם הדלת פתוחה או סגורה (במקום 58, 6)
        gotoxy(mPos.getX(), mPos.getY() + 1);
        if (getGameColor()) setColor(PURPLE);
        if (allDoorsOpen) std::cout << " THE DOOR IS OPEN !  ";
        else              std::cout << " THE DOOR IS CLOSED  ";

        // שורות 3-5: דרישות החדר (במקום 65, MAX_Y-4)
// נדפיס אותן אחת מתחת לשניה
        for (int i = 0; i < room.doors.size(); ++i) {
            if (getGameColor()) setColor(PURPLE);

            gotoxy(mPos.getX(), mPos.getY() + 2);
            std::cout << " keys      " << room.doors[i].getKeysInserted() << "/" << room.doors[i].getrequiredKeys() << "    ";

            gotoxy(mPos.getX(), mPos.getY() + 3);
            std::cout << " switches  " << room.doors[i].getopenSwitches() << "/" << room.doors[i].getrequireSwitches() << "    ";

            gotoxy(mPos.getX(), mPos.getY() + 4);
            std::cout << " answers   " << room.doors[i].getcurrectAnswers() << "/" << room.doors[i].getrequireAnswers() << "    ";
        }
        setDefaultColor();

    
        Point tPos = room.getTimerPos(); // וודא שיש getter ל-timerPos ב-Room.h
        if (tPos.getX() != 0 || tPos.getY() != 0) {
            gotoxy(tPos.getX(), tPos.getY());
            int timeLeft = room.getRemainingTime();

            if (timeLeft <= 5) setColor(RED); // אופציונלי: צבע אדום כשיש מעט זמן
            else setColor(YELLOW);

            std::cout << "Time: " << timeLeft << "   ";
            setDefaultColor();
        }
        // מעבר לחדר הבא אם צריך
        if (allDoorsOpen&& isPlayersOnDoor()) {
            int elapsed = room.getElapsedTime();
            int timeLeft = room.getRemainingTime();

            // 1. בדיקת עונש - הטיימר הגיע לאפס (עברו יותר מ-30 שניות)
            if (timeLeft <= 0) {
                player1.reduceLife();
                player2.reduceLife();
                player1.addScore(-3);
                player2.addScore(-3);
            }
            // 2. בדיקת בונוס - עברו בתוך פחות מחצי מהזמן (פחות מ-15 שניות)
            else if (elapsed <= room.getINITIAL_TIMETime()/2) {
                player1.addScore(2);
                player2.addScore(2);
            }

            cls();
            room.nextRoom(); // Room מנהל איזה חדר להפעיל
            int currNumRoom = room.getNumRoom();
            // אם הגענו לסוף המשחק (9)
           /* if (currNumRoom == 9) {
                toExit = TRUE;
                break;
            }*/

            // בדיקה אם הגענו למסך סיום
            if (currNumRoom == 9) {
                room.draw(); // מצייר את RoomFinal.txt
                if (useColorinGame) setColor(GOLD);

                // כאן נחכה ללחיצה על B כדי לצאת לתפריט
                while (true) {
                    if (_kbhit()) {
                        char key = _getch();
                        if (key == 'B' || key == 'b') break;
                    }
                }
                toExit = true;
                break; // יוצא מלולאת המשחק
            }

            //find L position
            Point Lpos = room.findL();
            if (Lpos.getX() == -1) {
                cls();
                std::cout << "Error: Base 'L' not found!" << std::endl;
                _getch();
                return;
            }

            // 2. הצבת שחקנים לפי הקובץ החדש שנטען (במקום ה-switch case הישן!)
            Point p1Start = room.findPlayerStart('$');
            Point p2Start = room.findPlayerStart('&');

            player1.resetPosition(p1Start);
            player2.resetPosition(p2Start);

            // 3. ניקוי הלוח מהסימנים
            room.setCharAt(' ', p1Start.getX(), p1Start.getY());
            room.setCharAt(' ', p2Start.getX(), p2Start.getY());
            if (toExit)//exit after win
            {
                break;
            }
            // 4. ציור מחדש של הכל
            room.draw();
            if (useColorinGame) {
                player1.color(RED);
                player2.color(BLUE);
            }
            player1.draw();
            player2.draw();
            }
        // קלט מהשחקנים
        if (_kbhit()) {
            char key = _getch();
            if (key == Keys::ESC) {
                //print esc+H message
                gotoxy(56, 2);
                if (getGameColor())
                {
                    setColor(GREY);
                }
                gotoxy(mPos.getX(), mPos.getY());
                std::cout << " | Press H/h For Menu ";
                setDefaultColor();//set to white
                key = _getch();
                if (key == 'H' || key == 'h') break;
                else
                {
                    gotoxy(56, 2);
                    std::cout << "                      ";
                }
            }
            else {
                player1.handleKeyPressed(key);
                player2.handleKeyPressed(key);
            }
        }


        Sleep(100);
    }

    cls();
}
         


void Game::printPlayerStatus(Player& player, int startX, int startY, int color, int playerNumber) {
    if (useColorinGame) {
        setColor(color);
    }

    // שם השחקן
    gotoxy(startX, startY);
    std::cout << (playerNumber == 1 ? "Player1" : "Player2") << "  "; // רווחים לביטחון

    // מה השחקן מחזיק
    gotoxy(startX + 8, startY);
    std::cout << "Holding: ";
    if (!player.isHolding()) std::cout << "None  ";
    else if (player.getKeyHolding()) std::cout << "Key   ";
    else if (player.getBombHolding()) std::cout << "Bomb  ";
    else if (player.getTorchHolding()) std::cout << "Torch ";

    // מהירות וניקוד
    gotoxy(startX, startY + 1);
    // הוספת רווחים בסוף כדי למחוק מספרים קודמים (למשל אם הניקוד ירד מ-10 ל-9)
    std::cout << "Speed: " << player.getSpeed()
        << " | Score: " << player.getScore() << "    ";

    // חיים - כאן הבעיה העיקרית
    gotoxy(startX, startY + 2);
    std::cout << "Life: |";
    int currentLife = player.getLife();
    for (int i = 0; i < currentLife; i++) {
        std::cout << "*";
    }
    std::cout << "|";

    // --- הפתרון לשאריות הלבנות/כפולות ---
    // הדפסת רווחים כדי למחוק את הכוכביות הישנות שהיו בחיים הקודמים
    // נניח שהמקסימום חיים הוא 5, נדפיס מספיק רווחים ליתר ביטחון
    std::cout << "      ";

    setDefaultColor();
}
       




void Game::showGameOver() {
    cls(); // ניקוי מסך
    std::ifstream file("RoomsScreen/gameoverScreen.txt");
    if (file.is_open()) {
        std::string line;
        while (std::getline(file, line)) {
            std::cout << line << std::endl;
        }
        file.close();
    }
    else {
        // גיבוי למקרה שהקובץ לא נמצא
        std::cout << "GAME OVER! (No life remaining)" << std::endl;
        std::cout << "Press Y to return to menu..." << std::endl;
    }

    // לולאת המתנה ללחיצה על Y או y
    char key = 0;
    while (std::tolower(key) != 'y') {
        if (_kbhit()) {
            key = _getch();
        }
    }
}

