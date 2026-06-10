#pragma once

#include "Geometry.h"
#include "header.h"

class LevelEditor
{
public:
    void update();
    void draw(Renderer& renderer);

    void mouseWheel(int Y);

    void editMap();

    void drawStruct(Renderer& renderer);

private:
    Rect block {0, 0, 32, 32};

    Rect drag;

    int currentBlockID = 0;
};
