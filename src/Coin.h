#pragma once

#include "header.h"

class Coin
{
public:
    Coin(int iXPosToUse, int iYPosToUse);
    ~Coin();

    void Update();
    void Draw(SDL_Renderer* rR);

    int getXPos();
    int getYPos();
    bool getDelete();

private:
    int iXPos, iYPos;
    int iLEFT;

    int iSpriteID;
    int iStepID;

    bool bTOP;

    bool bDelete;
};
