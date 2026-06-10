#pragma once

#include "Minion.h"

class Cheep final : public Minion
{
public:
    Cheep(int xPos,
          int yPos,
          int minionType,
          int moveSpeedToUse,
          bool moveDirectionToUse = false);

    void update() override;
    void draw(SDL_Renderer& renderer, CIMG* img) override;

    void minionPhysics() override;
    void collisionWithPlayer(bool TOP) override;

private:
    bool moveY = false, moveYDIR;
};
