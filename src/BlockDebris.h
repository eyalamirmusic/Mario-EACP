#pragma once

#include "header.h"
#include "Vector2.h"

class BlockDebris
{
public:
    enum class DebrisState
    {
        Animating = 0,
        Delete = -1,
    };

    BlockDebris(int xPos, int yPos);

    void update();
    void draw(Renderer& renderer);

    DebrisState getDebrisState();

private:
    DebrisState debrisState = DebrisState::Animating;

    Vector2 positionL;
    Vector2 positionR;
    Vector2 positionL2;
    Vector2 positionR2;

    int frameID;

    float speedX = 2.15f, speedY = 1;

    bool rotate = false;
};
