#pragma once

#include "Minion.h"

class Mushroom : public Minion
{
public:
    Mushroom(int iXPos, int iYPos, bool powerUPToUse, int iXToUse, int iYToUse);
    ~Mushroom();

    void Update();
    bool updateMinion();

    void Draw(SDL_Renderer* rR, CIMG* iIMG);

    void collisionWithPlayer(bool TOP);

    void setMinionState(int minionState);

private:
    bool inSpawnState;
    int inSpawnY;
    bool powerUP;
    int iX, iY; // inSpawnState draw Block
};
