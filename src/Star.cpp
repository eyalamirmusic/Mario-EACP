#include "Star.h"
#include "Core.h"

/* ******************************************** */

Star::Star(int xPos, int yPos, int xToUse, int yToUse)
{
    xPos = (float) xPos + 2;
    yPos = (float) yPos;

    collisionOnlyWithPlayer = true;

    moveDirection = false;
    moveSpeed = 3;

    minionSpawned = true;
    startJumpSpeed = 4;

    x = xToUse;
    y = yToUse;

    blockID = 24;

    hitBoxX = 28;
    hitBoxY = 32;
}

/* ******************************************** */

void Star::Update()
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
        if (jumpState == 0)
        {
            startJump(1);
            jumpDistance = 32;
        }
        updateXPos();
    }
}

bool Star::updateMinion()
{
    if (!inSpawnState)
    {
        minionPhysics();
    }

    return minionSpawned;
}

void Star::minionPhysics()
{
    if (jumpState == 1)
    {
        if (minionState == 0)
        {
            updateYPos(-4 + (currentJumpDistance > 64 ? 2 : 0));
            currentJumpDistance += 2;

            if (jumpDistance <= currentJumpDistance)
            {
                jumpState = 2;
            }
        }
    }
    else
    {
        if (!CCore::getMap().checkCollisionLB(
                (int) xPos + 2, (int) yPos + 2, hitBoxY, true)
            && !CCore::getMap().checkCollisionRB(
                (int) xPos - 2, (int) yPos + 2, hitBoxX, hitBoxY, true))
        {
            Minion::physicsState2();
        }
        else
        {
            jumpState = 0;
        }
    }
}

void Star::Draw(SDL_Renderer& renderer, CIMG* img)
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
                   (int) xPos + (int) CCore::getMap().getXPos() - 2,
                   (int) yPos + (32 - inSpawnY)
                       - CCore::getMap().getMapBlock(x, y)->getYPos(),
                   false);
    }
}

/* ******************************************** */

void Star::collisionWithPlayer(bool TOP)
{
    if (!inSpawnState)
    {
        CCore::getMap().getPlayer().setStarEffect(true);
        minionState = -1;
    }
}

void Star::setMinionState(int minionState) {}