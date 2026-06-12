#pragma once

#include "header.h"
#include "Point.h"

class Platform
{
public:
    enum class PlatformType
    {
        MovesBottom = 0,       // BOT
        MovesTop = 1,          // TOP
        MovesTopAndBottom = 2, // TOP & BOT
        MovesLeftRight = 3,    // RIGHT & LEFT
        Bonus = 4,
        Falling = 5,
        Seesaw = 6,
        FallingSeesaw = 7,
    };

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

    int getSize();

    PointF getPos() const { return pos; }
    void setPos(PointF posToUse) { pos = posToUse; }

    float getMoveX();
    int getMoveY();

    PlatformType getTypeID();
    void setTypeID(PlatformType typeToUse);
    void turnON();

private:
    PlatformType type;

    int xStart, xEnd, yStart, yEnd;

    PointF pos;

    // -- true = RIGHT | TOP, false = LEFT | BOT
    bool direction;

    int size;

    bool ON = false; // -- type = 4, BONUS, OFF & ON

    int seesawPlatformID;
};
