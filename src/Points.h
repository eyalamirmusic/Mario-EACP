#pragma once

#include "header.h"

class Points
{
public:
    Points(int xPosToUse, int yPosToUse, std::string textToUse);
    Points(
        int xPosToUse, int yPosToUse, std::string textToUse, int wToUse, int hToUse);

    void Update();
    void Draw(SDL_Renderer& renderer);

    bool getDelete();

private:
    int xPos, yPos, yleft = 96;

    std::string text;

    int w = 8, h = 16;

    bool shouldDelete = false;
};
