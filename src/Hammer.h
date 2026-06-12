#pragma once

#include "Minion.h"

class Hammer final : public Minion
{
private:
public:
    Hammer(PointF posToUse, bool moveDirectionToUse);

    void update() override;
    void draw(Renderer& renderer, CIMG* img) override;

    void minionPhysics() override;

    void collisionWithPlayer(bool TOP) override;
    void stomped() override;
};
