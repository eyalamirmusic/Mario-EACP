#pragma once

#include "Minion.h"

class Squid : public Minion
{
public:
    Squid(int xPos, int yPos);

    void Update();
    void Draw(SDL_Renderer& renderer, CIMG* img);

    void minionPhysics();
    void collisionWithPlayer(bool TOP);

    void changeBlockID();

private:
    int moveXDistance = 96, moveYDistance = 32;
};
