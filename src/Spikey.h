#pragma once

#include "Minion.h"

class Spikey : public Minion
{
private:
public:
    Spikey(int xPos, int yPos);

    void Update();
    void Draw(SDL_Renderer& renderer, CIMG* img);

    void minionPhysics();

    void collisionWithPlayer(bool TOP);
};
