#pragma once

#include "Minion.h"

class Hammer : public Minion
{
private:
public:
    Hammer(int xPos, int yPos, bool moveDirectionToUse);

    void Update();
    void Draw(SDL_Renderer& renderer, CIMG* img);

    void minionPhysics();

    void collisionWithPlayer(bool TOP);
};
