#pragma once

#include "Minion.h"

class Fire final : public Minion
{
public:
    Fire(PointF posToUse, int toYPosToUse);

    void update() override;
    void draw(Renderer& renderer, CIMG* img) override;

    void collisionWithPlayer(bool TOP) override;

    void minionPhysics() override;

private:
    // -- minionState, 0 = Alive, -1 = Dead

    int toYPos;
};
