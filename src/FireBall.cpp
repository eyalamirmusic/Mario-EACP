#include "FireBall.h"
#include "Core.h"
#include <math.h>

/* ******************************************** */

FireBall::FireBall(
    int iXPos, int iYPos, int radiusToUse, int nSliceID, bool moveDirectionToUse)
{
    iCenterX = iXPos;
    iCenterY = iYPos;

    iHitBoxX = 16;
    iHitBoxY = 16;

    radius = radiusToUse;

    moveDirection = moveDirectionToUse;
    collisionOnlyWithPlayer = true;

    minionSpawned = true;

    slice = 2 * M_PI / 360;
    sliceID = nSliceID;
    angle = slice * sliceID;

    fXPos = (float) (iXPos + radiusToUse * cos(angle));
    fYPos = (float) (iYPos + radiusToUse * sin(angle));

    iBlockID = 23;
}

FireBall::~FireBall() {}

/* ******************************************** */

void FireBall::Update()
{
    if (moveDirection)
    {
        angle = slice * sliceID;

        fXPos = (float) (iCenterX + radius * cos(angle));
        fYPos = (float) (iCenterY + radius * sin(angle));

        if (sliceID <= 0)
        {
            sliceID = 360;
        }
        else
        {
            sliceID -= 2;
        }
    }
    else
    {
        angle = slice * sliceID;

        fXPos = (float) (iCenterX + radius * cos(angle));
        fYPos = (float) (iCenterY + radius * sin(angle));

        if (sliceID > 359)
        {
            sliceID = 0;
        }
        else
        {
            sliceID += 2;
        }
    }
}

void FireBall::Draw(SDL_Renderer* rR, CIMG* iIMG)
{
    iIMG->Draw(rR, (int) (fXPos + CCore::getMap()->getXPos()), (int) fYPos);
}

void FireBall::minionPhysics() {}

void FireBall::updateXPos() {}

/* ******************************************** */

void FireBall::collisionWithPlayer(bool TOP)
{
    CCore::getMap()->playerDeath(true, false);
}