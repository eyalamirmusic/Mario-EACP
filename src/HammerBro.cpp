#include "HammerBro.h"
#include "Core.h"
#include "stdlib.h"
#include "time.h"

/* ******************************************** */

HammerBro::HammerBro(int xPos, int yPos)
{
    xPos = (float) xPos;
    yPos = (float) yPos + 18;

    moveDirection = true;
    moveSpeed = 1;
    minionState = 0;

    hitBoxX = 32;
    hitBoxY = 48;

    blockID =
        CCore::getMap().getLevelType() == 0 || CCore::getMap().getLevelType() == 4
            ? 43
            : 45;

    srand((unsigned) time(NULL));

    nextJumpFrameID = rand() % 175 + 125;
    currentJumpDistance = 0;
    jumpDistance = 0;
}

/* ******************************************** */

void HammerBro::update()
{
    if (minionState != -2)
    {
        moveDirection =
            !(CCore::getMap().getPlayer().getXPos() - CCore::getMap().getXPos()
                  + CCore::getMap().getPlayer().getHitBoxX() / 2
              > xPos + hitBoxX / 2);

        if (moveDistance > 0)
        {
            moveDistance -= 0.5f;

            if (jumpState == 1)
            {
                xPos += moveDIR ? -0.5f : 0.5f;
            }
            if (moveDIR)
            {
                if (!CCore::getMap().checkCollisionLB(
                        (int) xPos - moveSpeed, (int) yPos - 2, hitBoxY, true)
                    && !CCore::getMap().checkCollisionLT(
                        (int) xPos - moveSpeed, (int) yPos + 2, true))
                {
                    xPos += -0.5f;
                }
            }
            else
            {
                if (!CCore::getMap().checkCollisionRB((int) xPos + moveSpeed,
                                                      (int) yPos - 2,
                                                      hitBoxX,
                                                      hitBoxY,
                                                      true)
                    && !CCore::getMap().checkCollisionRT(
                        (int) xPos + moveSpeed, (int) yPos + 2, hitBoxX, true))
                {
                    xPos += 0.5f;
                }
            }
        }
        else
        {
            moveDistance = 1 * 32 + 16;
            moveDIR = !moveDIR;
        }

        if (currentJumpDistance > 0)
        {
            if (newY)
            {
                yPos -= 4;
                currentJumpDistance -= 4;
            }
            else
            {
                if (jumpDistance > 0)
                {
                    yPos -= 4;
                    jumpDistance -= 4;
                }
                else
                {
                    yPos += 4;
                    currentJumpDistance -= 4;
                }
            }
        }
        else if (nextJumpFrameID < 0)
        {
            currentJumpDistance = 4 * 32 + 16;
            jumpDistance = 16;
            nextJumpFrameID = rand() % 295 + 215;
            jumpState = 1;
            if (yPos + hitBoxY < CCFG::GAME_HEIGHT - 16 - 4 * 32)
            {
                newY = rand() % 3 == 0;
            }
            else
            {
                newY = true;
            }
        }
        else
        {
            --nextJumpFrameID;
            jumpState = 2;
        }

        if (nextHammerFrameID < 15)
        {
            blockID = CCore::getMap().getLevelType() == 0
                              || CCore::getMap().getLevelType() == 4
                          ? 44
                          : 46;
        }
        else
        {
            blockID = CCore::getMap().getLevelType() == 0
                              || CCore::getMap().getLevelType() == 4
                          ? 43
                          : 45;
        }

        if (nextHammerFrameID < 0)
        {
            nextHammerFrameID = rand() % 95 + 95;
            CCore::getMap().addHammer(
                (int) (xPos + hitBoxX / 2), (int) (yPos - 18), !moveDirection);
            if (hammerID < 2 - rand() % 2)
            {
                ++hammerID;
                nextHammerFrameID /= 4;
            }
            else
            {
                hammerID = 0;
            }
        }
        else
        {
            --nextHammerFrameID;
        }
    }
    else
    {
        Minion::minionDeathAnimation();
    }
}

void HammerBro::draw(SDL_Renderer& renderer, CIMG* img)
{
    if (minionState != -2)
    {
        img->draw(renderer,
                  (int) xPos + (int) CCore::getMap().getXPos(),
                  (int) yPos - 18,
                  moveDirection);
    }
    else
    {
        img->drawVert(
            renderer, (int) xPos + (int) CCore::getMap().getXPos(), (int) yPos - 18);
    }
}

void HammerBro::minionPhysics()
{
    if (jumpState == 1)
    {
    }
    else
    {
        if (!CCore::getMap().checkCollisionLB(
                (int) xPos + 2, (int) yPos + 2, hitBoxY, true)
            && !CCore::getMap().checkCollisionRB(
                (int) xPos - 2, (int) yPos + 2, hitBoxX, hitBoxY, true))
        {
            Minion::physicsState2();
        }
        else
        {
            jumpState = 0;
        }
    }
}

/* ******************************************** */

void HammerBro::collisionWithPlayer(bool TOP)
{
    if (CCore::getMap().getPlayer().getStarEffect() || TOP)
    {
        setMinionState(-2);
    }
    else
    {
        CCore::getMap().playerDeath(true, false);
    }
}

void HammerBro::collisionEffect() {}