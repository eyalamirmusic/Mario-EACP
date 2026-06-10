#pragma once

#include "Minion.h"

class Lakito final : public Minion
{
public:
    Lakito(int xPos, int yPos, int maxXPosToUse);

    void update() override;
    void draw(SDL_Renderer& renderer, CIMG* img) override;

    void minionPhysics() override;

    void collisionWithPlayer(bool TOP) override;

private:
    int maxXPos;
    bool end = false;

    bool followPlayer = false;

    int nextSpikeyFrameID = 128;
};
