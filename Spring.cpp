#include "Spring.h"
#include "Direction.h"

//קונסטרקטור יוצר מערך של נקודות לפי האורך שקיבל +כיוון נגד הקיר
Spring::Spring(Point start, Direction d, int len)
    : length(len), dir(d)
{
    cells = new Point[length];

    int dx = start.getX(), dy = start.getY();
    char ch = 'S';

    for (int i = 0; i < length; i++) {
        cells[i] = Point(dx, dy, 0, 0, 'S');
        switch (dir) {
        case Direction::RIGHT: dx++; break;
        case Direction::LEFT:  dx--; break;
        case Direction::DOWN:  dy++; break;
        case Direction::UP:    dy--; break;
        }
    }


    
}

//------------------------------------------------
Spring::Spring(const Spring& other)
    : length(other.length),
    compressed(other.compressed),
    dir(other.dir)
{
    if (other.cells)
    {
        cells = new Point[length];
        for (int i = 0; i < length; ++i)
            cells[i] = other.cells[i];
    }
    else
    {
        cells = nullptr;
    }
}

Spring& Spring::operator=(const Spring& other)
{
    if (this == &other)
        return *this;

    delete[] cells; // ניקוי משאב קודם

    length = other.length;
    compressed = other.compressed;
    dir = other.dir;

    if (other.cells)
    {
        cells = new Point[length];
        for (int i = 0; i < length; ++i)
            cells[i] = other.cells[i];
    }
    else
    {
        cells = nullptr;
    }

    return *this;
}
//--------------------------------------------------------------

//שחרור מזיכרון את המערך שבנינו צריך לזכור לשחרר בסוף המשחק
Spring::~Spring() {
    delete[] cells;
}


//ציור הקפיץ לפי כמה נשאר לאחר דחיסה כאשר המקום האפס הוא הצמוד לקיר
void Spring::draw() const {
    int remaining = length - compressed;
    for (int i = 0; i < remaining; i++) {

        if (getGameColor())
        {
            setColor(color);
        }
        cells[i].draw('S');
        setDefaultColor();
    }

}


//אם כמה שנדחס לא שווה לאורך המקורי אז תקדם את כמה שנדחס ותקרא לצייר
//במקרה שנשאר רק את מקום האפס הוא כן יכנס ויקדם את כמה שנדחס אבל עכשיו הוא יהיה בדיוק שווה לו ולא יקטין אותו עוד 
void Spring::compress() {
    if (compressed < length) {
        compressed++;
    }
    draw();
}


//ריסוט הקפיץ לגודל מקורי
void Spring::reset() {
    compressed = 0;
    draw();
}

//מחזיר את המהירות שהשחקן יקבל לאחר שחרור שזה כמה הוא דחס
int Spring::releaseSpeed() const {
    return compressed;
}

//מחזיר את משך הזמן שהשחקן מקבל את המהירות של הקפיץ
//מחזיר את הריבוע של כמה דחס==כמה מחזורי משחק
int Spring::releaseDuration() const {
    return compressed * compressed;
}

//מחזיר את הנקודה של תחילת הקפיץ שצמוד לקיר
Point Spring::getEndPosition() const {
    return cells[0];
}

//מחזיר את הנקודה  של הקפיץ הכי רחוקה מהקיר שעדיין מצויירת
Point Spring::getHeadPosition() const {
    int remaining = length - compressed;

    // אין קפיץ מצויר בכלל
    if (remaining <= 0) {
        return cells[0]; // או Point לא חוקי, לפי איך את בודקת
    }
    return cells[remaining - 1];
}


Direction Spring::getDirection() const {
    return dir;
}



///////////////////////////////////////SHAYLI////////////////////////////////////////////////////////////////

bool Spring::isCellOfSpring(int x, int y) const {
    Point head = getHeadPosition();
    if (head.getX() == x && head.getY() == y)
        return true;

    Point* cells = getCellsSpring();
    int len = getReminedSpring();

    for (int i = 0; i < len; i++) {
        if (cells[i].getX() == x && cells[i].getY() == y)
            return true;
    }
    return false;
}