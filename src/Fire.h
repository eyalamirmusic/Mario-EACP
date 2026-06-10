#pragma once

#include "Minion.h"

class Fire : public Minion
{
public:
    Fire(float fXPosToUse, float fYPosToUse, int toYPosToUse);
    ~Fire();

    void Update();
    void Draw(SDL_Renderer* rR, CIMG* iIMG);

    void collisionWithPlayer(bool TOP);

    void minionPhysics();

private:
    // -- minionState, 0 = Alive, -1 = Dead

    int toYPos;
};
