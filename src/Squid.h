#pragma once

#include "Minion.h"

class Squid final : public Minion
{
public:
    Squid(PointF posToUse);

    void update() override;
    void draw(Renderer& renderer, CIMG* img) override;

    void minionPhysics() override;
    void collisionWithPlayer(bool TOP) override;

    void changeBlockID();

private:
    int moveXDistance = 96, moveYDistance = 32;
};
