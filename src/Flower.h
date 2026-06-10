#pragma once

#include "Minion.h"

class Flower : public Minion
{
public:
    Flower(int iXPos, int iYPos, int iXToUse, int iYToUse);
    ~Flower();

    void Update();
    bool updateMinion();

    void Draw(SDL_Renderer* rR, CIMG* iIMG);

    void collisionWithPlayer(bool TOP);

    void setMinionState(int minionState);

private:
    bool inSpawnState;
    int inSpawnY;
    int iX, iY; // inSpawnState draw Block
};
