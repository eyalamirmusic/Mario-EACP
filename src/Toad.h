#pragma once

#include "Minion.h"

class Toad : public Minion
{
private:
public:
    Toad(int xPos, int yPos, bool peach);

    void Update();
    void Draw(SDL_Renderer& renderer, CIMG* img);

    void minionPhysics();
    void collisionWithPlayer(bool TOP);

    void setMinionState(int minionState);
};
