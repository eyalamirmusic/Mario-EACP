#pragma once

#include "Minion.h"

class HammerBro final : public Minion
{
public:
    HammerBro(int xPos, int yPos);

    void update() override;
    void draw(SDL_Renderer& renderer, CIMG* img) override;

    void minionPhysics() override;

    void collisionWithPlayer(bool TOP) override;

    void collisionEffect() override;

private:
    bool moveDIR = true;
    float moveDistance = 16.0f;

    int nextJumpFrameID;
    bool newY = true; // true = UP, false = DOWN

    int hammerID = 0;
    int nextHammerFrameID = 65;
};
