#pragma once

#include "header.h"
#include "IMG.h"

class Flag
{
private:
public:
    Flag(int xPosToUse, int yPosToUse);

    void Update();
    void UpdateCastleFlag();
    void Draw(SDL_Renderer& renderer, CIMG* img);
    void DrawCastleFlag(SDL_Renderer& renderer, CIMG* img);

    int xPos, yPos;
    int blockID;

    int yTextPos;
    int points = -1;

    int castleFlagExtraXPos = 0;
    int castleFlagY = 0;
};
