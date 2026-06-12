#pragma once

#include "header.h"
#include "IMG.h"

class Bubble
{
public:
    Bubble(int xPosToUse, int yPosToUse);

    void update();
    void draw(Renderer& renderer, CIMG* img);

    int getBlockID();
    bool getDestroy();

private:
    Vector2 pos;

    bool destoy = false; // -- DELETE BUBBLE
    int blockID = 96;
};
