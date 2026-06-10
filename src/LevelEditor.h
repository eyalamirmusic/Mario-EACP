#pragma once

#include "header.h"

class LevelEditor
{
public:
    LevelEditor();
    ~LevelEditor();

    void Update();
    void Draw(SDL_Renderer* rR);

    void mouseWheel(int Y);

    void editMap();

    void drawStruct(SDL_Renderer* rR);

private:
    SDL_Rect rBlock;

    SDL_Rect rDrag;

    int currentBlockID;
};
