#pragma once

#include "header.h"

class Platform
{
public:
    Platform(int iSizeToUse,
             int iTypeToUse,
             int iXStartToUse,
             int iXEndToUse,
             int iYStartToUse,
             int iYEndToUse,
             float fXPosToUse,
             float fYPosToUse,
             bool directionToUse,
             int seesawPlatformIDToUse = 0);
    ~Platform();

    void Update();
    void Draw(SDL_Renderer* rR);

    void moveY();
    void moveYReverse();

    int getXPos();
    int getYPos();
    int getSize();

    float getMoveX();
    int getMoveY();

    int getTypeID();
    void setTypeID(int iTypeToUse);
    void turnON();

private:
    // -- 0 = BOT, 1 = TOP, 2 = TOP & BOT, 3 = RIGHT & LEFT, 4 = BONUS, 5 = FALLING, 6 = SEESAW, 7 = FALLING SEESAW
    int iType;

    int iXStart, iXEnd, iYStart, iYEnd;

    float fXPos, fYPos;

    // -- true = RIGHT | TOP, false = LEFT | BOT
    bool direction;

    int iSize;

    bool ON; // -- iType = 4, BONUS, OFF & ON

    int seesawPlatformID;
};
