#pragma once

#include "header.h"
#include "Point.h"

class Coin
{
public:
    Coin(int xPosToUse, int yPosToUse);

    void update();
    void draw(Renderer& renderer);

    int getXPos();
    int getYPos();
    bool getDelete();

    Vector2 getPos() const { return pos; }
    void setPos(Vector2 posToUse) { pos = posToUse; }

private:
    Vector2 pos;
    int left = 80;

    int spriteID = 0;
    int stepID = 0;

    bool top = true;

    bool shouldDelete = false;
};
