#pragma once

#include "Minion.h"

class Vine : public Minion
{
public:
    Vine(int xPos, int yPos, int minionStateToUse, int blockIDToUse);

    void Update();
    void Draw(SDL_Renderer& renderer, CIMG* img);

    void minionPhysics();

    void collisionWithPlayer(bool TOP);

private:
    // -- minionState = 0 VINE START, minionState = 1 VINE END

    int x, y;
};
