#include "Flower.h"
#include "Core.h"
#include "Grid.h"

Flower::Flower(int nX, int yPosToUse, int xToUse, int yToUse)
{
    pos = {nX, yPosToUse};

    blockID = 6;
    moveSpeed = 2;
    minionSpawned = true;
    moveDirection = false;
    collisionOnlyWithPlayer = true;

    x = xToUse;
    y = yToUse;

    inSpawnY = Grid::TileSize;
}

void Flower::update()
{
    if (inSpawnState)
    {
        updateSpawnAnimation();
    }
}

bool Flower::updateMinion()
{
    return minionSpawned;
}

void Flower::draw(Renderer& renderer, CIMG* img)
{
    if (minionState >= 0)
    {
        img->draw(renderer, screenX(), (int) pos.y + 2, false);
        if (inSpawnState)
        {
            drawSpawnBlock(renderer, 0, 2);
        }
    }
}

void Flower::collisionWithPlayer(bool)
{
    if (!inSpawnState && minionState >= 0)
    {
        CCore::getMap().getPlayer().setPowerLVL(
            CCore::getMap().getPlayer().getPowerLVL() + 1);
        minionState = -1;
    }
}

void Flower::setMinionState(int) {}