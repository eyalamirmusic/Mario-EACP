#include "Spikey.h"
#include "Core.h"

/* ******************************************** */

Spikey::Spikey(int xPos, int yPos)
{
    xPos = (float) xPos;
    yPos = (float) yPos + 6;

    hitBoxX = 32;
    hitBoxY = 26;

    blockID = 52;

    startJump(1);

    moveSpeed = 0;
}

/* ******************************************** */

void Spikey::Update()
{
    if (minionState == 0)
    {
        updateXPos();
    }
    else if (minionState == -2)
    {
        Minion::minionDeathAnimation();
    }
}

void Spikey::Draw(SDL_Renderer& renderer, CIMG* img)
{
    if (minionState != -2)
    {
        img->Draw(renderer,
                  (int) xPos + (int) CCore::getMap().getXPos(),
                  (int) yPos - 4,
                  !moveDirection);
    }
    else
    {
        img->DrawVert(
            renderer, (int) xPos + (int) CCore::getMap().getXPos(), (int) yPos + 2);
    }
}

void Spikey::minionPhysics()
{
    if (jumpState == 1)
    {
        physicsState1();
    }
    else
    {
        if (!CCore::getMap().checkCollisionLB(
                (int) xPos + 2, (int) yPos + 2, hitBoxY, true)
            && !CCore::getMap().checkCollisionRB(
                (int) xPos - 2, (int) yPos + 2, hitBoxX, hitBoxY, true)
            && !onAnotherMinion)
        {
            physicsState2();
        }
        else
        {
            jumpState = 0;
            onAnotherMinion = false;

            if (blockID == 52)
            {
                blockID = 51;
                moveDirection = xPos + hitBoxX / 2
                                > CCore::getMap().getPlayer().getXPos()
                                      - CCore::getMap().getXPos()
                                      + CCore::getMap().getPlayer().getHitBoxX() / 2;
                moveSpeed = 1;
            }
        }
    }
}

/* ******************************************** */

void Spikey::collisionWithPlayer(bool TOP)
{
    if (CCore::getMap().getPlayer().getStarEffect())
    {
        setMinionState(-2);
    }
    else
    {
        CCore::getMap().playerDeath(true, false);
    }
}