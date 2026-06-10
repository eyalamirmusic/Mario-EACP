#include "Squid.h"
#include "Core.h"
#include "stdlib.h"
#include "time.h"

/* ******************************************** */

Squid::Squid(int xPos, int yPos)
{
    xPos = (float) xPos;
    yPos = (float) yPos;

    hitBoxX = 32;
    blockID = 29;

    minionState = 0;

    moveDirection = false;
    moveSpeed = 2;

    collisionOnlyWithPlayer = true;

    srand((unsigned) time(NULL));
}

/* ******************************************** */

void Squid::Update()
{
    if (CCore::getMap().getUnderWater())
    {
        if (moveXDistance <= 0)
        {
            if (moveYDistance > 0)
            {
                yPos += 1;
                moveYDistance -= 1;
                if (moveYDistance == 0)
                {
                    changeBlockID();
                }
            }
            else
            {
                if (yPos + 52 > CCore::getMap().getPlayer().getYPos())
                {
                    moveDirection =
                        CCore::getMap().getPlayer().getXPos()
                            - CCore::getMap().getXPos()
                            + CCore::getMap().getPlayer().getHitBoxX() / 2
                        > xPos;
                    moveXDistance = 96 + rand() % 32;
                    changeBlockID();
                }
                else
                {
                    yPos += 1;
                }
            }
        }
        else
        {
            if (moveXDistance == 64)
                changeBlockID();
            xPos += moveDirection ? 2 : -2;

            if (yPos > CCFG::GAME_HEIGHT - 12 * 32 - 4)
            {
                yPos -= 2;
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

void Squid::Draw(SDL_Renderer& renderer, CIMG* img)
{
    img->Draw(renderer, (int) (xPos + CCore::getMap().getXPos()), (int) yPos);
}

void Squid::minionPhysics() {}

/* ******************************************** */

void Squid::collisionWithPlayer(bool TOP)
{
    CCore::getMap().playerDeath(true, false);
}

void Squid::changeBlockID()
{
    switch (blockID)
    {
        case 28:
            blockID = 29;
            hitBoxY = 28;
            break;
        default:
            blockID = 28;
            hitBoxY = 28;
            break;
    }
}