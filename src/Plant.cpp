#include "Plant.h"
#include "GameTime.h"
#include "Core.h"
#include "Grid.h"

Plant::Plant(PointF posToUse, int blockIDToUse)
{
    pos = posToUse.translated(2, 6);

    hitBoxX = 28;
    hitBoxY = 38;

    blockID = blockIDToUse;

    time = GameTime::ticks();

    // -- true = TOP, false = BOT
    moveDirection = true;

    X = CCore::getMap().getBlockIDX((int) posToUse.x);
    Y = CCore::getMap().getBlockIDY((int) posToUse.y);
}

void Plant::update()
{
    lockPlant =
        CCore::getMap().getPlayer().getPos().x - CCore::getMap().getPos().x
            >= pos.x - 48
        && CCore::getMap().getPlayer().getPos().x - CCore::getMap().getPos().x
               <= pos.x + (float)hitBoxX + 48;

    if (wait)
    {
        if ((!lockPlant || !moveDirection)
            && time + (moveDirection ? 1000 : 985) <= GameTime::ticks())
        {
            wait = false;
        }
        else if (lockPlant && moveDirection)
        {
            time = GameTime::ticks();
        }
    }
    else if (moveDirection)
    {
        if (length > 0)
        {
            pos.y -= 1;
            length -= 1;
        }
        else
        {
            moveDirection = false;
            length = 50;
            wait = true;
            time = GameTime::ticks();
        }
    }
    else
    {
        if (length > 0)
        {
            pos.y += 1;
            length -= 1;
        }
        else if (!lockPlant)
        {
            moveDirection = true;
            length = 50;
            wait = true;
            time = GameTime::ticks();
        }
    }
}

void Plant::draw(Renderer& renderer, CIMG* img)
{
    img->draw(renderer,
              (int) (pos.x + CCore::getMap().getPos().x) - 2,
              (int) pos.y - 6,
              false);

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            CCore::getMap()
                .getBlock(CCore::getMap().getMapBlock(X + j, Y - i)->getBlockID())
                ->draw(renderer,
                       (int) ((float)(X + j) * Grid::TileSize + CCore::getMap().getPos().x),
                       Game::getGameState().gameHeight - Grid::TileSize * (Y - i) - Grid::HalfTile);
        }
    }
}

void Plant::minionPhysics() {}

void Plant::collisionWithPlayer(bool)
{
    if (CCore::getMap().getPlayer().getStarEffect())
    {
        minionState = -1;
        points(200);
    }
    else
    {
        CCore::getMap().playerDeath(true, false);
    }
}

void Plant::collisionEffect() {}

void Plant::lockMinion()
{
    if (moveDirection)
    {
        pos.y += (float)(50 - length);
    }
    else
    {
        pos.y += (float)length;
    }
    moveDirection = true;
    length = 50;
    lockPlant = true;
    wait = true;
    time = GameTime::ticks();
}

void Plant::setMinionState(int minionStateToUse)
{
    if (minionStateToUse < 0)
    {
        minionState = -1;
        points(200);
    }
    else
    {
        minionState = minionStateToUse;
    }
}
