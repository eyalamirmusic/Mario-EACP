#pragma once

#include "Minion.h"

class Lakito : public Minion
{
public:
    Lakito(int iXPos, int iYPos, int iMaxXPosToUse);
    ~Lakito();

    void Update();
    void Draw(SDL_Renderer* rR, CIMG* iIMG);

    void minionPhysics();

    void collisionWithPlayer(bool TOP);

private:
    int iMaxXPos;
    bool end;

    bool followPlayer;

    int nextSpikeyFrameID;
};
