#pragma once

#include "Minion.h"

class Cheep : public Minion
{
public:
    Cheep(int iXPos,
          int iYPos,
          int minionType,
          int moveSpeedToUse,
          bool moveDirectionToUse = false);
    ~Cheep();

    void Update();
    void Draw(SDL_Renderer* rR, CIMG* iIMG);

    void minionPhysics();
    void collisionWithPlayer(bool TOP);

private:
    bool moveY, moveYDIR;
};
