#include "Lakito.h"
#include "Core.h"
#include "stdlib.h"
#include "time.h"

Lakito::Lakito(int x, int y, int maxXPosToUse)
{
    xPos = (float) x + 16;
    yPos = (float) y;

    maxXPos = maxXPosToUse;

    blockID = 50;

    collisionOnlyWithPlayer = true;
    hitBoxX = 32;
    hitBoxY = 26;

    moveDirection = true;

    minionSpawned = true;

    srand((unsigned) time(NULL));
}

void Lakito::update()
{
    if (minionState == -2)
    {
        Minion::minionDeathAnimation();
    }
    else
    {
        if (xPos > maxXPos)
        {
            end = true;
        }

        if (end)
        {
            xPos -= 1;

            if (xPos < -hitBoxX)
            {
                minionState = -1;
            }

            return;
        }

        if (xPos < -CCore::getMap().getXPos() - 64)
        {
            xPos = -CCore::getMap().getXPos() - 32;
        }

        if (xPos <= CCore::getMap().getPlayerCenterX()
                        + 32 * CCore::getMap().getPlayer().getMoveSpeed()
            && CCore::getMap().getPlayer().getMove()
            && CCore::getMap().getPlayer().getMoveDirection())
        {
            moveSpeed =
                CCore::getMap().getPlayer().getMoveSpeed()
                + (xPos < CCore::getMap().getPlayerCenterX()
                              + 32 * CCore::getMap().getPlayer().getMoveSpeed());
            xPos += moveSpeed;
            followPlayer = true;
            moveDirection = true;
        }
        else
        {
            if (followPlayer)
            {
                if (moveSpeed > 0)
                {
                    xPos += moveSpeed;
                    --moveSpeed;
                }
                else
                {
                    followPlayer = false;
                }
            }
            else
            {
                if (!moveDirection)
                {
                    xPos -= 1;

                    if (xPos < CCore::getMap().getPlayerCenterX() - 128)
                    {
                        moveDirection = true;
                    }
                }
                else
                {
                    xPos += 1;
                    if (xPos > CCore::getMap().getPlayerCenterX() + 128)
                    {
                        moveDirection = false;
                    }
                }
            }
        }

        if (nextSpikeyFrameID < rand() % 85)
        {
            blockID = 49;
        }

        if (nextSpikeyFrameID <= 0)
        {
            CCore::getMap().addSpikey((int) xPos, (int) (yPos - 32));
            nextSpikeyFrameID = 135 + rand() % 175;
            blockID = 50;
        }
        else
        {
            --nextSpikeyFrameID;
        }
    }
}

void Lakito::draw(Renderer& renderer, CIMG* img)
{
    if (minionState != -2)
    {
        img->draw(renderer, screenX(), (int) yPos - 16, !moveDirection);
    }
    else
    {
        img->drawVert(renderer, screenX(), (int) yPos - 16);
    }
}

void Lakito::minionPhysics() {}

void Lakito::collisionWithPlayer(bool TOP)
{
    standardPlayerCollision(TOP);
}

void Lakito::stomped()
{
    setMinionState(-2);
}

void Lakito::sideHit()
{
    if (!end)
    {
        Minion::sideHit();
    }
}