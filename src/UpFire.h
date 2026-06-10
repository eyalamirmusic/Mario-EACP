#pragma once

#include "Minion.h"

class UpFire : public Minion
{
public:
    UpFire(int iXPos, int iYJumpToUse);
    ~UpFire();

    void Update();
    void Draw(SDL_Renderer* rR, CIMG* iIMG);

    void minionPhysics();

    void collisionWithPlayer(bool TOP);

private:
    // moveDirection true = TOP, false = BOT
    int iYJump;
    int nextJumpFrameID;
};
