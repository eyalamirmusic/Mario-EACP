#pragma once

#include "header.h"
#include "Point.h"

class Points
{
public:
    Points(Vector2 posToUse, std::string textToUse);
    Points(Vector2 posToUse, std::string textToUse, int wToUse, int hToUse);

    void update();
    void draw(Renderer& renderer);

    bool getDelete();

private:
    Vector2 pos;
    int yleft = 96;

    std::string text;

    int w = 8, h = 16;

    bool shouldDelete = false;
};
