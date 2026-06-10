#include "Mushroom.h"
#include "Core.h"

/* ******************************************** */

Mushroom::Mushroom(
    int xPos, int yPosToUse, bool powerUPToUse, int xToUse, int yToUse)
{
    xPos = (float) xPos;
    yPos = (float) yPosToUse - 2;

    blockID = powerUPToUse ? 2 : CCore::getMap().getLevelType() == 1 ? 25 : 3;
    moveSpeed = 2;
    minionSpawned = true;
    moveDirection = false;
    powerUP = powerUPToUse;
    collisionOnlyWithPlayer = true;

    minionState = 0;

    x = xToUse;
    y = yToUse;
}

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
            if (yPos > -5)
            {
                inSpawnY -= 2;
                yPos -= 2;
            }
            else
            {
                inSpawnY -= 1;
                yPos -= 1;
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

void Mushroom::Draw(SDL_Renderer& renderer, CIMG* img)
{
    if (minionState >= 0)
    {
        img->Draw(renderer,
                  (int) xPos + (int) CCore::getMap().getXPos(),
                  (int) yPos + 2,
                  false);
        if (inSpawnState)
        {
            CCore::getMap()
                .getBlock(CCore::getMap().getLevelType() == 0
                                  || CCore::getMap().getLevelType() == 4
                              ? 9
                              : 56)
                ->getSprite()
                ->getTexture()
                ->Draw(renderer,
                       (int) xPos + (int) CCore::getMap().getXPos(),
                       (int) yPos + (32 - inSpawnY)
                           - CCore::getMap().getMapBlock(x, y)->getYPos() + 2,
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
            CCore::getMap().getPlayer().setPowerLVL(
                CCore::getMap().getPlayer().getPowerLVL() + 1);
        }
        else
        {
            CCore::getMap().getPlayer().setNumOfLives(
                CCore::getMap().getPlayer().getNumOfLives() + 1);
            CCore::getMap().addPoints((int) xPos, (int) yPos, "1UP", 10, 14);
            CCFG::getMusic().PlayChunk(CCFG::getMusic().cONEUP);
        }
        minionState = -1;
    }
}

void Mushroom::setMinionState(int minionState) {}