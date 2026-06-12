#include "Fire.h"
#include "Core.h"

Fire::Fire(PointF posToUse, int toYPosToUse)
{
    pos = posToUse;
    toYPos = toYPosToUse;

    collisionOnlyWithPlayer = true;

    moveDirection = true;

    blockID = 22;
    hitBoxX = 48;
    hitBoxY = 10;

    minionSpawned = true;
}

void Fire::update()
{
    pos.x -= 2;

    if (pos.x + (float)hitBoxX < 0)
    {
        minionState = -1;
    }

    if ((float)toYPos > pos.y)
    {
        ++pos.y;
    }
    else if ((float)toYPos < pos.y)
    {
        --pos.y;
    }
}

void Fire::draw(Renderer& renderer, CIMG* img)
{
    img->draw(renderer, (int) (pos.x + CCore::getMap().getPos().x), (int) pos.y - 4);
}

void Fire::minionPhysics() {}

void Fire::collisionWithPlayer(bool)
{
    CCore::getMap().playerDeath(true, false);
}