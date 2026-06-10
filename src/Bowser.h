#pragma once

#include "Minion.h"

class Bowser : public Minion
{
public:
    Bowser(float fXPosToUse, float fYPosToUse, bool spawnHammerToUse = false);
    ~Bowser();

    void Update();
    void Draw(SDL_Renderer* rR, CIMG* iIMG);

    void minionPhysics();

    void collisionWithPlayer(bool TOP);

    void createFire();

private:
    // -- minionState, 0 = Normal, 1 = Shot, -1 = Dead

    int nextJumpFrameID;

    bool spawnHammer;
    int nextHammerFrameID, numOfHammers;

    int iMinBlockID, iMaxBlockID;
    bool moveDir;

    int nextFireFrameID;

    int iYFireStart;
    int iFireID;
};
