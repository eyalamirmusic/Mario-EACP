#include "Beetle.h"
#include "Core.h"

Beetle::Beetle(int x, int y, bool moveDirectionToUse)
{
    pos.x = (float) x;
    pos.y = (float) y;

    minionState = 0;
    blockID = CCore::getMap().getThemedBlockID(53, 55, 57);
    moveDirection = moveDirectionToUse;
    moveSpeed = 1;
}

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

void Beetle::draw(Renderer& renderer, CIMG* img)
{
    drawAliveOrDead(renderer, img, 0, 0, !moveDirection);
}

void Beetle::collisionWithPlayer(bool TOP)
{
    standardPlayerCollision(TOP);
}

void Beetle::stomped()
{
    if (minionState == 0)
    {
        minionState = 1;
        ++blockID;
        rewardStomp(100, true);
        moveSpeed = 0;
        killOtherUnits = true;
    }
    else
    {
        stompShell();
    }
}

void Beetle::sideHit()
{
    if (minionState == 1)
    {
        sideHitShell();
    }
    else
    {
        Minion::sideHit();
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