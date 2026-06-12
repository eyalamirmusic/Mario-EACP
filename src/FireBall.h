#pragma once

#include "Minion.h"

class FireBall final : public Minion
{
public:
    FireBall(PointF posToUse,
             int radiusToUse,
             int nSliceID,
             bool moveDirectionToUse);

    void draw(Renderer& renderer, CIMG* img) override;
    void update() override;

    void updateXPos() override;

    void collisionWithPlayer(bool TOP) override;

    void minionPhysics() override;

private:
    int radius; // -- r
    double angle;

    int centerX, centerY;

    double slice;

    int sliceID;
};
