#include "Cheep.h"
#include "Core.h"
#include "stdlib.h"
#include "time.h"
#include "Grid.h"

Cheep::Cheep(PointF posToUse,
             int minionType,
             int moveSpeedToUse,
             bool moveDirectionToUse)
{
    srand((unsigned) time(NULL));

    pos = posToUse.translated(0, (float)(rand() % 16));

    moveDirection = false;

    hitBoxX = 30;
    hitBoxY = 28;

    if (minionType == 1)
    {
        minionState = 1;
        moveSpeed = 2;
        blockID = 31;
    }
    else if (minionType == 0)
    {
        minionState = 0;
        moveSpeed = 1;
        blockID = 30;
    }
    else
    {
        minionState = minionType;
        moveSpeed = moveSpeedToUse;
        blockID = 31;

        moveDirection = moveDirectionToUse;

        hitBoxY = 20;

        jumpDistance = 11 * 32.0f + (float)(rand() % 80);
        moveYDIR = true;
    }

    collisionOnlyWithPlayer = true;
}

void Cheep::update()
{
    auto& state = Game::getGameState();
    if (minionState == 0 || minionState == 1)
    {
        if (pos.x + (float)hitBoxX < 0)
        {
            minionState = -1;
        }
        else
        {
            pos.x -= (float)moveSpeed / 2.0f;
        }

        if (moveY)
        {
            if (moveYDIR)
            {
                if (jumpDistance > 0)
                {
                    if (pos.y > (float)state.gameHeight - 12 * Grid::TileSize + 8)
                    {
                        pos.y -= 0.25f;
                    }
                    --jumpDistance;
                }
                else
                {
                    jumpDistance = 80 * 4.0f + (float)(rand() % Grid::TileSize) * 4;
                    moveYDIR = !moveYDIR;
                }
            }
            else
            {
                if (jumpDistance > 0)
                {
                    pos.y += 0.25f;
                    --jumpDistance;
                }
                else
                {
                    jumpDistance = 80 * 4.0f + (float)(rand() % Grid::TileSize) * 4;
                    moveYDIR = !moveYDIR;
                }
            }
        }
        else
        {
            moveY = rand() % 218 == 0;

            if (moveY)
            {
                jumpDistance = (float) (rand() % 96);
                moveYDIR = rand() % 2 == 0;
            }
        }
    }
    else
    { // -- CHEEP SPAWNED
        if (pos.x + (float)hitBoxX < 0)
        {
            minionState = -1;
        }
        else
        {
            pos.x += moveDirection ? (float)moveSpeed / 4.0f : (float)-moveSpeed / 4.0f;
        }

        if (moveYDIR)
        {
            if (jumpDistance > 10 * Grid::TileSize)
            {
                pos.y -= 8;
                jumpDistance -= 8;
            }
            else if (jumpDistance > 9 * Grid::TileSize)
            {
                pos.y -= 7.5f;
                jumpDistance -= 7.5f;
            }
            else if (jumpDistance > 8 * Grid::TileSize)
            {
                pos.y -= 7;
                jumpDistance -= 7;
            }
            else if (jumpDistance > 6 * Grid::TileSize)
            {
                pos.y -= 6.5f;
                jumpDistance -= 6.5f;
            }
            else if (jumpDistance > 5 * Grid::TileSize)
            {
                pos.y -= 5.5f;
                jumpDistance -= 5.5f;
            }
            else if (jumpDistance > 4 * Grid::TileSize)
            {
                pos.y -= 4.5f;
                jumpDistance -= 4.5f;
            }
            else if (jumpDistance > 2 * Grid::TileSize)
            {
                pos.y -= 3.5f;
                jumpDistance -= 3.5f;
            }
            else if (jumpDistance > 0)
            {
                pos.y -= 2.5f;
                jumpDistance -= 2.5f;
            }
            else
            {
                moveYDIR = !moveYDIR;
                jumpDistance = 13 * Grid::TileSize;
            }
        }
        else
        {
            if (jumpDistance > 11 * Grid::TileSize)
            {
                pos.y += 2.5f;
                jumpDistance -= 2.5f;
            }
            else if (jumpDistance > 9 * Grid::TileSize)
            {
                pos.y += 3.5f;
                jumpDistance -= 3.5f;
            }
            else if (jumpDistance > 8 * Grid::TileSize)
            {
                pos.y += 4.5f;
                jumpDistance -= 4.5f;
            }
            else if (jumpDistance > 7 * Grid::TileSize)
            {
                pos.y += 5.5f;
                jumpDistance -= 5.5f;
            }
            else if (jumpDistance > 6 * Grid::TileSize)
            {
                pos.y += 6.5f;
                jumpDistance -= 6.5f;
            }
            else if (jumpDistance > 4 * Grid::TileSize)
            {
                pos.y += 7;
                jumpDistance -= 7;
            }
            else if (jumpDistance > 3 * Grid::TileSize)
            {
                pos.y += 7.5f;
                jumpDistance -= 7.5f;
            }
            else
            {
                pos.y += 8;
                jumpDistance -= 8;
            }

            if (pos.y > (float)state.gameHeight)
            {
                minionState = -1;
            }
        }
    }
}

void Cheep::draw(Renderer& renderer, CIMG* img)
{
    if (minionState == -2)
    {
        img->drawVert(renderer, screenX(), (int) pos.y + 2);
    }
    else
    {
        img->draw(renderer,
                  (int) (pos.x + CCore::getMap().getPos().x),
                  (int) pos.y,
                  moveDirection);
    }
}

void Cheep::minionPhysics() {}

void Cheep::collisionWithPlayer(bool TOP)
{
    if (minionState > 1 && TOP)
    {
        setMinionState(-2);
        minionState = -2;
        moveYDIR = false;
        jumpDistance = (float)Game::getGameState().gameHeight - pos.y;
    }
    else
    {
        CCore::getMap().playerDeath(true, false);
    }
}