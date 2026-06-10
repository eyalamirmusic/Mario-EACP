#pragma once

#include "Minion.h"

class Star : public Minion
{
public:
    Star(int iXPos, int iYPos, int iXToUse, int iYToUse);
    ~Star();

    void Update();
    bool updateMinion();

    void minionPhysics();

    void Draw(SDL_Renderer* rR, CIMG* iIMG);

    void collisionWithPlayer(bool TOP);

    void setMinionState(int minionState);

private:
    bool inSpawnState;
    int inSpawnY;
    int iX, iY; // inSpawnState draw Block
};
