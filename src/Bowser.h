#pragma once

#include "Minion.h"

class Bowser : public Minion
{
public:
    Bowser(float xPosToUse, float yPosToUse, bool spawnHammerToUse = false);

    void Update();
    void Draw(SDL_Renderer& renderer, CIMG* img);

    void minionPhysics();

    void collisionWithPlayer(bool TOP);

    void createFire();

private:
    // -- minionState, 0 = Normal, 1 = Shot, -1 = Dead

    int nextJumpFrameID = 128;

    bool spawnHammer;
    int nextHammerFrameID = 128, numOfHammers;

    int minBlockID, maxBlockID;
    bool moveDir = true;

    int nextFireFrameID = 1;

    int yFireStart;
    int fireID = 0;
};
