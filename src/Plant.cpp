#include "Plant.h"
#include "Core.h"

/* ******************************************** */

Plant::Plant(int fXPosToUse, int fYPosToUse, int iBlockIDToUse)
{
    fXPos = (float) fXPosToUse + 2;
    fYPos = (float) fYPosToUse + 6;

    iHitBoxX = 28;
    iHitBoxY = 38;

    iBlockID = iBlockIDToUse;

    bWait = true;
    iTime = SDL_GetTicks();

    lockPlant = false;

    // -- true = TOP, false = BOT
    moveDirection = true;

    iLength = 50;

    X = CCore::getMap()->getBlockIDX((int) fXPosToUse);
    Y = CCore::getMap()->getBlockIDY((int) fYPosToUse);
}

Plant::~Plant() {}

/* ******************************************** */

void Plant::Update()
{
    lockPlant =
        CCore::getMap()->getPlayer()->getXPos() - CCore::getMap()->getXPos()
            >= fXPos - 48
        && CCore::getMap()->getPlayer()->getXPos() - CCore::getMap()->getXPos()
               <= fXPos + iHitBoxX + 48;

    if (bWait)
    {
        if ((!lockPlant || !moveDirection)
            && iTime + (moveDirection ? 1000 : 985) <= SDL_GetTicks())
        {
            bWait = false;
        }
        else if (lockPlant && moveDirection)
        {
            iTime = SDL_GetTicks();
        }
    }
    else if (moveDirection)
    {
        if (iLength > 0)
        {
            fYPos -= 1;
            iLength -= 1;
        }
        else
        {
            moveDirection = false;
            iLength = 50;
            bWait = true;
            iTime = SDL_GetTicks();
        }
    }
    else
    {
        if (iLength > 0)
        {
            fYPos += 1;
            iLength -= 1;
        }
        else if (!lockPlant)
        {
            moveDirection = true;
            iLength = 50;
            bWait = true;
            iTime = SDL_GetTicks();
        }
    }
}

void Plant::Draw(SDL_Renderer* rR, CIMG* iIMG)
{
    iIMG->Draw(
        rR, (int) (fXPos + CCore::getMap()->getXPos()) - 2, (int) fYPos - 6, false);

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            CCore::getMap()
                ->getBlock(CCore::getMap()->getMapBlock(X + j, Y - i)->getBlockID())
                ->Draw(rR,
                       (int) ((X + j) * 32 + CCore::getMap()->getXPos()),
                       CCFG::GAME_HEIGHT - 32 * (Y - i) - 16);
        }
    }
}

void Plant::minionPhysics() {}

/* ******************************************** */

void Plant::collisionWithPlayer(bool onTOP)
{
    if (CCore::getMap()->getPlayer()->getStarEffect())
    {
        minionState = -1;
        points(200);
    }
    else
    {
        CCore::getMap()->playerDeath(true, false);
    }
}

void Plant::collisionEffect() {}

void Plant::lockMinion()
{
    if (moveDirection)
    {
        fYPos += 50 - iLength;
    }
    else
    {
        fYPos += iLength;
    }
    moveDirection = true;
    iLength = 50;
    lockPlant = true;
    bWait = true;
    iTime = SDL_GetTicks();
}

void Plant::setMinionState(int minionStateToUse)
{
    if (minionStateToUse < 0)
    {
        minionState = -1;
        points(200);
    }
    else
    {
        minionState = minionStateToUse;
    }
}

/* ******************************************** */