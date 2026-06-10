#include "Bowser.h"
#include "Core.h"
#include "stdlib.h"
#include "time.h"

/* ******************************************** */

Bowser::Bowser(float xPosToUse, float yPosToUse, bool spawnHammerToUse)
{
    xPos = xPosToUse;
    yPos = yPosToUse;

    hitBoxX = hitBoxY = 64;

    blockID = 20;
    moveDirection = true;

    minionSpawned = true;

    minBlockID = (int) xPosToUse / 32 - 4;
    maxBlockID = (int) xPosToUse / 32 + 4;

    collisionOnlyWithPlayer = true;

    yFireStart = (int) yPosToUse - 32;

    srand((unsigned) time(NULL));

    numOfHammers = 3 + rand() % 6;
    spawnHammer = spawnHammerToUse;
}

/* ******************************************** */

void Bowser::Update()
{
    moveDirection = CCore::getMap().getPlayer().getXPos() - CCore::getMap().getXPos()
                    < xPos + hitBoxX;

    if (!CCore::getMap().getInEvent())
    {
        if (nextJumpFrameID < 1 && jumpState == 0)
        {
            startJump(2);
            nextJumpFrameID = 110 + rand() % 100;
        }
        else if (jumpState == 0)
        {
            --nextJumpFrameID;
        }

        if (moveDirection
            && CCore::getMap().getBlockIDX(
                   (int) (CCore::getMap().getPlayer().getXPos()
                          - CCore::getMap().getXPos()))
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
            if (CCore::getMap().getBlockIDX((int) xPos) <= minBlockID)
            {
                moveDir = false;
            }
            else
            {
                xPos -= (rand() % 4 == 0 ? 0.5f : 1);
            }
        }
        else
        {
            if (CCore::getMap().getBlockIDX((int) xPos) >= maxBlockID)
            {
                moveDir = true;
            }
            else
            {
                xPos += (rand() % 4 == 0 ? 0.5f : 1);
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
                    CCore::getMap().addHammer((int) (xPos + hitBoxX / 4),
                                              (int) (yPos - 18),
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

void Bowser::Draw(SDL_Renderer& renderer, CIMG* img)
{
    img->Draw(renderer,
              (int) (xPos + CCore::getMap().getXPos()),
              (int) yPos,
              !moveDirection);

    if (spawnHammer)
    {
        if (nextHammerFrameID <= 24 && moveDirection)
        {
            CCore::getMap().getMinionBlock(61)->getSprite()->getTexture()->Draw(
                renderer,
                (int) (xPos + CCore::getMap().getXPos() + 4),
                (int) (yPos - 20),
                moveDirection);
        }
    }
}

void Bowser::minionPhysics()
{
    if (jumpState == 1)
    {
        if (jumpDistance <= currentJumpDistance + 16)
        {
            yPos -= 1;
            currentJumpDistance += 1;
        }
        else
        {
            yPos -= 2;
            currentJumpDistance += 2;
        }

        if (jumpDistance <= currentJumpDistance)
        {
            jumpState = 2;
            currentJumpDistance = 0;
        }
    }
    else
    {
        if (!CCore::getMap().checkCollisionLB(
                (int) xPos + 2, (int) yPos + 2, hitBoxY, true)
            && !CCore::getMap().checkCollisionRB(
                (int) xPos - 2, (int) yPos + 2, hitBoxX, hitBoxY, true))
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
            jumpState = 0;
        }
    }
}

void Bowser::createFire()
{
    CCore::getMap().addFire(
        xPos - 40, yPos + 16, yFireStart + 16 * (rand() % 4 + 1) + 6);
    CCFG::getMusic().PlayChunk(CCFG::getMusic().cFIRE);
    ++fireID;

    if (fireID > 2)
    {
        nextFireFrameID += 88 + rand() % 110;
        fireID = 0;
    }
}

/* ******************************************** */

void Bowser::collisionWithPlayer(bool TOP)
{
    CCore::getMap().playerDeath(true, false);
}