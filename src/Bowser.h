#pragma once

#include "Minion.h"

class Bowser final : public Minion
{
public:
    Bowser(float xPosToUse, float yPosToUse, bool spawnHammerToUse = false);

    void update() override;
    void draw(SDL_Renderer& renderer, CIMG* img) override;

    void minionPhysics() override;

    void collisionWithPlayer(bool TOP) override;

    void createFire();

private:
    // -- minionState, 0 = normal, 1 = Shot, -1 = Dead

    int nextJumpFrameID = 128;

    bool spawnHammer;
    int nextHammerFrameID = 128, numOfHammers;

    int minBlockID, maxBlockID;
    bool moveDir = true;

    int nextFireFrameID = 1;

    int yFireStart;
    int fireID = 0;
};
