#include "Room.h"
#include "Utils.h"
#include <fstream>
#include <iostream>
#include <string> 


bool Room::load(int roomNumber) {
    //std::string filename = "RoomsScreen/Room" + std::to_string(roomNumber) + ".txt";
    std::to_string(roomNumber) + ".txt";
    std::string filename = "RoomsScreen/adv-world_0" + std::to_string(roomNumber) + ".screen.txt";

    currentRoomNumber = roomNumber;
    // איפוס טיימר: שומרים את השעה הנוכחית כנקודת התחלה
    startTime = std::time(nullptr);
    // איפוס מיקומים לערכי ברירת מחדל לפני הטעינה מהקובץ
    timerPos = Point(40, 2, 0, 0, ' ');
    menuPos = Point(56, 1, 0, 0, ' ');
    riddlePos = Point(1, 1, 0, 0, ' ');
   /* timerPos = Point(40, 2, 0, 0, ' ');
    menuPos = Point(56, 1, 0, 0, ' ');
    ri*//*ddlePos = Point(1, 1, 0, 0, ' '); */// כאן משתמשים במשתנה המחלקה, לא יוצרים חדש!
    //timerPos = Point(40, 2, 0, 0, ' '); // ברירת מחדל אם לא נמצא T
    ////MMMMM
    //Point menuPos = Point(56, 1, 0, 0, ' '); // ערך ברירת מחדל
    //Point riddlePos = Point(1, 1, 0, 0, ' '); // ערך ברירת מחדל
    loadRiddlesFromFile("RoomsScreen/Riddles.txt");  //  חובה

    if (loadFromFile(filename)) {
        return true;
    }
    return false;
}


// load file function
bool Room::loadFromFile(const std::string& filename) {
    std::ifstream text_file(filename);
    if (!text_file.is_open()) return false;

    setRoomLight(true);
    // clear all vectore from lst room
    keys.clear();
    doors.clear();
    bombs.clear();
    switches.clear();
    riddles.clear();
    springs.clear();
    torches.clear();

    char c;
    int row = 0, col = 0;
    bool first_wall_found = false;

    //reset board from memory
    for (int i = 0; i < MAX_Y; i++) {
        for (int j = 0; j < MAX_X; j++) board[i][j] = ' ';
        board[i][MAX_X] = '\0';
    }

    while (text_file.get(c) && row < MAX_Y) {
        if (c == '\r') continue;
        if (c == '\n') {
            row++;
            col = 0;
            continue;
        }
        if (col < MAX_X) {
            if (c == 'W' || c == '#') {
                if (!first_wall_found) {
                    upLimitRow = row;
                    leftLimitCol = col;
                    first_wall_found = true;
                }
                // תמיד מעדכנים את הגבולות המקסימליים - כך שבסוף הלולאה יהיו לנו את הערכים הכי גדולים
                downLimitRow = row;
                rightLimitCol = col;
            }
            parseChar(c, col, row); // קריאה לפענוח התו
            col++;
        }
    }

    //search coord of springs for creating
    for (int i = 0; i < MAX_Y; i++) {
        for (int j = 0; j < MAX_X; j++) {
            findAndLoadSpring(j, i);
        }
    }
    //========
    for (auto& d : doors) 
    {
        if (d.getNumber() == currentRoomNumber)
        {
            d.setDoorRequire(keys.size(), switches.size(), riddles.size());
        }
    }
    //========
    text_file.close();
    return true;
}


// found type of object and creat new object
void Room::parseChar(char c, int col, int row) {
    Point p(col, row, 0, 0, c);
    
    if (c == 'K') { // מפתח
        keys.push_back(Key(Point(col, row, 0, 0, 'K')));
        board[row][col] = ' ';
    }else if (c == 'P') { // מפתח
        setRoomLight(false);
        board[row][col] = ' ';
    }
    else if (c == '*') { // מכשול
        board[row][col] = '*';
    }
    else if ((c=='D') ) { // דלת
        
        doors.push_back(Door(p,currentRoomNumber , 0, 0, 0));
        board[row][col] = ' ';
    }
    else if (c == '@') { // פצצה
        bombs.push_back(Bomb(p, 3));
        board[row][col] = ' ';
    }
    else if (c == '\\' || c=='/') { // מתג
        switches.push_back(Switch(p));
        board[row][col] = ' ';
    }
    //else if (c == '?') { // חידה
    //    board[row][col] = '?';
    //}
    else if (c == '?') {
        board[row][col] = ' ';
        createRiddleAt(col, row);
    }

    else if (c == 'S') { // קפיץ
        //springs.push_back(Spring(p, Direction::UP, 3));
        board[row][col] = 'S';
    }
    else if (c == '!') { // לפיד
        torches.push_back(Torch(p));
        board[row][col] = ' ';
    }
    else if (c == 'T') {
        
        timerPos = Point(col, row, 0, 0, ' ');
        
        board[row][col] = ' '; // מנקים את ה-T מהלוח
    }
    else if (c == 'M') {
        menuPos = Point(col, row, 0, 0, ' ');
        board[row][col] = ' '; // מנקים מהלוח כדי שלא יודפס כ-M
    }
    else if (c == 'R') {
        riddlePos = Point(col, row, 0, 0, ' '); // שמירת המיקום המדויק
        board[row][col] = ' '; // מחיקת ה-R מהלוח כדי שלא תודפס
    }

    else if (c == '$' || c == '&') { // שחקנים
        board[row][col] = c;
    }
    else {
        board[row][col] = c; // קירות או רווחים
    }
}

void Room::nextRoom() {
    int nextRoomNum = currentRoomNumber + 1;
    std::string nextFilename = "RoomsScreen/adv-world_0" + std::to_string(nextRoomNum) + ".screen.txt";
    std::ifstream fileCheck(nextFilename);

    if (fileCheck.is_open()) {
        fileCheck.close();
        load(nextRoomNum);
    }
    else {
        // במקום לולאה פנימית, פשוט נטען את נתוני חדר הסיום ונשנה את המספר ל-9
        loadFinalRoom();
    }
}

bool Room::loadFinalRoom() {
    std::string filename = "RoomsScreen/RoomFinal.txt";
    if (loadFromFile(filename)) {
        currentRoomNumber = 9; // סימון למחלקה Game שהגענו לסוף
        return true;
    }
    return false;
}

// draw all objects in room
void Room::draw() const {
    cls();
    for (int i = 0; i < MAX_Y; i++) {
        for (int j = 0; j < MAX_X; j++)
        {
            char charToPrint = board[i][j];
            // בדיקה אם מדובר בקיר (W או #)
            if (charToPrint == 'W' || charToPrint == '#') {
                // בדיקה אם הקיר נמצא על המסגרת החיצונית
                bool isFrame = (i == upLimitRow || i == downLimitRow ||
                    j == leftLimitCol || j == rightLimitCol);

                if (isFrame) {
                    charToPrint = '#'; // הופך למסגרת
                }
                else {
                    charToPrint = 'W'; // קיר פנימי
                }
            }

            if ((!getRoomLight()) && ((board[i][j] == '*')))
            {
                setColor(BLACK);
            }
            if ((!getRoomLight()) && ((board[i][j] == 'W')) && (charToPrint=='W'))
            {
                setColor(BLACK);
            }
            // הדפסה
            std::cout << charToPrint;
            setDefaultColor();
        }
        std::cout << std::endl;
    }


    for (const auto& k : keys) k.draw();
    for (const auto& d : doors) d.draw();
    for (const auto& b : bombs) b.draw();
    for (const auto& s : switches) s.draw();
    for (const auto& sp : springs) sp.draw();
    for (const auto& t : torches) t.draw();
    for (const auto& r : riddles) r.draw();
    
}


char Room::getCharAt(const Point& p) const {
    if (p.getX() >= 0 && p.getX() < MAX_X && p.getY() >= 0 && p.getY() < MAX_Y) {
        return board[p.getY()][p.getX()];
    }
    return ' ';
}


bool Room::canMoveTo(const Point& p) const {
    char c = getCharAt(p);
    return !(c == 'W' || c == 'w' || c == '#');
}

bool Room::nextMoveIsRiddle(const Point& p) const {
    char c = getCharAt(p);
    return (c=='?');
}


//check if coords is item
bool Room::isItem(const Point& p) const {
    char c = getCharAt(p);
    //if c is not empty char or side wall
    return (c != '#' && c !=' ');
}

//get px, py and return if this coord inside room(without side walls)
bool Room::isInside(int x, int y) const
{
    return (x > LeftFrame && x < RightFrame && y > UpperFrame && y < LowerFrame);
}

//check if coords are wall
bool Room::isWall(const Point& p) const {
    char c = getCharAt(p);
    if (c == 'W' || c == 'w')
    {
        if (p.getX() == leftLimitCol || p.getX() == rightLimitCol || p.getY() == upLimitRow || p.getY() == downLimitRow)
        {
            return false;
        }
        return true;
    }
    else
    {
        return false;
    }
}

//destroy wall if bombed
void Room::destroyWall(const Point& p) {
    if (p.getX() >= 0 && p.getX() < MAX_X && p.getY() >= 0 && p.getY() < MAX_Y) {
        board[p.getY()][p.getX()] = ' ';
        gotoxy(p.getX(), p.getY());
        std::cout << ' ';
    }
}

//set char at coords
void Room::setCharAt(char c, int x, int y) {
    if (x >= 0 && x < MAX_X && y >= 0 && y < MAX_Y) {
        board[y][x] = c;
    }
}

//CHECK OBJECT FUNCTIONS
bool Room::isSpringAt(int x, int y) const {
    for (const auto& sp : springs) if (sp.isCellOfSpring(x, y)) return true;
    return false;
}

bool Room::isKeyAt(int x, int y) const {
    for (const auto& k : keys) if (!k.isCollected() && k.getPosition().getX() == x && k.getPosition().getY() == y) return true;
    return false;
}

bool Room::isBombAt(int x, int y) const {
    for (const auto& b : bombs) if (!b.isCollected() && b.getPosition().getX() == x && b.getPosition().getY() == y) return true;
    return false;
}

bool Room::isSwitchAt(int x, int y) const {
    for (const auto& s : switches) if (s.getPosition().getX() == x && s.getPosition().getY() == y) return true;
    return false;
}

bool Room::isRiddleAt(int x, int y) const {
    for (const auto& r : riddles) if (!r.isSolved() && r.getPosition().getX() == x && r.getPosition().getY() == y) return true;
    return false;
}

bool Room::isTorchAt(int x, int y) const {
    for (const auto& t : torches) if (!t.isCollected()  && t.getPosition().getX() == x && t.getPosition().getY() == y) return true;
    return false;
}

Point Room::findPlayerStart(char playerSymbol) const {
    for (int i = 0; i < MAX_Y; i++) {
        for (int j = 0; j < MAX_X; j++) {
            if (board[i][j] == playerSymbol) return Point(j, i, 0, 0, playerSymbol);
        }
    }
    return Point(5, 5, 0, 0, playerSymbol);
}




//=======================================


void Room::findAndLoadSpring(int startCol, int startRow) {
    
    // 1. קודם כל נחפש איפה הבסיס הצמוד לקיר (W)
    int baseCol = startCol;
    int baseRow = startRow;
    Direction dir = Direction::UP;
    bool foundBase = false;
    int countWalls = 0;

    char upC = board[startRow - 1][startCol];
    char downC = board[startRow + 1][startCol];
    char rightC = board[startRow ][startCol + 1];
    char leftC = board[startRow ][startCol - 1];

    //if this char is not the base
    if (upC != 'W' && upC != '#' && downC != 'W' && downC != '#' && rightC != 'W' && rightC != '#' && leftC != 'W' && leftC != '#')
    {
        return;
    }

    //count the walls
    if (upC == 'W' || upC == '#')
    {
        countWalls++;
    }
    if (downC == 'W' || downC == '#')
    {
        countWalls++;
    }
    if (leftC == 'W' || leftC == '#')
    {
        countWalls++;
    }
    if (rightC == 'W' || rightC == '#')
    {
        countWalls++;
    }

    //מקרה קצה שבו הקפיץ כלוא
    if (countWalls == 3)
        foundBase = true;
    
    //מקרה שבו קפיץ בפינה או שהראש בין שני קירות
    if (countWalls == 2)
    {
        //אם שני הקירות במקומות מנוגדים כלומר זוהי לא פינה
        if ((upC == 'W' || upC == '#') && (downC == 'W' || downC == '#'))
            return;
        if ((leftC == 'W' || leftC == '#') && (rightC == 'W' || rightC == '#'))
            return;

        //אם הגענו לכאן מדובר בפינה
        if (upC == 'S')
        {
            dir = Direction::UP;
        }
        else if (downC == 'S')
        {
            dir = Direction::DOWN;
        }
        else if (rightC == 'S')
        {
            dir = Direction::RIGHT;
        }
        else if (leftC == 'S')
        {
            dir = Direction::LEFT;
        }
    }
    
    //מקרה שזה אכן בסיס הקפיץ או שזה קפיץ שצמוד לקיר וזה לא הבסיס שלו
    if (countWalls == 1)
    {
        if ((upC == 'W' || upC == '#') &&(leftC == ' ')&&(rightC==' '))
        {
            dir = Direction::DOWN;
        }
        else if ((downC == 'W' || downC == '#') && (leftC == ' ') && (rightC == ' '))
        {
            dir = Direction::UP;
        }
        else if ((rightC == 'W' || rightC == '#') && (upC == ' ') && (downC == ' '))
        {
            dir = Direction::LEFT;
        }
        else if ((leftC == 'W' || leftC == '#') && (upC == ' ') && (downC == ' '))
        {
            dir = Direction::RIGHT;
        }
        else
        {
            return;
        }
    }

    

    // 3. עכשיו כשיש לנו בסיס וכיוון, נחשב אורך וננקה את הלוח
    int length = 0;
    int r = baseRow, c = baseCol;
    while (r >= 0 && r < MAX_Y && c >= 0 && c < MAX_X && board[r][c] == 'S') {
        length++;
        board[r][c] = ' '; // מוחקים כדי לא לקרוא אותו שוב ב-load
        if (dir == Direction::UP) r--;
        else if (dir == Direction::DOWN) r++;
        else if (dir == Direction::LEFT) c--;
        else if (dir == Direction::RIGHT) c++;
    }

    springs.push_back(Spring(Point(baseCol, baseRow, 0, 0, 'S'), dir, length));


   
    //springs.push_back(Spring(Point(baseCol, baseRow, 0, 0, 'S'), dir, length));

}
//
//bool Room::loadRiddlesFromFile(const std::string& filename)
//{
//    std::ifstream file(filename);
//    if (!file.is_open()) return false;
//
//    riddleBank.clear();
//
//    while (!file.eof())
//    {
//        RiddleData r;
//        std::string line;
//
//        // שאלה
//        if (!std::getline(file, line)) break;
//        strncpy_s(r.question, line.c_str(), 79);
//
//        // 4 תשובות
//        for (int i = 0; i < 4; i++) {
//            std::getline(file, line);
//            strncpy_s(r.options[i], line.c_str(), 79);
//        }
//
//        // תשובה נכונה
//        std::getline(file, line);
//        r.answer = std::stoi(line);
//
//        riddleBank.push_back(r);
//    }
//
//    file.close();
//    return true;
bool Room::loadRiddlesFromFile(const std::string& filename) {
std::ifstream file(filename);
if (!file.is_open()) return false;

riddleBank.clear();
//riddleIndex = 0; // הוסף איפוס אינדקס כאן

std::string line;
while (std::getline(file, line)) {
    if (line.empty()) continue;

    RiddleData r;
    // ניקוי המבנה לפני העתקה
    memset(&r, 0, sizeof(RiddleData));

    strncpy_s(r.question, line.c_str(), _TRUNCATE);

    for (int i = 0; i < 4; i++) {
        if (!std::getline(file, line)) break;
        strncpy_s(r.options[i], line.c_str(), _TRUNCATE);
    }

    if (!std::getline(file, line)) break;
    try {
        r.answer = std::stoi(line);
        riddleBank.push_back(r);
    }
    catch (...) { continue; }
}
return !riddleBank.empty();
}
void Room::createRiddleAt(int x, int y) {
    if (riddleBank.empty()) return; // הגנה קריטית

    // וודא שהאינדקס תמיד בתוך הגבולות של מה שנטען מהקובץ
    if (getRiddleIndex() >= (int)riddleBank.size()) {
        resetRiddleIndex();
    }

    const RiddleData& data = riddleBank[getRiddleIndex()];

    // יצירת החידה והוספה לוקטור החידות הפעילות בחדר
    riddles.push_back(Riddle(Point(x, y, 0, 0, '?'), data.question, data.options, data.answer));

    int temp =(getRiddleIndex() + 1) % (int)riddleBank.size();
    setRiddleIndex(temp);
}

// חישוב זמן שנותר באמת
int Room::getRemainingTime() const {
    std::time_t now = std::time(nullptr);
    int elapsed = static_cast<int>(now - startTime);
    int remaining = INITIAL_TIME - elapsed;
    return (remaining > 0) ? remaining : 0;
}

// פונקציה לבדוק כמה זמן עבר (בשניות) לצורך בונוסים
int Room::getElapsedTime() const {
    return static_cast<int>(std::time(nullptr) - startTime);
}
Point Room::getTimerPos() const { return timerPos; }

//// ===== Static members =====
std::vector<RiddleData> Room::riddleBank;
//int Room::riddleIndex = 0;

int Room::getINITIAL_TIMETime() const {
    return INITIAL_TIME;
}


Point Room::findL() {
    Point lp;
    int countL = 0;
    for (int y = 0; y < MAX_Y; y++)
        for (int x = 0; x < MAX_X; x++)
            if (board[y][x] == 'L') {
                setCharAt(' ', x, y);
                lp = Point(x, y, 0, 0, 'L');
                countL++;
            }

    if (countL != 1) {

        return Point(-1, -1, 0, 0, ' '); // לא נמצא
    }

    for (int ly = 0; ly < 3; ly++) {
        for (int lx = 0; lx < 5; lx++) {
            if (board[lp.getY() + ly][lp.getX() + lx] != ' ')
            {

                return Point(-1, -1, 0, 0, ' '); // לא נמצא
            }
        }
    }
    return lp;
}

Point Room::getMenuPos() const { return menuPos; }
Point Room::getRPos() const { return riddlePos; }