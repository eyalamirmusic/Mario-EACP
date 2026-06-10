#pragma once

#include "Minion.h"

class FireBall : public Minion
{
public:
    FireBall(int iXPos,
             int iYPos,
             int radiusToUse,
             int nSliceID,
             bool moveDirectionToUse);
    ~FireBall();

    void Draw(SDL_Renderer* rR, CIMG* iIMG);
    void Update();

    void updateXPos();

    void collisionWithPlayer(bool TOP);

    void minionPhysics();

private:
    int radius; // -- r
    double angle;

    int iCenterX, iCenterY;

    double slice;

    int sliceID;
};
