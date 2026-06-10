#include "Beetle.h"
#include "Core.h"

/* ******************************************** */

Beetle::Beetle(int xPos, int yPos, bool moveDirectionToUse)
{
    xPos = (float) xPos;
    yPos = (float) yPos;

    minionState = 0;
    blockID =
        CCore::getMap().getLevelType() == 0 || CCore::getMap().getLevelType() == 4
            ? 53
        : CCore::getMap().getLevelType() == 1 ? 55
                                              : 57;
    moveDirection = moveDirectionToUse;
    moveSpeed = 1;
}

/* ******************************************** */

void Beetle::update()
{
    if (minionState == -2)
    {
        Minion::minionDeathAnimation();
    }
    else
    {
        updateXPos();
    }
}

void Beetle::draw(SDL_Renderer& renderer, CIMG* img)
{
    if (minionState != -2)
    {
        img->draw(renderer,
                  (int) xPos + (int) CCore::getMap().getXPos(),
                  (int) yPos,
                  !moveDirection);
    }
    else
    {
        img->drawVert(
            renderer, (int) xPos + (int) CCore::getMap().getXPos(), (int) yPos);
    }
}

/* ******************************************** */

void Beetle::collisionWithPlayer(bool TOP)
{
    if (CCore::getMap().getPlayer().getStarEffect())
    {
        setMinionState(-2);
    }
    else if (TOP)
    {
        if (minionState == 0)
        {
            minionState = 1;

            ++blockID;
            CCore::getMap().getPlayer().resetJump();
            CCore::getMap().getPlayer().startJump(1);
            CCore::getMap().getPlayer().setYPos(
                (float) CCore::getMap().getPlayer().getYPos() - 4);
            points(100);
            CCFG::getMusic().playChunk(CCFG::getMusic().cSTOMP);
            moveSpeed = 0;
            killOtherUnits = true;
        }
        else
        {
            if (moveSpeed > 0)
            {
                moveSpeed = 0;
            }
            else
            {
                if ((xPos + hitBoxX) / 2
                    < (CCore::getMap().getPlayer().getXPos()
                       - CCore::getMap().getXPos()
                       + CCore::getMap().getPlayer().getHitBoxX())
                          / 2)
                {
                    moveDirection = true;
                }
                else
                {
                    moveDirection = false;
                }

                moveSpeed = 6;
            }

            CCore::getMap().getPlayer().setYPos(
                (float) CCore::getMap().getPlayer().getYPos() - 4);
            CCore::getMap().getPlayer().resetJump();
            CCore::getMap().getPlayer().startJump(1);
            points(100);
            CCFG::getMusic().playChunk(CCFG::getMusic().cSTOMP);
        }
    }
    else
    {
        if (minionState == 1)
        {
            if (moveSpeed == 0)
            {
                //moveDirection = !CCore::getMap().getPlayer().getMoveDirection();
                moveDirection =
                    (xPos + hitBoxX / 2
                     < CCore::getMap().getPlayer().getXPos()
                           - CCore::getMap().getXPos()
                           + CCore::getMap().getPlayer().getHitBoxX() / 2);
                if (moveDirection)
                    xPos -= CCore::getMap().getPlayer().getMoveSpeed() + 1;
                else
                    xPos += CCore::getMap().getPlayer().getMoveSpeed() + 1;
                moveSpeed = 6;
                CCFG::getMusic().playChunk(CCFG::getMusic().cSTOMP);
            }
            else
            {
                CCore::getMap().playerDeath(true, false);
            }
        }
        else
        {
            CCore::getMap().playerDeath(true, false);
        }
    }
}

void Beetle::collisionEffect()
{
    if (minionState == 0)
        moveDirection = !moveDirection;
}

void Beetle::setMinionState(int minionState)
{
    if (minionState != -2 || CCore::getMap().getPlayer().getStarEffect())
    {
        Minion::setMinionState(minionState);
    }
    else
    {
        moveDirection = !moveDirection;
    }
}