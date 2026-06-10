#pragma once

#include "header.h"

class Coin
{
public:
    Coin(int xPosToUse, int yPosToUse);

    void Update();
    void Draw(SDL_Renderer& renderer);

    int getXPos();
    int getYPos();
    bool getDelete();

private:
    int xPos, yPos;
    int left = 80;

    int spriteID = 0;
    int stepID = 0;

    bool top = true;

    bool shouldDelete = false;
};
