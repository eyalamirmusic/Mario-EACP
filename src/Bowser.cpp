#include "Bowser.h"
#include "Core.h"
#include "stdlib.h"
#include "time.h"
#include "Grid.h"

Bowser::Bowser(PointF posToUse, bool spawnHammerToUse)
{
    pos = posToUse;

    hitBoxX = hitBoxY = 64;

    blockID = 20;
    moveDirection = true;

    minionSpawned = true;

    minBlockID = (int) posToUse.x / Grid::TileSize - 4;
    maxBlockID = (int) posToUse.x / Grid::TileSize + 4;

    collisionOnlyWithPlayer = true;

    yFireStart = (int) posToUse.y - Grid::TileSize;

    srand((unsigned) time(NULL));

    numOfHammers = 3 + rand() % 6;
    spawnHammer = spawnHammerToUse;
}

void Bowser::update()
{
    moveDirection =
        CCore::getMap().getPlayer().getPos().x - CCore::getMap().getPos().x
        < pos.x + (float)hitBoxX;

    if (!CCore::getMap().getInEvent())
    {
        if (nextJumpFrameID < 1 && jumpState == JumpState::Grounded)
        {
            startJump(2);
            nextJumpFrameID = 110 + rand() % 100;
        }
        else if (jumpState == JumpState::Grounded)
        {
            --nextJumpFrameID;
        }

        if (moveDirection
            && CCore::getMap().getBlockIDX(
                   (int) (CCore::getMap().getPlayer().getPos().x
                          - CCore::getMap().getPos().x))
                   > CCore::getMap().getMapWidth() / 2)
        {
            if (nextFireFrameID < 1)
            {
                createFire();
                nextFireFrameID = 150 + rand() % 115;
            }
            else if (nextFireFrameID < 30)
            {
                --nextFireFrameID;
                blockID = 21;
            }
            else
            {
                --nextFireFrameID;
                blockID = 20;
            }
        }

        if (!moveDirection)
        {
            moveDir = false;
        }
        else if (rand() % 275 == 0)
        {
            moveDir = !moveDir;
        }

        if (moveDir)
        {
            if (CCore::getMap().getBlockIDX((int) pos.x) <= minBlockID)
            {
                moveDir = false;
            }
            else
            {
                pos.x -= (rand() % 4 == 0 ? 0.5f : 1);
            }
        }
        else
        {
            if (CCore::getMap().getBlockIDX((int) pos.x) >= maxBlockID)
            {
                moveDir = true;
            }
            else
            {
                pos.x += (rand() % 4 == 0 ? 0.5f : 1);
            }
        }

        if (spawnHammer && moveDirection)
        {
            if (nextHammerFrameID <= 0)
            {
                if (numOfHammers > 0)
                {
                    nextHammerFrameID = 8;
                    --numOfHammers;
                    CCore::getMap().addHammer(
                        {(int) (pos.x + (float)(hitBoxX / 4)), (int) (pos.y - 18)},
                        !moveDirection);
                }
                else
                {
                    nextHammerFrameID = 45 + rand() % 55;
                    numOfHammers = 2 + rand() % 9;
                }
            }
            else
            {
                --nextHammerFrameID;
            }
        }
    }
}

void Bowser::draw(Renderer& renderer, CIMG* img)
{
    img->draw(renderer,
              (int) (pos.x + CCore::getMap().getPos().x),
              (int) pos.y,
              !moveDirection);

    if (spawnHammer)
    {
        if (nextHammerFrameID <= 24 && moveDirection)
        {
            CCore::getMap().getMinionBlock(61)->getSprite()->getTexture()->draw(
                renderer,
                (int) (pos.x + CCore::getMap().getPos().x + 4),
                (int) (pos.y - 20),
                moveDirection);
        }
    }
}

void Bowser::minionPhysics()
{
    if (jumpState == JumpState::Rising)
    {
        if (jumpDistance <= currentJumpDistance + Grid::HalfTile)
        {
            pos.y -= 1;
            currentJumpDistance += 1;
        }
        else
        {
            pos.y -= 2;
            currentJumpDistance += 2;
        }

        if (jumpDistance <= currentJumpDistance)
        {
            jumpState = JumpState::Falling;
            currentJumpDistance = 0;
        }
    }
    else
    {
        if (!CCore::getMap().checkCollisionBottom(
                (int) pos.x, (int) pos.y + 2, hitBoxX, hitBoxY, true))
        {
            if (currentJumpDistance < 16)
            {
                currentJumpDistance += 1;
                updateYPos(1);
            }
            else
            {
                updateYPos(2);
            }
        }
        else
        {
            jumpState = JumpState::Grounded;
        }
    }
}

void Bowser::createFire()
{
    auto& music = Game::getMusic();
    CCore::getMap().addFire({pos.x - 40, pos.y + Grid::HalfTile},
                            yFireStart + Grid::HalfTile * (rand() % 4 + 1) + 6);
    music.playChunk(Music::eChunk::cFIRE);
    ++fireID;

    if (fireID > 2)
    {
        nextFireFrameID += 88 + rand() % 110;
        fireID = 0;
    }
}

void Bowser::collisionWithPlayer(bool)
{
    CCore::getMap().playerDeath(true, false);
}