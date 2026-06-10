#include "Squid.h"
#include "Core.h"
#include "stdlib.h"
#include "time.h"

/* ******************************************** */

Squid::Squid(int iXPos, int iYPos)
{
    fXPos = (float) iXPos;
    fYPos = (float) iYPos;

    iHitBoxX = 32;
    iBlockID = 29;

    minionState = 0;

    moveDirection = false;
    moveSpeed = 2;

    moveXDistance = 96;
    moveYDistance = 32;

    collisionOnlyWithPlayer = true;

    srand((unsigned) time(NULL));
}

Squid::~Squid() {}

/* ******************************************** */

void Squid::Update()
{
    if (CCore::getMap()->getUnderWater())
    {
        if (moveXDistance <= 0)
        {
            if (moveYDistance > 0)
            {
                fYPos += 1;
                moveYDistance -= 1;
                if (moveYDistance == 0)
                {
                    changeBlockID();
                }
            }
            else
            {
                if (fYPos + 52 > CCore::getMap()->getPlayer()->getYPos())
                {
                    moveDirection =
                        CCore::getMap()->getPlayer()->getXPos()
                            - CCore::getMap()->getXPos()
                            + CCore::getMap()->getPlayer()->getHitBoxX() / 2
                        > fXPos;
                    moveXDistance = 96 + rand() % 32;
                    changeBlockID();
                }
                else
                {
                    fYPos += 1;
                }
            }
        }
        else
        {
            if (moveXDistance == 64)
                changeBlockID();
            fXPos += moveDirection ? 2 : -2;

            if (fYPos > CCFG::GAME_HEIGHT - 12 * 32 - 4)
            {
                fYPos -= 2;
            }
            moveXDistance -= 2;
            if (moveXDistance <= 0)
            {
                changeBlockID();
                moveYDistance = 32;
            }
        }
    }
}

void Squid::Draw(SDL_Renderer* rR, CIMG* iIMG)
{
    iIMG->Draw(rR, (int) (fXPos + CCore::getMap()->getXPos()), (int) fYPos);
}

void Squid::minionPhysics() {}

/* ******************************************** */

void Squid::collisionWithPlayer(bool TOP)
{
    CCore::getMap()->playerDeath(true, false);
}

void Squid::changeBlockID()
{
    switch (iBlockID)
    {
        case 28:
            iBlockID = 29;
            iHitBoxY = 28;
            break;
        default:
            iBlockID = 28;
            iHitBoxY = 28;
            break;
    }
}