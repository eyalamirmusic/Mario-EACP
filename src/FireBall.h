#pragma once

#include "Minion.h"

class FireBall : public Minion
{
public:
    FireBall(
        int xPos, int yPos, int radiusToUse, int nSliceID, bool moveDirectionToUse);

    void Draw(SDL_Renderer& renderer, CIMG* img);
    void Update();

    void updateXPos();

    void collisionWithPlayer(bool TOP);

    void minionPhysics();

private:
    int radius; // -- r
    double angle;

    int centerX, centerY;

    double slice;

    int sliceID;
};
