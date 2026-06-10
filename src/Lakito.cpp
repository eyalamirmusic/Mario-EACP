#include "Lakito.h"
#include "Core.h"
#include "stdlib.h"
#include "time.h"

/* ******************************************** */

Lakito::Lakito(int iXPos, int iYPos, int iMaxXPosToUse)
{
    fXPos = (float) iXPos + 16;
    fYPos = (float) iYPos;

    iMaxXPos = iMaxXPosToUse;
    followPlayer = false;
    end = false;

    iBlockID = 50;

    collisionOnlyWithPlayer = true;
    iHitBoxX = 32;
    iHitBoxY = 26;

    moveDirection = true;

    nextSpikeyFrameID = 128;

    minionSpawned = true;

    srand((unsigned) time(NULL));
}

Lakito::~Lakito() {}

/* ******************************************** */

void Lakito::Update()
{
    if (minionState == -2)
    {
        Minion::minionDeathAnimation();
    }
    else
    {
        if (fXPos > iMaxXPos)
        {
            end = true;
        }

        if (end)
        {
            fXPos -= 1;

            if (fXPos < -iHitBoxX)
            {
                minionState = -1;
            }

            return;
        }

        if (fXPos < -CCore::getMap()->getXPos() - 64)
        {
            fXPos = -CCore::getMap()->getXPos() - 32;
        }

        if (fXPos <= CCore::getMap()->getPlayer()->getXPos()
                         - CCore::getMap()->getXPos()
                         + CCore::getMap()->getPlayer()->getHitBoxX() / 2
                         + 32 * CCore::getMap()->getPlayer()->getMoveSpeed()
            && CCore::getMap()->getPlayer()->getMove()
            && CCore::getMap()->getPlayer()->getMoveDirection())
        {
            moveSpeed =
                CCore::getMap()->getPlayer()->getMoveSpeed()
                + (fXPos < CCore::getMap()->getPlayer()->getXPos()
                               - CCore::getMap()->getXPos()
                               + CCore::getMap()->getPlayer()->getHitBoxX() / 2
                               + 32 * CCore::getMap()->getPlayer()->getMoveSpeed());
            fXPos += moveSpeed;
            followPlayer = true;
            moveDirection = true;
        }
        else
        {
            if (followPlayer)
            {
                if (moveSpeed > 0)
                {
                    fXPos += moveSpeed;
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
                    fXPos -= 1;

                    if (fXPos < CCore::getMap()->getPlayer()->getXPos()
                                    - CCore::getMap()->getXPos()
                                    + CCore::getMap()->getPlayer()->getHitBoxX() / 2
                                    - 128)
                    {
                        moveDirection = true;
                    }
                }
                else
                {
                    fXPos += 1;
                    if (fXPos > CCore::getMap()->getPlayer()->getXPos()
                                    - CCore::getMap()->getXPos()
                                    + CCore::getMap()->getPlayer()->getHitBoxX() / 2
                                    + 128)
                    {
                        moveDirection = false;
                    }
                }
            }
        }

        if (nextSpikeyFrameID < rand() % 85)
        {
            iBlockID = 49;
        }

        if (nextSpikeyFrameID <= 0)
        {
            CCore::getMap()->addSpikey((int) fXPos, (int) (fYPos - 32));
            nextSpikeyFrameID = 135 + rand() % 175;
            iBlockID = 50;
        }
        else
        {
            --nextSpikeyFrameID;
        }
    }
}

void Lakito::Draw(SDL_Renderer* rR, CIMG* iIMG)
{
    if (minionState != -2)
    {
        iIMG->Draw(rR,
                   (int) fXPos + (int) CCore::getMap()->getXPos(),
                   (int) fYPos - 16,
                   !moveDirection);
    }
    else
    {
        iIMG->DrawVert(
            rR, (int) fXPos + (int) CCore::getMap()->getXPos(), (int) fYPos - 16);
    }
}

void Lakito::minionPhysics() {}

/* ******************************************** */

void Lakito::collisionWithPlayer(bool TOP)
{
    if (CCore::getMap()->getPlayer()->getStarEffect() || TOP)
    {
        setMinionState(-2);
    }
    else if (!end)
    {
        CCore::getMap()->playerDeath(true, false);
    }
}