#include "FireBall.h"
#include "Core.h"
#include <math.h>

/* ******************************************** */

FireBall::FireBall(
    int xPos, int yPos, int radiusToUse, int nSliceID, bool moveDirectionToUse)
{
    centerX = xPos;
    centerY = yPos;

    hitBoxX = 16;
    hitBoxY = 16;

    radius = radiusToUse;

    moveDirection = moveDirectionToUse;
    collisionOnlyWithPlayer = true;

    minionSpawned = true;

    slice = 2 * M_PI / 360;
    sliceID = nSliceID;
    angle = slice * sliceID;

    xPos = (float) (xPos + radiusToUse * cos(angle));
    yPos = (float) (yPos + radiusToUse * sin(angle));

    blockID = 23;
}

/* ******************************************** */

void FireBall::Update()
{
    if (moveDirection)
    {
        angle = slice * sliceID;

        xPos = (float) (centerX + radius * cos(angle));
        yPos = (float) (centerY + radius * sin(angle));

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

        xPos = (float) (centerX + radius * cos(angle));
        yPos = (float) (centerY + radius * sin(angle));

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

void FireBall::Draw(SDL_Renderer& renderer, CIMG* img)
{
    img->Draw(renderer, (int) (xPos + CCore::getMap().getXPos()), (int) yPos);
}

void FireBall::minionPhysics() {}

void FireBall::updateXPos() {}

/* ******************************************** */

void FireBall::collisionWithPlayer(bool TOP)
{
    CCore::getMap().playerDeath(true, false);
}