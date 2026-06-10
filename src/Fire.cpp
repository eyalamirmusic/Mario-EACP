#include "Fire.h"
#include "Core.h"

/* ******************************************** */

Fire::Fire(float xPosToUse, float yPosToUse, int toYPosToUse)
{
    xPos = xPosToUse;
    yPos = yPosToUse;
    toYPos = toYPosToUse;

    collisionOnlyWithPlayer = true;

    moveDirection = true;

    blockID = 22;
    hitBoxX = 48;
    hitBoxY = 10;

    minionSpawned = true;
}

/* ******************************************** */

void Fire::Update()
{
    xPos -= 2;

    if (xPos + hitBoxX < 0)
    {
        minionState = -1;
    }

    if (toYPos > yPos)
    {
        ++yPos;
    }
    else if (toYPos < yPos)
    {
        --yPos;
    }
}

void Fire::Draw(SDL_Renderer& renderer, CIMG* img)
{
    img->Draw(renderer, (int) (xPos + CCore::getMap().getXPos()), (int) yPos - 4);
}

void Fire::minionPhysics() {}

/* ******************************************** */

void Fire::collisionWithPlayer(bool TOP)
{
    CCore::getMap().playerDeath(true, false);
}