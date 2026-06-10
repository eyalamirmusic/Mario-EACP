#include "Hammer.h"
#include "Core.h"

/* ******************************************** */

Hammer::Hammer(int xPos, int yPos, bool moveDirectionToUse)
{
    xPos = (float) xPos + 4;
    yPos = (float) yPos + 4;

    blockID =
        CCore::getMap().getLevelType() == 0 || CCore::getMap().getLevelType() == 4
            ? 47
            : 48;

    hitBoxX = 24;
    hitBoxY = 24;

    moveDirection = moveDirectionToUse;
    jumpState = 1;
    jumpDistance = 48;
    currentJumpDistance = 0;
    moveSpeed = 0;
    minionState = 0;

    collisionOnlyWithPlayer = true;

    minionSpawned = true;
}

/* ******************************************** */

void Hammer::Update()
{
    if (minionState != -2)
    {
        ++moveSpeed;
        if (moveSpeed > 35)
        {
            xPos += moveDirection ? 3 : -3;
        }
        else if (moveSpeed > 15)
        {
            xPos += moveDirection ? 2.5f : -2.5f;
        }
        else
        {
            xPos += moveDirection ? 2 : -2;
        }
    }
    else
    {
        Minion::minionDeathAnimation();
    }
}

void Hammer::Draw(SDL_Renderer& renderer, CIMG* img)
{
    if (minionState != -2)
    {
        img->Draw(renderer,
                  (int) xPos + (int) CCore::getMap().getXPos() - 4,
                  (int) yPos - 4,
                  false);
    }
    else
    {
        img->DrawVert(renderer,
                      (int) xPos + (int) CCore::getMap().getXPos() - 4,
                      (int) yPos - 4);
    }
}

void Hammer::minionPhysics()
{
    if (jumpState == 1)
    {
        Minion::physicsState1();
    }
    else
    {
        currentFallingSpeed *= 1.06f;

        if (currentFallingSpeed > startJumpSpeed)
        {
            currentFallingSpeed = startJumpSpeed;
        }

        yPos += currentFallingSpeed;

        if (yPos >= CCFG::GAME_HEIGHT)
        {
            minionState = -1;
        }
    }
}

/* ******************************************** */

void Hammer::collisionWithPlayer(bool TOP)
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