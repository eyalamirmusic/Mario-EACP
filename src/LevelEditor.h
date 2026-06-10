#pragma once

#include "header.h"

class LevelEditor
{
public:
    void Update();
    void Draw(SDL_Renderer& renderer);

    void mouseWheel(int Y);

    void editMap();

    void drawStruct(SDL_Renderer& renderer);

private:
    SDL_Rect block {0, 0, 32, 32};

    SDL_Rect drag;

    int currentBlockID = 0;
};
