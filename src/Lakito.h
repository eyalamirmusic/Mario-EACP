#pragma once

#include "Minion.h"

class Lakito final : public Minion
{
public:
    Lakito(PointF posToUse, int maxXPosToUse);

    void update() override;
    void draw(Renderer& renderer, CIMG* img) override;

    void minionPhysics() override;

    void collisionWithPlayer(bool TOP) override;
    void stomped() override;
    void sideHit() override;

private:
    int maxXPos;
    bool end = false;

    bool followPlayer = false;

    int nextSpikeyFrameID = 128;
};
