#pragma once

#include "Minion.h"

class FireBall final : public Minion
{
public:
    FireBall(
        int xPos, int yPos, int radiusToUse, int nSliceID, bool moveDirectionToUse);

    void draw(SDL_Renderer& renderer, CIMG* img) override;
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
