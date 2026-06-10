#include "Mushroom.h"
#include "Core.h"

/* ******************************************** */

Mushroom::Mushroom(
    int iXPos, int fYPosToUse, bool powerUPToUse, int iXToUse, int iYToUse)
{
    fXPos = (float) iXPos;
    fYPos = (float) fYPosToUse - 2;

    iBlockID = powerUPToUse ? 2 : CCore::getMap()->getLevelType() == 1 ? 25 : 3;
    moveSpeed = 2;
    inSpawnState = true;
    minionSpawned = true;
    inSpawnY = 30;
    moveDirection = false;
    powerUP = powerUPToUse;
    collisionOnlyWithPlayer = true;

    minionState = 0;

    iX = iXToUse;
    iY = iYToUse;
}

Mushroom::~Mushroom() {}

/* ******************************************** */

void Mushroom::Update()
{
    if (inSpawnState)
    {
        if (inSpawnY <= 0)
        {
            inSpawnState = false;
        }
        else
        {
            if (fYPos > -5)
            {
                inSpawnY -= 2;
                fYPos -= 2;
            }
            else
            {
                inSpawnY -= 1;
                fYPos -= 1;
            }
        }
    }
    else
    {
        updateXPos();
    }
}

bool Mushroom::updateMinion()
{
    if (!inSpawnState)
    {
        minionPhysics();
    }

    return minionSpawned;
}

void Mushroom::Draw(SDL_Renderer* rR, CIMG* iIMG)
{
    if (minionState >= 0)
    {
        iIMG->Draw(rR,
                   (int) fXPos + (int) CCore::getMap()->getXPos(),
                   (int) fYPos + 2,
                   false);
        if (inSpawnState)
        {
            CCore::getMap()
                ->getBlock(CCore::getMap()->getLevelType() == 0
                                   || CCore::getMap()->getLevelType() == 4
                               ? 9
                               : 56)
                ->getSprite()
                ->getTexture()
                ->Draw(rR,
                       (int) fXPos + (int) CCore::getMap()->getXPos(),
                       (int) fYPos + (32 - inSpawnY)
                           - CCore::getMap()->getMapBlock(iX, iY)->getYPos() + 2,
                       false);
        }
    }
}

/* ******************************************** */

void Mushroom::collisionWithPlayer(bool TOP)
{
    if (!inSpawnState && minionState == 0)
    {
        if (powerUP)
        {
            CCore::getMap()->getPlayer()->setPowerLVL(
                CCore::getMap()->getPlayer()->getPowerLVL() + 1);
        }
        else
        {
            CCore::getMap()->getPlayer()->setNumOfLives(
                CCore::getMap()->getPlayer()->getNumOfLives() + 1);
            CCore::getMap()->addPoints((int) fXPos, (int) fYPos, "1UP", 10, 14);
            CCFG::getMusic()->PlayChunk(CCFG::getMusic()->cONEUP);
        }
        minionState = -1;
    }
}

void Mushroom::setMinionState(int minionState) {}