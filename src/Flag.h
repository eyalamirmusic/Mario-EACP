#pragma once

#include "header.h"
#include "IMG.h"

class Flag
{
private:
public:
    Flag(int xPosToUse, int yPosToUse);

    void update();
    void updateCastleFlag();
    void draw(Renderer& renderer, CIMG* img);
    void drawCastleFlag(Renderer& renderer, CIMG* img);

    int xPos, yPos;
    int blockID;

    int yTextPos;
    int points = -1;

    int castleFlagExtraXPos = 0;
    int castleFlagY = 0;
};
