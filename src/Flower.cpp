#include "Flower.h"
#include "Core.h"

/* ******************************************** */

Flower::Flower(int xPos, int yPosToUse, int xToUse, int yToUse)
{
    xPos = (float) xPos;
    yPos = (float) yPosToUse;

    blockID = 6;
    moveSpeed = 2;
    minionSpawned = true;
    moveDirection = false;
    collisionOnlyWithPlayer = true;

    x = xToUse;
    y = yToUse;
}

/* ******************************************** */

void Flower::Update()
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
}

bool Flower::updateMinion()
{
    return minionSpawned;
}

void Flower::Draw(SDL_Renderer& renderer, CIMG* img)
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

void Flower::collisionWithPlayer(bool TOP)
{
    if (!inSpawnState && minionState >= 0)
    {
        CCore::getMap().getPlayer().setPowerLVL(
            CCore::getMap().getPlayer().getPowerLVL() + 1);
        minionState = -1;
    }
}

void Flower::setMinionState(int minionState) {}