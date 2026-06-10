#include "UpFire.h"
#include "Core.h"
#include "stdlib.h"
#include "time.h"

/* ******************************************** */

UpFire::UpFire(int xPos, int yJumpToUse)
{
    xPos = (float) xPos;
    yPos = (float) CCFG::GAME_HEIGHT + 16;

    moveDirection = true;

    collisionOnlyWithPlayer = true;

    yJump = yJumpToUse + 16;
    jumpDistance = (float) yJumpToUse + 16;

    blockID = 32;

    srand((unsigned) time(NULL));
}

/* ******************************************** */

void UpFire::Update()
{
    if (nextJumpFrameID <= 0)
    {
        if (moveDirection)
        {
            if (jumpDistance < 32)
            {
                yPos -= 2;
                jumpDistance -= 2;
            }
            else if (jumpDistance < 2 * 32)
            {
                yPos -= 4;
                jumpDistance -= 4;
            }
            else if (jumpDistance < 4 * 32)
            {
                yPos -= 5;
                jumpDistance -= 5;
            }
            else
            {
                yPos -= 6;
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
            if (jumpDistance > yJump - 32)
            {
                yPos += 2;
                jumpDistance -= 2;
            }
            else if (jumpDistance > yJump - 2 * 32)
            {
                yPos += 4;
                jumpDistance -= 4;
            }
            else if (jumpDistance > yJump - 4 * 32)
            {
                yPos += 5;
                jumpDistance -= 5;
            }
            else
            {
                yPos += 6;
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

void UpFire::Draw(SDL_Renderer& renderer, CIMG* img)
{
    if (moveDirection)
    {
        img->Draw(renderer,
                  (int) xPos + (int) CCore::getMap().getXPos(),
                  (int) yPos,
                  false);
    }
    else
    {
        img->DrawVert(
            renderer, (int) xPos + (int) CCore::getMap().getXPos(), (int) yPos);
    }
}

void UpFire::minionPhysics() {}

/* ******************************************** */

void UpFire::collisionWithPlayer(bool TOP)
{
    CCore::getMap().playerDeath(true, false);
}