#pragma once

#include "header.h"
#include "Vector2.h"

class BlockDebris
{
public:
    BlockDebris(int xPos, int yPos);

    void update();
    void draw(Renderer& renderer);

    int getDebrisState();

private:
    // ----- 0 = animation, -1 = Delete
    int debrisState = 0;

    Vector2 positionL;
    Vector2 positionR;
    Vector2 positionL2;
    Vector2 positionR2;

    int frameID;

    float speedX = 2.15f, speedY = 1;

    bool rotate = false;
};
