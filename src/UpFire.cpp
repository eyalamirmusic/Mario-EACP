#include "UpFire.h"
#include "Core.h"
#include "stdlib.h"
#include "time.h"
#include "Grid.h"

UpFire::UpFire(int x, int yJumpToUse)
{
    pos = {x, Game::getGameState().gameHeight + Grid::HalfTile};

    moveDirection = true;

    collisionOnlyWithPlayer = true;

    yJump = yJumpToUse + Grid::HalfTile;
    jumpDistance = (float) yJumpToUse + Grid::HalfTile;

    blockID = Grid::TileSize;

    srand((unsigned) time(NULL));
}

void UpFire::update()
{
    if (nextJumpFrameID <= 0)
    {
        if (moveDirection)
        {
            if (jumpDistance < Grid::TileSize)
            {
                pos.y -= 2;
                jumpDistance -= 2;
            }
            else if (jumpDistance < 2 * Grid::TileSize)
            {
                pos.y -= 4;
                jumpDistance -= 4;
            }
            else if (jumpDistance < 4 * Grid::TileSize)
            {
                pos.y -= 5;
                jumpDistance -= 5;
            }
            else
            {
                pos.y -= 6;
                jumpDistance -= 6;
            }

            if (jumpDistance <= 0)
            {
                moveDirection = !moveDirection;
                jumpDistance = (float) yJump;
            }
        }
        else
        {
            if (jumpDistance > (float)yJump - Grid::TileSize)
            {
                pos.y += 2;
                jumpDistance -= 2;
            }
            else if (jumpDistance > (float)yJump - 2 * Grid::TileSize)
            {
                pos.y += 4;
                jumpDistance -= 4;
            }
            else if (jumpDistance > (float)yJump - 4 * Grid::TileSize)
            {
                pos.y += 5;
                jumpDistance -= 5;
            }
            else
            {
                pos.y += 6;
                jumpDistance -= 6;
            }

            if (jumpDistance <= 0)
            {
                moveDirection = !moveDirection;
                jumpDistance = (float) yJump;
                nextJumpFrameID = 25 + rand() % 355;
            }
        }
    }
    else
    {
        --nextJumpFrameID;
    }
}

void UpFire::draw(Renderer& renderer, CIMG* img)
{
    if (moveDirection)
    {
        img->draw(renderer, screenX(), (int) pos.y, false);
    }
    else
    {
        img->drawVert(renderer, screenX(), (int) pos.y);
    }
}

void UpFire::minionPhysics() {}

void UpFire::collisionWithPlayer(bool)
{
    CCore::getMap().playerDeath(true, false);
}