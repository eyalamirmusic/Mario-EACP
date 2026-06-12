#include "Lakito.h"
#include "Core.h"
#include "stdlib.h"
#include "time.h"

Lakito::Lakito(int x, int y, int maxXPosToUse)
{
    pos.x = (float) x + 16;
    pos.y = (float) y;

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
        if (pos.x > maxXPos)
        {
            end = true;
        }

        if (end)
        {
            pos.x -= 1;

            if (pos.x < -hitBoxX)
            {
                minionState = -1;
            }

            return;
        }

        if (pos.x < -CCore::getMap().getPos().x - 64)
        {
            pos.x = -CCore::getMap().getPos().x - 32;
        }

        if (pos.x <= CCore::getMap().getPlayerCenterX()
                         + 32 * CCore::getMap().getPlayer().getMoveSpeed()
            && CCore::getMap().getPlayer().getMove()
            && CCore::getMap().getPlayer().getMoveDirection())
        {
            moveSpeed =
                CCore::getMap().getPlayer().getMoveSpeed()
                + (pos.x < CCore::getMap().getPlayerCenterX()
                               + 32 * CCore::getMap().getPlayer().getMoveSpeed());
            pos.x += moveSpeed;
            followPlayer = true;
            moveDirection = true;
        }
        else
        {
            if (followPlayer)
            {
                if (moveSpeed > 0)
                {
                    pos.x += moveSpeed;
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
                    pos.x -= 1;

                    if (pos.x < CCore::getMap().getPlayerCenterX() - 128)
                    {
                        moveDirection = true;
                    }
                }
                else
                {
                    pos.x += 1;
                    if (pos.x > CCore::getMap().getPlayerCenterX() + 128)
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
            CCore::getMap().addSpikey((int) pos.x, (int) (pos.y - 32));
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
        img->draw(renderer, screenX(), (int) pos.y - 16, !moveDirection);
    }
    else
    {
        img->drawVert(renderer, screenX(), (int) pos.y - 16);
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