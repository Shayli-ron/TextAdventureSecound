#include "Obstacle.h"
#include "Room.h" // כאן זה מותר ופותר את הבעיה
#include "Utils.h" // בשביל gotoxy



// פונקציה סטטית שסורקת את החדר ומזהה גוש של כוכביות (*) מנקודת התחלה
std::vector<Point> Obstacle::findConnectedObstacle(int x, int y, Room& room) {
    std::vector<Point> foundCells;

    // שימוש במערך visited מקומי ומאופס בכל קריאה
    // משתמשים ב-MAX_Y ו-MAX_X של ה-Room
    bool visited[74][12] = { false };
    std::vector<Point> queue;

    Point currP = Point(x, y, 0, 0, ' ');
    if (room.getCharAt(currP) == '*') {
        queue.push_back(currP);
        visited[y][x] = true;
    }

    int head = 0;
    while (head < queue.size()) {
        Point curr = queue[head++];
        foundCells.push_back(curr);

        // בדיקת 4 שכנים
        int dx[] = { 0, 0, 1, -1 };
        int dy[] = { 1, -1, 0, 0 };

        for (int i = 0; i < 4; i++) {
            int nx = curr.getX() + dx[i];
            int ny = curr.getY() + dy[i];

            // שימוש בגבולות ה-enum כדי לא לסרוק מחוץ לחדר
            if (nx >= startX && nx <= endX && ny >= startY && ny <= endY) {
                Point nextP = Point(nx, ny, 0, 0, ' ');
                if (!visited[ny][nx] && room.getCharAt(nextP) == '*') {
                    visited[ny][nx] = true;
                    queue.push_back(nextP);
                }
            }
        }
    }
    return foundCells;
}

// פונקציה לבדיקה האם ניתן להזיז את כל הגוש לכיוון מסוים
bool Obstacle::canMoveObstacle(const std::vector<Point>& cells, Direction dir, Room& room) {
    for (const auto& p : cells) {
        Point next = p;
        next.setDirection(dir);
        next.move();

        // בדיקה האם המקום הבא בתוך גבולות החדר
        if (next.getX() < startX || next.getX() > endX || next.getY() < startY || next.getY() > endY) {
            return false;
        }

        char nextChar = room.getCharAt(next);
        // מותר לזוז אם התא הבא הוא ריק או חלק מהמכשול עצמו
        // קפיץ (ראש או גוף) – אסור לעבור
        if (nextChar == 'S' || nextChar == '|' || nextChar == '-') {
            return false;
        }

        // קירות וחסמים
        if (nextChar == 'W' || nextChar == 'K' || nextChar == '@'
            || nextChar == '!' || nextChar == '/' || nextChar == '\\') {
            return false;
        }
        // עצירה לפני קפיץ (לוגית, לא לפי תו)
        if (room.isSpringAt(next.getX(), next.getY()))
            return false;
        if (room.isSpringAt(next.getX(), next.getY()) ||
            room.isKeyAt(next.getX(), next.getY()) ||
            room.isBombAt(next.getX(), next.getY()) ||
            room.isSwitchAt(next.getX(), next.getY()) ||
            room.isRiddleAt(next.getX(), next.getY()))
        {
            //// אם התא הבא הוא השחקן – אפשר לעבור, אחרת החסום
            //// אפשר להוסיף בדיקה אם next הוא לא מיקום של שחקן
            //if (!room.isPlayerAt(next.getX(), next.getY())) {
            //    return false;
            //}
            return false;
        }

        //// עצירה לפני מפתח
        //if (room.isKeyAt(next.getX(), next.getY())) 
        //    return false;
        //// עצירה לפני פצצה
        //if (room.isBombAt(next.getX(), next.getY()))
        //    return false;
        //// עצירה לפני סוויץ
        //if (room.isSwitchAt(next.getX(), next.getY()))
        //    return false;
        //// עצירה לפני חידה
        //if (room.isRiddleAt(next.getX(), next.getY()))
        //    return false;

        if (nextChar != ' ' && nextChar != '*') {
            return false;
        }
    }
    return true;
}

// הזזה בפועל של כל הכוכביות במערך של החדר ועל המסך
void Obstacle::moveObstacle(std::vector<Point>& cells, Direction dir, Room& room) {
    // 1. ניקוי המיקומים הישנים מהמסך ומהמפה בזיכרון

    for (auto& p : cells) {
        // מוחק מהמסך
        room.setCharAt(' ', p.getX(), p.getY());

        gotoxy(p.getX(), p.getY());
        std::cout << ' ';

    }

    // מעדכנים מיקומים ומציירים מחדש
    for (auto& p : cells) {
        p.setDirection(dir);
        p.move();
        room.setCharAt('*', p.getX(), p.getY());

        p.draw('*');
    }
}
