#pragma once

#include "Minion.h"

class Plant : public Minion
{
public:
    Plant(int fXPosToUse, int fYPosToUse, int iBlockIDToUse);
    ~Plant();

    void Update();
    void Draw(SDL_Renderer* rR, CIMG* iIMG);

    void minionPhysics();

    void collisionWithPlayer(bool TOP);

    void collisionEffect();

    void lockMinion();

    void setMinionState(int minionStateToUse);

private:
    bool bWait;
    unsigned int iTime;

    bool lockPlant;

    int iLength;

    int X, Y;
};
