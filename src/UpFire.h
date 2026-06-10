#pragma once

#include "Minion.h"

class UpFire : public Minion
{
public:
    UpFire(int xPos, int yJumpToUse);

    void Update();
    void Draw(SDL_Renderer& renderer, CIMG* img);

    void minionPhysics();

    void collisionWithPlayer(bool TOP);

private:
    // moveDirection true = TOP, false = BOT
    int yJump;
    int nextJumpFrameID = 0;
};
