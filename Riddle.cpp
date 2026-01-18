#include "Riddle.h"
#include <cstring>



Riddle::Riddle(const Point& point, const char q[], const char opts[4][80], int ans)
    : p(point), answer(ans)
{
    // העתקת השאלה
    strncpy_s(question, q, 79);
    question[79] = '\0'; // הבטחת סיום במחרוזת

    // העתקת האפשרויות
    for (int i = 0; i < 4; i++) {
        strncpy_s(options[i], opts[i], 79);
        options[i][79] = '\0';
    }
}

//draw riddle
void Riddle::draw() const 
{
    if (!Solved)
    {
        if (getGameColor())
        {
            setColor(color);
        }
        p.draw('?');
        setDefaultColor();
    }
}

//check answer
bool Riddle::checkAnswer(int playerAnswer)
{
    if (playerAnswer == answer) 
    {
        
        return true;
    }
    return false;
  
}


void Riddle::showAtPos(const Point& startPos) const {
    if (getGameColor()) {
        setColor(color);
    }

    int x = startPos.getX();
    int y = startPos.getY();

    gotoxy(x, y);
    std::cout << "--- RIDDLE ---" << std::string(10, ' '); // כותרת

    gotoxy(x, y + 1);
    std::cout << question << std::string(5, ' '); // השאלה

    gotoxy(x, y + 2);
     // הדפסת האפשרויות אחת מתחת לשניה או בשורות
    for (int i = 0; i < 4; i++) {
           std::cout << (i + 1) << ". " << options[i] << "   ";
        }


    setDefaultColor();
}
//
//void Riddle::clearAtPos(const Point& startPos) const {
//    int x = startPos.getX();
//    int y = startPos.getY();
//    // ניקוי 6 שורות (כותרת + שאלה + 4 תשובות)
//    for (int i = 0; i < 6; i++) {
//        gotoxy(x, y + i);
//        std::cout << std::string(75, ' ');
//    }
//}
//
////print riddle at the top of the screen
//void Riddle:: showAtTop() const {
//    if (getGameColor())
//    {
//        setColor(color);
//    }
//    gotoxy(3, 1); //top line
//    std::cout << "ANSWER THE RIDDLE: " << std::endl;
//    gotoxy(3, 2);
//    std::cout << question << std::endl;
//    gotoxy(3, 3);
//    for (int i = 0; i < 4; i++) {
//        std::cout << (i + 1) << ". " << options[i] << "   ";
//    }
//    std::cout << std::endl << std::endl;
//    setDefaultColor();
//}

//clear riddle from the screen
void Riddle::clearAtPos(const Point& startPos) const {
    int x = startPos.getX();
    int y = startPos.getY();
    for (int i = 0; i < 3; i++) { // ניקוי רק של מה שהדפסנו
        gotoxy(x, y + i);
        std::cout << std::string(75, ' ');
    }
}
