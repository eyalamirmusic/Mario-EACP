#pragma once

#include "Minion.h"

class Fire : public Minion
{
public:
    Fire(float xPosToUse, float yPosToUse, int toYPosToUse);

    void Update();
    void Draw(SDL_Renderer& renderer, CIMG* img);

    void collisionWithPlayer(bool TOP);

    void minionPhysics();

private:
    // -- minionState, 0 = Alive, -1 = Dead

    int toYPos;
};
