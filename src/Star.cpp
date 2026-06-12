#include "Star.h"
#include "Core.h"

Star::Star(int nX, int nY, int xToUse, int yToUse)
{
    pos.x = (float) nX + 2;
    pos.y = (float) nY;

    collisionOnlyWithPlayer = true;

    moveDirection = false;
    moveSpeed = 3;

    minionSpawned = true;
    startJumpSpeed = 4;

    x = xToUse;
    y = yToUse;

    blockID = 24;

    hitBoxX = 28;
    hitBoxY = 32;
}

void Star::update()
{
    if (inSpawnState)
    {
        updateSpawnAnimation();
    }
    else
    {
        if (jumpState == 0)
        {
            startJump(1);
            jumpDistance = 32;
        }
        updateXPos();
    }
}

bool Star::updateMinion()
{
    if (!inSpawnState)
    {
        minionPhysics();
    }

    return minionSpawned;
}

void Star::minionPhysics()
{
    if (jumpState == 1)
    {
        if (minionState == 0)
        {
            updateYPos(-4 + (currentJumpDistance > 64 ? 2 : 0));
            currentJumpDistance += 2;

            if (jumpDistance <= currentJumpDistance)
            {
                jumpState = 2;
            }
        }
    }
    else
    {
        if (!CCore::getMap().checkCollisionBottom(
                (int) pos.x, (int) pos.y + 2, hitBoxX, hitBoxY, true))
        {
            Minion::physicsState2();
        }
        else
        {
            jumpState = 0;
        }
    }
}

void Star::draw(Renderer& renderer, CIMG* img)
{
    img->draw(renderer, screenX(), (int) pos.y + 2, false);
    if (inSpawnState)
    {
        drawSpawnBlock(renderer, -2, 0);
    }
}

void Star::collisionWithPlayer(bool)
{
    if (!inSpawnState)
    {
        CCore::getMap().getPlayer().setStarEffect(true);
        minionState = -1;
    }
}

void Star::setMinionState(int) {}