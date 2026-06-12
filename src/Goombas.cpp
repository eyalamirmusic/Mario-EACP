#include "Goombas.h"
#include "GameTime.h"
#include "Core.h"

Goombas::Goombas(int x, int y, int blockIDToUse, bool moveDirectionToUse)
{
    pos.x = (float) x;
    pos.y = (float) y;
    blockID = blockIDToUse;
    moveDirection = moveDirectionToUse;
    moveSpeed = 1;
}

void Goombas::update()
{
    if (minionState == 0)
    {
        updateXPos();
    }
    else if (minionState == -2)
    {
        Minion::minionDeathAnimation();
    }
    else if (GameTime::ticks() - 500 >= (unsigned) deadTime)
    {
        minionState = -1;
    }
}

void Goombas::draw(Renderer& renderer, CIMG* img)
{
    drawAliveOrDead(renderer, img, 0, 2, false);
}

void Goombas::collisionWithPlayer(bool TOP)
{
    standardPlayerCollision(TOP);
}

void Goombas::stomped()
{
    if (minionState == 0)
    {
        minionState = 1;
        blockID = CCore::getMap().getThemedBlockID(1, 9, 11);
        deadTime = GameTime::ticks();
        rewardStomp(100, false);
    }
}

void Goombas::setMinionState(int minionStateToUse)
{
    minionState = minionStateToUse;

    if (minionState == 1)
    {
        deadTime = GameTime::ticks();
    }

    Minion::setMinionState(minionStateToUse);
}