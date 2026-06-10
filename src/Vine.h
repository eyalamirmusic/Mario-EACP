#pragma once

#include "Minion.h"

class Vine : public Minion
{
public:
    Vine(int iXPos, int iYPos, int minionStateToUse, int iBlockIDToUse);
    ~Vine();

    void Update();
    void Draw(SDL_Renderer* rR, CIMG* iIMG);

    void minionPhysics();

    void collisionWithPlayer(bool TOP);

private:
    // -- minionState = 0 VINE START, minionState = 1 VINE END

    int iX, iY;
};
