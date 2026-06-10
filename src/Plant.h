#pragma once

#include "Minion.h"

class Plant : public Minion
{
public:
    Plant(int xPosToUse, int yPosToUse, int blockIDToUse);

    void Update();
    void Draw(SDL_Renderer& renderer, CIMG* img);

    void minionPhysics();

    void collisionWithPlayer(bool TOP);

    void collisionEffect();

    void lockMinion();

    void setMinionState(int minionStateToUse);

private:
    bool wait = true;
    unsigned int time;

    bool lockPlant = false;

    int length = 50;

    int X, Y;
};
