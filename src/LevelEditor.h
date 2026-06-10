#pragma once

#include "Geometry.h"
#include "header.h"

class LevelEditor
{
public:
    void update();
    void draw(SDL_Renderer& renderer);

    void mouseWheel(int Y);

    void editMap();

    void drawStruct(SDL_Renderer& renderer);

private:
    Rect block {0, 0, 32, 32};

    Rect drag;

    int currentBlockID = 0;
};
