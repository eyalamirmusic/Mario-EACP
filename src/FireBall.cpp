#include "FireBall.h"
#include "Core.h"
#include <math.h>

FireBall::FireBall(PointF posToUse,
                   int radiusToUse,
                   int nSliceID,
                   bool moveDirectionToUse)
{
    centerX = (int) posToUse.x;
    centerY = (int) posToUse.y;

    hitBoxX = 16;
    hitBoxY = 16;

    radius = radiusToUse;

    moveDirection = moveDirectionToUse;
    collisionOnlyWithPlayer = true;

    minionSpawned = true;

    slice = 2 * M_PI / 360;
    sliceID = nSliceID;
    angle = slice * sliceID;

    pos = {centerX + radiusToUse * cos(angle), centerY + radiusToUse * sin(angle)};

    blockID = 23;
}

void FireBall::update()
{
    if (moveDirection)
    {
        angle = slice * sliceID;

        pos = {centerX + radius * cos(angle), centerY + radius * sin(angle)};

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

        pos = {centerX + radius * cos(angle), centerY + radius * sin(angle)};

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

void FireBall::draw(Renderer& renderer, CIMG* img)
{
    img->draw(renderer, (int) (pos.x + CCore::getMap().getPos().x), (int) pos.y);
}

void FireBall::minionPhysics() {}

void FireBall::updateXPos() {}

void FireBall::collisionWithPlayer(bool)
{
    CCore::getMap().playerDeath(true, false);
}