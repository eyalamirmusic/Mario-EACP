#include "Plant.h"
#include "GameTime.h"
#include "Core.h"

Plant::Plant(int xPosToUse, int yPosToUse, int blockIDToUse)
{
    pos.x = (float) xPosToUse + 2;
    pos.y = (float) yPosToUse + 6;

    hitBoxX = 28;
    hitBoxY = 38;

    blockID = blockIDToUse;

    time = GameTime::ticks();

    // -- true = TOP, false = BOT
    moveDirection = true;

    X = CCore::getMap().getBlockIDX((int) xPosToUse);
    Y = CCore::getMap().getBlockIDY((int) yPosToUse);
}

void Plant::update()
{
    lockPlant = CCore::getMap().getPlayer().getXPos() - CCore::getMap().getXPos()
                    >= pos.x - 48
                && CCore::getMap().getPlayer().getXPos() - CCore::getMap().getXPos()
                       <= pos.x + hitBoxX + 48;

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
              (int) (pos.x + CCore::getMap().getXPos()) - 2,
              (int) pos.y - 6,
              false);

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            CCore::getMap()
                .getBlock(CCore::getMap().getMapBlock(X + j, Y - i)->getBlockID())
                ->draw(renderer,
                       (int) ((X + j) * 32 + CCore::getMap().getXPos()),
                       Game::getGameState().gameHeight - 32 * (Y - i) - 16);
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
        pos.y += 50 - length;
    }
    else
    {
        pos.y += length;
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
