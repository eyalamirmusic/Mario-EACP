#pragma once

#include "Minion.h"

class Squid : public Minion
{
public:
    Squid(int iXPos, int iYPos);
    ~Squid();

    void Update();
    void Draw(SDL_Renderer* rR, CIMG* iIMG);

    void minionPhysics();
    void collisionWithPlayer(bool TOP);

    void changeBlockID();

private:
    int moveXDistance, moveYDistance;
};
