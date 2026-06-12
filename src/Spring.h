#pragma once

#include "Minion.h"

class Spring final : public Minion
{
public:
    Spring(PointF posToUse);

    void update() override;
    void draw(Renderer& renderer, CIMG* img) override;

    void minionPhysics() override;

    void collisionWithPlayer(bool TOP) override;

    void setMinionState(int minionState) override;

private:
    bool inAnimation = false;
    int nextFrameID = 4;

    bool extraJump;
};
