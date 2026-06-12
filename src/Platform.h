#pragma once

#include "header.h"
#include "Point.h"

class Platform
{
public:
    Platform(int sizeToUse,
             int typeToUse,
             int xStartToUse,
             int xEndToUse,
             int yStartToUse,
             int yEndToUse,
             float xPosToUse,
             float yPosToUse,
             bool directionToUse,
             int seesawPlatformIDToUse = 0);

    void update();
    void draw(Renderer& renderer);

    void moveY();
    void moveYReverse();

    int getXPos();
    int getYPos();
    int getSize();

    PointF getPos() const { return pos; }
    void setPos(PointF posToUse) { pos = posToUse; }

    float getMoveX();
    int getMoveY();

    int getTypeID();
    void setTypeID(int typeToUse);
    void turnON();

private:
    // -- 0 = BOT, 1 = TOP, 2 = TOP & BOT, 3 = RIGHT & LEFT, 4 = BONUS, 5 = FALLING, 6 = SEESAW, 7 = FALLING SEESAW
    int type;

    int xStart, xEnd, yStart, yEnd;

    PointF pos;

    // -- true = RIGHT | TOP, false = LEFT | BOT
    bool direction;

    int size;

    bool ON = false; // -- type = 4, BONUS, OFF & ON

    int seesawPlatformID;
};
