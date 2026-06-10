#pragma once

#include "Minion.h"

class UpFire final : public Minion
{
public:
    UpFire(int xPos, int yJumpToUse);

    void update() override;
    void draw(SDL_Renderer& renderer, CIMG* img) override;

    void minionPhysics() override;

    void collisionWithPlayer(bool TOP) override;

private:
    // moveDirection true = TOP, false = BOT
    int yJump;
    int nextJumpFrameID = 0;
};
