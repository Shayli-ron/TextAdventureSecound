#include "Player.h"
#include "Utils.h"
#include <cctype>
#include <cstring>
#include <conio.h>

// Constructor 
Player::Player(const Point& point, const char(&the_keys)[7], Room& the_room)
    : room(the_room)
{
    p = point;
    std::memcpy(keys, the_keys, 7 * sizeof(keys[0])); // כולל \0
}

//draw player on screen
void Player::draw() {
    p.draw();
}


//player move
void Player::move(Player& otherPlayer) {
    //iteration for speed movement(i speed is i movement at one move time
    for (int j = 0; j < speed; j++) {
        Point next = p;
        //original direction
        if (j==0)
        {
            if (isSpringActive)
            {
                //if the player direction not the same or opposite dir than the spring so move to this direction
                if (p.getDirection() == oppositeDir(springActiveDir)) {
                    next.setDirection(Direction::STAY); // existing Point logic

                }
            }
            next.move(); 
        }
        //spring direction if activate
        else if (isSpringActive)
        {
            //move to spring direction
            next.setDirection(springActiveDir);
            next.move(); // existing Point logic
        }
        else {
            next.move();
        }

       
        next.setDirection(p.getDirection());
        int currDuration = 0;

        //--------------spring----------------
        for (int i = 0; i < room.springs.size(); ++i) {
            Spring& spring = room.springs[i];

            // אם כבר יש קפיץ פעיל – מתעלמים מכל האחרים
            if (activeSpring && (&spring != activeSpring))
                continue;

            Point head = spring.getHeadPosition();
     
            if (!activeSpring &&
                next.getX() == head.getX() &&
                next.getY() == head.getY())
            {
                //isTouchSpring = true;
                activeSpring = &spring;
            }

            //if the next move is on spring head 
            if (activeSpring == &spring && !isSpringActive &&
                tryCompressSpring(spring, next))
            {
                spring.compress();
                springActiveDir = spring.getDirection();
                break;
            }

            else {
                //if player is on spring and change direction- so activate it
                if (activeSpring == &spring &&
                    !isSpringActive &&
                    oppositeDir(getDirection()) != spring.getDirection())
                {
                    speed = activeSpring->releaseSpeed();
                    duration = activeSpring->releaseDuration();
                    spring.reset();
                    head = spring.getHeadPosition();
                    
                    if (getDirection() == spring.getDirection() || getDirection() == Direction::STAY) {
                        Point newSetPoint = getSpringForPlayer(head.getX(), head.getY(), spring.getDirection());
                        next.setX(newSetPoint.getX());
                        next.setY(newSetPoint.getY());
                        next.setDirection(spring.getDirection());
                    }
                    else {
                        Point newSetPoint = getSpringForPlayer(head.getX(), head.getY(), spring.getDirection());
                        next.setX(newSetPoint.getX());
                        next.setY(newSetPoint.getY());
                    }
                    //isTouchSpring = false;
                    spring.draw();
                    isSpringActive = true;
                }
            }
        }
        //End spring


        //Player Collition
        // check if the players are at the same point
        if (next.getX() == otherPlayer.getPosition().getX() &&
            next.getY() == otherPlayer.getPosition().getY())
        {
            // רק אם לשחקן הזה יש קפיץ פעיל
            if (isSpringActive && duration > 0)
            {
                // אם לשחקן השני אין עדיין את אותה מהירות
                if (otherPlayer.getSpeed() != speed)
                {
                    otherPlayer.setSpeed(speed);
                    otherPlayer.setDirection(activeSpring->getDirection());
                    //otherPlayer.setDirection(getDirection());
                    // הכי חשוב: אותו זמן שנשאר לשחקן הראשון
                    otherPlayer.setDuration(duration);
                    // מסמנים שגם השני "בתוך בוסט"
                    otherPlayer.setSpringShared(true);
                }
            }
        }



       
        //--------------Obstacle----------------

        // מוצאים את כל האובסטיקל
        if (room.getCharAt(next) == '*') {

            // מוצאים את כל האובסטיקל
            auto cells = Obstacle::findConnectedObstacle(
                next.getX(), next.getY(), room);

            int obstacleSize = cells.size();

            bool meTouch = isTouchingObstacle(cells);
            bool otherTouch = otherPlayer.isTouchingObstacle(cells);

            Direction myDir = getDirection();
            Direction otherDir = otherPlayer.getDirection();

            bool canPush = false;

            // שני שחקנים דוחפים
            if (meTouch && otherTouch) {

                // חייבים אותו כיוון
                if (myDir == otherDir) {

                    int totalForce = speed + otherPlayer.speed;

                    if (totalForce >= obstacleSize) {
                        canPush = true;
                    }
                }
            }
            // רק שחקן אחד דוחף
            else if (meTouch && !otherTouch) {

                if (speed >= obstacleSize) {
                    canPush = true;
                }
            }

            // אם אפשר לדחוף – מזיזים עד שנתקע
            if (canPush) {
                if (Obstacle::canMoveObstacle(cells, myDir, room)) {
                    Obstacle::moveObstacle(cells, myDir, room);
                }

                // השחקן נתקע ליד האובסטיקל
                next = p;
            }
            else {
                // אי אפשר לדחוף
                next = p;
            }
        }
        ///////////////////////////////////////////////////////////////////////////////////////////////////////

        // מוצאים את כל האובסטיקל
        if (room.getCharAt(next) == '*') {

            // מוצאים את כל האובסטיקל
            auto cells = Obstacle::findConnectedObstacle(
                next.getX(), next.getY(), room);

            int obstacleSize = cells.size();

            bool meTouch = isTouchingObstacle(cells);

            bool otherTouch = otherPlayer.isTouchingObstacle(cells);

            Direction myDir = getDirection();
            Direction otherDir = otherPlayer.getDirection();

                // שני שחקנים דוחפים
            if (meTouch && otherTouch) {

                // חייבים אותו כיוון
                if (myDir != otherDir)
                    return; // לא זזים

                int totalForce = speed + otherPlayer.speed;

                if (totalForce < obstacleSize)
                    return; // אין מספיק כוח

                // מזיזים עד שנתקע
                while (Obstacle::canMoveObstacle(cells, myDir, room)) {
                    Obstacle::moveObstacle(cells, myDir, room);
                }

                return; // השחקנים נתקעים ליד האובסטיקל
            }
               //  רק שחקן אחד דוחף
            if (meTouch && !otherTouch) {
            //if (meTouch ) {

                if (speed < obstacleSize)
                    next = p;   // אין מספיק כוח;

                while (Obstacle::canMoveObstacle(cells, myDir, room)) {
                    Obstacle::moveObstacle(cells, myDir, room);
                }

                next = p; // השחקן נתקע ליד האובסטיקל
            }

            // אם רק השחקן השני נוגע – גם לא מזיזים
            next = p;
        }

        
        //---------------------------------------------------------
        // --- RIDDLE LOGIC ---
        bool onRiddle = false;
        bool correctAnswer = false;

        for (int i = 0; i < room.riddles.size(); i++) {
            // בדיקה אם השחקן עומד על חידה שלא נפתרה
            if (checkRiddlePosition(room.riddles[i], next) && (!room.riddles[i].isSolved())) {
                onRiddle = true;

                // שליפת המיקום המדויק שנשמר ב-parseChar בעת טעינת החדר
                Point actualRPos = room.getRPos();

                // הדפסת השאלה במיקום הדינמי (שבו הייתה האות R)
                room.riddles[i].showAtPos(actualRPos);

                char key = ' ';
                while (true) {
                    if (_kbhit()) { // הוספת בדיקה כדי לא "לתקוע" את המערכת
                        key = _getch();
                        if (key >= '1' && key <= '4') {
                            // ניקוי המסך במיקום הדינמי מיד לאחר הלחיצה
                            room.riddles[i].clearAtPos(actualRPos);
                            break;
                        }
                    }
                }

                int currAnswer = key - '0';
                if (room.riddles[i].checkAnswer(currAnswer)) {
                    correctAnswer = true;
                    room.doors[0].addRiddle(); // עדכון הדלת
                    room.riddles[i].TrueAnswer();
                    room.riddles[i].draw(); // ציור ה-'?' מחדש (אם צריך)
                }
                else {
                    correctAnswer = false;
                    p.setDirection(Direction::STAY); // עצירה במקום בטעות
                }
                break; // יציאה מהלולאה לאחר טיפול בחידה
            }
        }
        //// --- RIDDLE LOGIC ---
        //bool onRiddle = false;
        //bool correctAnswer = false;

        //for (int i = 0; i < room.riddles.size(); i++) {
        //    // בדיקה אם השחקן עומד על חידה שלא נפתרה
        //    if (checkRiddlePosition(room.riddles[i], next) && (!room.riddles[i].isSolved())) {
        //        onRiddle = true;

        //        // שליפת המיקום המדויק להדפסה (התו 'R')
        //        Point rpos = room.getRPos();

        //        // הדפסת השאלה במיקום הדינמי במקום בראש המסך
        //        room.riddles[i].showAtPos(rpos);

        //        char key = ' ';
        //        while (true) {
        //            key = _getch();
        //            if (key == '1' || key == '2' || key == '3' || key == '4') {
        //                // ניקוי החידה מהמיקום הדינמי
        //                room.riddles[i].clearAtPos(rpos);
        //                break;
        //            }
        //        }

        //        int currAnswer = key - '0';
        //        if (room.riddles[i].checkAnswer(currAnswer)) {
        //            correctAnswer = true;
        //            room.doors[0].addRiddle(); // הנחה שהדלת הראשונה היא היחידה בחדר
        //            room.riddles[i].TrueAnswer();
        //            room.riddles[i].draw();
        //        }
        //        else {
        //            correctAnswer = false;
        //            p.setDirection(Direction::STAY); // השחקן נשאר במקום אם טעה
        //        }
        //        break;
        //    }
        //}

        //bool onRiddle = false;
        //bool correctAnswer = false;

        ////check if next move is riddle
        //for (int i = 0; i < room.riddles.size(); i++) {
        //    //if the player is next to riddle that has not been solved
        //    //if (checkRiddlePosition(room.riddles[i], next) && (!room.riddles[i].isSolved())) {
        //    if (checkRiddlePosition(room.riddles[i], next) && (!room.riddles[i].isSolved())) {
        //        onRiddle = true;
        //        //print the question to user
        //        room.riddles[i].showAtTop();

        //        char key = ' ';//default char for key
        //        //while user didn't pressed valid answer
        //        while (true) {
        //            key = _getch();
        //            if (key == '1' || key == '2' || key == '3' || key == '4')
        //            {
        //                room.riddles[i].clearRiddleFromScreen();
        //                break;
        //            }
        //        }

        //        int currAnswer = key - '0';
        //        //check if answer correct
        //        if (room.riddles[i].checkAnswer(currAnswer)) {
        //            correctAnswer = true;
        //            //room.doors[i].addRiddle();
        //            room.doors[0].addRiddle();
        //            room.riddles[i].TrueAnswer();
        //            room.riddles[i].draw();
        //        }
        //        
        //        else {
        //            //wrong, than stay at the position 
        //            correctAnswer = false;
        //            p.setDirection(Direction::STAY);
        //        }

        //        break;
        //    }
        //}

        bool isCanMove = true;
        for (int i = 0; i < room.springs.size(); i++)
        {
            //if it is false then cant move
            if (!(isNextIsntSpring(room.springs[i], next)))
            {
                isCanMove = false;
            }
        }

        //check if it is legal to move next point
        // if the player is not step on riddle or answered correct
        if (!onRiddle || correctAnswer) {
            p.draw(' ');
            if (room.canMoveTo(next) && (isCanMove))
                p = next;
        }
        p.draw(); //draw the player(next or same place)

        

        for (int i = 0; i < room.springs.size(); ++i) {
            Spring& spring = room.springs[i];
            spring.draw();
        }
        

        //run through switches
        for (int i = 0; i < room.switches.size(); ++i) {
            if (getPosition().getX() == room.switches[i].getPosition().getX() &&
                getPosition().getY() == room.switches[i].getPosition().getY())
            {
                room.switches[i].toggle();//switch on\off
                if (room.switches[i].isOn()) {
                    /*gotoxy(4, 4);
                    std::cout << "on" << std::endl;*/
                    room.doors[0].addSwitch();
                }
                else {
                    /*gotoxy(6, 4);
                    std::cout << "off" << std::endl;*/
                    room.doors[0].subSwitch();
                }
            }
            room.switches[i].draw();
        }
        // try to pick torches
        for (int i = 0; i < room.torches.size(); i++) {
            pickTorch(room.torches[i]);
            room.torches[i].draw();
        }
        //try to pick bomb
        for (int i = 0; i < room.bombs.size(); i++) {
            pickBomb(room.bombs[i]);
            room.bombs[i].draw();
        }
        // try to pick keys
        for (int i = 0; i < room.keys.size(); i++) {
            pickKey(room.keys[i]);
            room.keys[i].draw();
        }
        // check if on door
        for (int i = 0; i < room.doors.size(); ++i) {
            if (getPosition().getX() == room.doors[i].getPosition().getX() &&
                getPosition().getY() == room.doors[i].getPosition().getY())
            {
                dropAtDoor(room.doors[i]);
            }
        }
        drawUnopenDoors();

        //run over boombs and explode if needed 
        for (int i = 0; i < room.bombs.size(); i++)
        {
            room.bombs[i].tick(room, otherPlayer, *this);
        }

        //check if holding torch, so light the radius of player
        if (torchHolding)
        {
            torchHolding->setPointKey(p);
            torchHolding->illuminate(room);

        }

    }

    springActivate();

    if (duration>0 && !isSpringActive)
    {
        duration--;
        if (duration <= 0)
            speed = 1;
    }

}

//function for key pressed while game
void Player::handleKeyPressed(char key) {
    size_t index = 0;
    for (char k : keys) {
        if (std::tolower(k) == std::tolower(key)) {
            if ((Direction)index == Direction::DISPOSE)
            {
                if (isHolding())//if player is holding item
                {
                    if (keyHolding)//if player is holding key 
                    {
                        dropKey();
                    }
                    else if (bombHolding)
                    {
                        dropBomb();
                    }
                    if (torchHolding)
                    {
                        dropTorch();
                    }
                }
            }
            p.setDirection((Direction)index);
            return;
        }
        ++index;
    }
}

//reset the positions
void Player::resetPosition(const Point& point) {
    p = point;
    keyHolding = nullptr;  // השחקן לא מחזיק יותר מפתח
    torchHolding = nullptr;
    bombHolding = nullptr;
}



//change player color
void Player::color(int currColor)
{
    p.setColorPlayer(currColor);
}


//return if player has item
bool Player::isHolding() {
    if (keyHolding || bombHolding||torchHolding)
        return true;
    return false;
}


//drop key while press dispose
void Player::dropKey() {
    
    keyHolding->setPointKey(p);//set new coords to the key update the key status to not collected
    keyHolding = nullptr;//update key to null
}
// drop key at door (automatically)
void Player::dropAtDoor(Door& door) {
    //if there is key in item
    if (keyHolding) {
        door.addKey();
        keyHolding = nullptr;
        drawUnopenDoors();
        
    }
}
//pickKey automatically when on 
void Player::pickKey(Key& key) {
    if ((!isHolding()) && !(key.isCollected()) &&
        (key.getPosition().getX() == p.getX()) &&
        (key.getPosition().getY() == p.getY()))
    {
        keyHolding = &key;
        key.collect();//change key status to collected
    }
}

//draw the un opened doors
void Player::drawUnopenDoors()
{
    for (int i = 0; i < room.doors.size(); ++i) {
        if (!room.doors[i].canOpen()) {
            //draw the door if it still closed
            room.doors[i].draw();
        }
        else if ((room.doors[i].getPosition().getX() != getPosition().getX()) || (room.doors[i].getPosition().getY() != getPosition().getY()) ) {
            //draw the door if it opened the player is not on it(so the player know where the door)
            room.doors[i].draw();
        }
    }
}

//TORCH FUNCTION
//pickTorch automatically when on 
void Player::pickTorch(Torch& torch) {
    if ((!isHolding()) && !(torch.isCollected()) &&
        (torch.getPosition().getX() == p.getX()) &&
        (torch.getPosition().getY() == p.getY()))
    {
        torchHolding = &torch;
        torch.collect();//change key status to collected
    }
}
//drop Torch
void Player::dropTorch() {

    torchHolding->drop();
    torchHolding->setPointKey(p);//set new coords to the key update the key status to not collected
    torchHolding->illuminate(room);
    torchHolding = nullptr;//update key to null
}

//RIDDLE FUNCTION
//checkRiddle 
bool Player::checkRiddlePosition(Riddle& rid, Point& nextP) {
    return (
        (rid.getPosition().getX() == nextP.getX()) &&
        (rid.getPosition().getY() == nextP.getY()));



}

//BOMB FUNCTION
//pickBomb automatically when on door
void Player::pickBomb(Bomb& bomb) {
    if ((!isHolding()) && !(bomb.isCollected())&&!(bomb.isActive()) &&
        (bomb.getPosition().getX() == p.getX()) &&
        (bomb.getPosition().getY() == p.getY()))
    {
        bombHolding = &bomb;
        bomb.collect();//change key status to collected
    }
}
//drop the bomb function
void Player::dropBomb()
{
    if (!bombHolding)
        return;

    Point dropP = p; // מיקום הפצצה

    // אם מנסים להניח על קיר – לא מניחים אבל כן משחררים את החפץ מהשחקן
    if (room.isWall(dropP)) {
        bombHolding = nullptr;  //חייבים לשחרר אחרת היא תקועה ביד
        return;
    }

    // מניחים פצצה תקינה
    bombHolding->setPointBomb(dropP);
    bombHolding->setCollected(false);
    bombHolding->activate();

    bombHolding = nullptr;
}



//get the player direction
Direction Player::getDirection()
{
    return(p.getDirection());
}

//SPRING FUNCTION
//activate spring
void Player::springActivate()
{
    if (isSpringActive)
    {
        duration--;
        if (duration <= 0)
        {
            speed = 1;
            duration = 0;
            // רק מי שבאמת דורך על קפיץ מאפס קפיץ
            if (isSpringActive)
            {
                isSpringActive = false;
                springActiveDir = Direction::STAY;
                activeSpring = nullptr;
            }
            isSpringShared = false;
        }

    }
}
//check if the player direction is opposite to spring direction and if the current head of spring in the next move
bool Player::tryCompressSpring(Spring& spring, Point next) {
    Point reminedP = spring.getHeadPosition(); //get the last remining point 
    Direction playerdir = getDirection();//get the player direction
    Direction dirSpring = spring.getDirection();//get the spring direction
    if (playerdir != Direction::STAY) {
        if (dirSpring == oppositeDir(playerdir)&& next.getX() == reminedP.getX() && next.getY() == reminedP.getY())
        {
            return true;
        }
    }
    return false;
    
}
//get the opposite direction 
Direction Player::oppositeDir(Direction d) {

    switch (d)
    {
    case Direction::UP:
        return Direction::DOWN;
        break;
    case Direction::RIGHT:
        return Direction::LEFT;
        break;
    case Direction::DOWN:
        return Direction::UP;
        break;
    case Direction::LEFT:
        return Direction::RIGHT;
        break;
    default:
        return Direction::STAY;
    }
}
bool Player::isNextIsntSpring(const Spring& spring, const Point& next) {
    int remined = spring.getReminedSpring();
    Point* cellsSpring = spring.getCellsSpring();
    Direction playerdir = getDirection();//get the player direction
    Direction dirSpring = spring.getDirection();//get the spring direction
    Point head = spring.getHeadPosition();
    //check if it the head of the sprint and
    if (next.getX() == head.getX() &&
        next.getY() == head.getY() && (dirSpring != oppositeDir(playerdir))) {
       
        return false;
        
    }
    for (int i = 0; i < remined; i++) {
        if (next.getX() == cellsSpring[i].getX() && 
            next.getY() == cellsSpring[i].getY()) {
            return false;
        }
    }
    return true;
}


Point Player::getSpringForPlayer(int dx, int dy,Direction dir) {
    switch (dir) {
    case Direction::RIGHT: dx++; break;
    case Direction::LEFT:  dx--; break;
    case Direction::DOWN:  dy++; break;
    case Direction::UP:    dy--; break;
    }
    Point newPos = Point(dx, dy, 0, 0,' ');
    return newPos;
}


bool Player::isTouchingObstacle(const std::vector<Point>& cells) {
    for (const auto& c : cells) {
        if (abs(p.getX() - c.getX()) + abs(p.getY() - c.getY()) == 1)
            //gotoxy(2, 2);
       // std::cout << "touching" << std::endl;
            return true;
    }
    return false;
}