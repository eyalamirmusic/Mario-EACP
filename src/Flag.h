#pragma once

#include "header.h"
#include "IMG.h"

class Flag
{
private:
public:
    Flag(int iXPosToUse, int iYPosToUse);
    ~Flag();

    void Update();
    void UpdateCastleFlag();
    void Draw(SDL_Renderer* rR, CIMG* iIMG);
    void DrawCastleFlag(SDL_Renderer* rR, CIMG* iIMG);

    int iXPos, iYPos;
    int iBlockID;

    int iYTextPos;
    int iPoints;

    int castleFlagExtraXPos;
    int castleFlagY;
};
