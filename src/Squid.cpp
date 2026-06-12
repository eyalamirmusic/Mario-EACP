#include "Squid.h"
#include "Core.h"
#include "stdlib.h"
#include "time.h"
#include "Grid.h"

Squid::Squid(PointF posToUse)
{
    pos = posToUse;

    hitBoxX = Grid::TileSize;
    blockID = 29;

    minionState = 0;

    moveDirection = false;
    moveSpeed = 2;

    collisionOnlyWithPlayer = true;

    srand((unsigned) time(NULL));
}

void Squid::update()
{
    if (CCore::getMap().getUnderWater())
    {
        if (moveXDistance <= 0)
        {
            if (moveYDistance > 0)
            {
                pos.y += 1;
                moveYDistance -= 1;
                if (moveYDistance == 0)
                {
                    changeBlockID();
                }
            }
            else
            {
                if (pos.y + 52 > CCore::getMap().getPlayer().getPos().y)
                {
                    moveDirection = CCore::getMap().getPlayerCenterX() > pos.x;
                    moveXDistance = 96 + rand() % Grid::TileSize;
                    changeBlockID();
                }
                else
                {
                    pos.y += 1;
                }
            }
        }
        else
        {
            if (moveXDistance == 64)
                changeBlockID();
            pos.x += moveDirection ? 2 : -2;

            if (pos.y > (float)Game::getGameState().gameHeight - 12 * Grid::TileSize - 4)
            {
                pos.y -= 2;
            }
            moveXDistance -= 2;
            if (moveXDistance <= 0)
            {
                changeBlockID();
                moveYDistance = Grid::TileSize;
            }
        }
    }
}

void Squid::draw(Renderer& renderer, CIMG* img)
{
    img->draw(renderer, (int) (pos.x + CCore::getMap().getPos().x), (int) pos.y);
}

void Squid::minionPhysics() {}

void Squid::collisionWithPlayer(bool)
{
    CCore::getMap().playerDeath(true, false);
}

void Squid::changeBlockID()
{
    switch (blockID)
    {
        case 28:
            blockID = 29;
            hitBoxY = 28;
            break;
        default:
            blockID = 28;
            hitBoxY = 28;
            break;
    }
}