#pragma once

#include "Minion.h"

class Flower : public Minion
{
public:
    Flower(int xPos, int yPos, int xToUse, int yToUse);

    void Update();
    bool updateMinion();

    void Draw(SDL_Renderer& renderer, CIMG* img);

    void collisionWithPlayer(bool TOP);

    void setMinionState(int minionState);

private:
    bool inSpawnState = true;
    int inSpawnY = 32;
    int x, y; // inSpawnState draw Block
};
