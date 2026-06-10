#pragma once

#include "Minion.h"

class Cheep : public Minion
{
public:
    Cheep(int xPos,
          int yPos,
          int minionType,
          int moveSpeedToUse,
          bool moveDirectionToUse = false);

    void Update();
    void Draw(SDL_Renderer& renderer, CIMG* img);

    void minionPhysics();
    void collisionWithPlayer(bool TOP);

private:
    bool moveY = false, moveYDIR;
};
