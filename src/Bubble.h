#pragma once

#include "header.h"
#include "IMG.h"

class Bubble
{
public:
    Bubble(int xPosToUse, int yPosToUse);

    void Update();
    void Draw(SDL_Renderer& renderer, CIMG* img);

    int getBlockID();
    bool getDestroy();

private:
    int xPos, yPos;

    bool destoy = false; // -- DELETE BUBBLE
    int blockID = 96;
};
