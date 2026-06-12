#include "Hammer.h"
#include "Core.h"
#include "JumpPhysics.h"

Hammer::Hammer(int x, int y, bool moveDirectionToUse)
{
    xPos = (float) x + 4;
    yPos = (float) y + 4;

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

void Hammer::draw(Renderer& renderer, CIMG* img)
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
        // ----- Hammers fall through blocks, so no collision-checked move
        yPos += JumpPhysics::fallStep(currentFallingSpeed, startJumpSpeed, 1.06f);

        if (yPos >= Game::getGameState().gameHeight)
        {
            minionState = -1;
        }
    }
}

void Hammer::collisionWithPlayer(bool TOP)
{
    standardPlayerCollision(TOP);
}

void Hammer::stomped()
{
    // ----- Hammers hurt from every side
    sideHit();
}