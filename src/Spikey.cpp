#include "Spikey.h"
#include "Core.h"
#include "Grid.h"

Spikey::Spikey(PointF posToUse)
{
    pos = posToUse.translated(0, 6);

    hitBoxX = Grid::TileSize;
    hitBoxY = 26;

    blockID = 52;

    startJump(1);

    moveSpeed = 0;
}

void Spikey::update()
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

void Spikey::draw(Renderer& renderer, CIMG* img)
{
    if (minionState != -2)
    {
        img->draw(renderer, screenX(), (int) pos.y - 4, !moveDirection);
    }
    else
    {
        img->drawVert(renderer, screenX(), (int) pos.y + 2);
    }
}

void Spikey::landed()
{
    if (blockID == 52)
    {
        blockID = 51;
        moveDirection = pos.x + (float)(hitBoxX / 2) > CCore::getMap().getPlayerCenterX();
        moveSpeed = 1;
    }
}

void Spikey::collisionWithPlayer(bool TOP)
{
    standardPlayerCollision(TOP);
}

void Spikey::stomped()
{
    // ----- Spikes: a stomp is as deadly as any other contact
    sideHit();
}