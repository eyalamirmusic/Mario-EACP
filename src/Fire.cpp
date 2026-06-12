#include "Fire.h"
#include "Core.h"

Fire::Fire(float xPosToUse, float yPosToUse, int toYPosToUse)
{
    pos.x = xPosToUse;
    pos.y = yPosToUse;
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

    if (pos.x + hitBoxX < 0)
    {
        minionState = -1;
    }

    if (toYPos > pos.y)
    {
        ++pos.y;
    }
    else if (toYPos < pos.y)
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