#pragma once

#include "Minion.h"

class Vine final : public Minion
{
public:
    Vine(int xPos, int yPos, int minionStateToUse, int blockIDToUse);

    void update() override;
    void draw(SDL_Renderer& renderer, CIMG* img) override;

    void minionPhysics() override;

    void collisionWithPlayer(bool TOP) override;

private:
    // -- minionState = 0 VINE START, minionState = 1 VINE END

    int x, y;
};
