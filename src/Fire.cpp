#include "Fire.h"
#include "Core.h"

/* ******************************************** */

Fire::Fire(float fXPosToUse, float fYPosToUse, int toYPosToUse)
{
    fXPos = fXPosToUse;
    fYPos = fYPosToUse;
    toYPos = toYPosToUse;

    collisionOnlyWithPlayer = true;

    moveDirection = true;

    iBlockID = 22;
    iHitBoxX = 48;
    iHitBoxY = 10;

    minionSpawned = true;
}

Fire::~Fire() {}

/* ******************************************** */

void Fire::Update()
{
    fXPos -= 2;

    if (fXPos + iHitBoxX < 0)
    {
        minionState = -1;
    }

    if (toYPos > fYPos)
    {
        ++fYPos;
    }
    else if (toYPos < fYPos)
    {
        --fYPos;
    }
}

void Fire::Draw(SDL_Renderer* rR, CIMG* iIMG)
{
    iIMG->Draw(rR, (int) (fXPos + CCore::getMap()->getXPos()), (int) fYPos - 4);
}

void Fire::minionPhysics() {}

/* ******************************************** */

void Fire::collisionWithPlayer(bool TOP)
{
    CCore::getMap()->playerDeath(true, false);
}