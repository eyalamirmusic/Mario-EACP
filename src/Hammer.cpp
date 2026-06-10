#include "Hammer.h"
#include "Core.h"

/* ******************************************** */

Hammer::Hammer(int xPos, int yPos, bool moveDirectionToUse)
{
    xPos = (float) xPos + 4;
    yPos = (float) yPos + 4;

    blockID = CCore::getMap().getThemedBlockID(47, 48);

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

void Hammer::update()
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

void Hammer::draw(SDL_Renderer& renderer, CIMG* img)
{
    drawAliveOrDead(renderer, img, -4, -4, false);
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

void Hammer::collisionWithPlayer(bool)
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