#pragma once

#include "Minion.h"

class Star : public Minion
{
public:
    Star(int xPos, int yPos, int xToUse, int yToUse);

    void Update();
    bool updateMinion();

    void minionPhysics();

    void Draw(SDL_Renderer& renderer, CIMG* img);

    void collisionWithPlayer(bool TOP);

    void setMinionState(int minionState);

private:
    bool inSpawnState = true;
    int inSpawnY = 30;
    int x, y; // inSpawnState draw Block
};
