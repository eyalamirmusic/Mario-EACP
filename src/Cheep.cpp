#include "Cheep.h"
#include "Core.h"
#include "stdlib.h"
#include "time.h"

/* ******************************************** */

Cheep::Cheep(
    int xPos, int yPos, int minionType, int moveSpeedToUse, bool moveDirectionToUse)
{
    srand((unsigned) time(NULL));

    xPos = (float) xPos;
    yPos = (float) yPos + rand() % 16;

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

        jumpDistance = 11 * 32.0f + rand() % 80;
        moveYDIR = true;
    }

    collisionOnlyWithPlayer = true;
}

/* ******************************************** */

void Cheep::Update()
{
    if (minionState == 0 || minionState == 1)
    {
        if (xPos + hitBoxX < 0)
        {
            minionState = -1;
        }
        else
        {
            xPos -= moveSpeed / 2.0f;
        }

        if (moveY)
        {
            if (moveYDIR)
            {
                if (jumpDistance > 0)
                {
                    if (yPos > CCFG::GAME_HEIGHT - 12 * 32 + 8)
                    {
                        yPos -= 0.25f;
                    }
                    --jumpDistance;
                }
                else
                {
                    jumpDistance = 80 * 4.0f + (rand() % 32) * 4;
                    moveYDIR = !moveYDIR;
                }
            }
            else
            {
                if (jumpDistance > 0)
                {
                    yPos += 0.25f;
                    --jumpDistance;
                }
                else
                {
                    jumpDistance = 80 * 4.0f + (rand() % 32) * 4;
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
        if (xPos + hitBoxX < 0)
        {
            minionState = -1;
        }
        else
        {
            xPos += moveDirection ? moveSpeed / 4.0f : -moveSpeed / 4.0f;
        }

        if (moveYDIR)
        {
            if (jumpDistance > 10 * 32)
            {
                yPos -= 8;
                jumpDistance -= 8;
            }
            else if (jumpDistance > 9 * 32)
            {
                yPos -= 7.5f;
                jumpDistance -= 7.5f;
            }
            else if (jumpDistance > 8 * 32)
            {
                yPos -= 7;
                jumpDistance -= 7;
            }
            else if (jumpDistance > 6 * 32)
            {
                yPos -= 6.5f;
                jumpDistance -= 6.5f;
            }
            else if (jumpDistance > 5 * 32)
            {
                yPos -= 5.5f;
                jumpDistance -= 5.5f;
            }
            else if (jumpDistance > 4 * 32)
            {
                yPos -= 4.5f;
                jumpDistance -= 4.5f;
            }
            else if (jumpDistance > 2 * 32)
            {
                yPos -= 3.5f;
                jumpDistance -= 3.5f;
            }
            else if (jumpDistance > 0)
            {
                yPos -= 2.5f;
                jumpDistance -= 2.5f;
            }
            else
            {
                moveYDIR = !moveYDIR;
                jumpDistance = 13 * 32;
            }
        }
        else
        {
            if (jumpDistance > 11 * 32)
            {
                yPos += 2.5f;
                jumpDistance -= 2.5f;
            }
            else if (jumpDistance > 9 * 32)
            {
                yPos += 3.5f;
                jumpDistance -= 3.5f;
            }
            else if (jumpDistance > 8 * 32)
            {
                yPos += 4.5f;
                jumpDistance -= 4.5f;
            }
            else if (jumpDistance > 7 * 32)
            {
                yPos += 5.5f;
                jumpDistance -= 5.5f;
            }
            else if (jumpDistance > 6 * 32)
            {
                yPos += 6.5f;
                jumpDistance -= 6.5f;
            }
            else if (jumpDistance > 4 * 32)
            {
                yPos += 7;
                jumpDistance -= 7;
            }
            else if (jumpDistance > 3 * 32)
            {
                yPos += 7.5f;
                jumpDistance -= 7.5f;
            }
            else
            {
                yPos += 8;
                jumpDistance -= 8;
            }

            if (yPos > CCFG::GAME_HEIGHT)
            {
                minionState = -1;
            }
        }
    }
}

void Cheep::Draw(SDL_Renderer& renderer, CIMG* img)
{
    if (minionState == -2)
    {
        img->DrawVert(
            renderer, (int) xPos + (int) CCore::getMap().getXPos(), (int) yPos + 2);
    }
    else
    {
        img->Draw(renderer,
                  (int) (xPos + CCore::getMap().getXPos()),
                  (int) yPos,
                  moveDirection);
    }
}

/* ******************************************** */

void Cheep::minionPhysics() {}

void Cheep::collisionWithPlayer(bool TOP)
{
    if (minionState > 1 && TOP)
    {
        setMinionState(-2);
        minionState = -2;
        moveYDIR = false;
        jumpDistance = CCFG::GAME_HEIGHT - yPos;
    }
    else
    {
        CCore::getMap().playerDeath(true, false);
    }
}