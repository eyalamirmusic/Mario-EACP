#include "UpFire.h"
#include "Core.h"
#include "stdlib.h"
#include "time.h"

UpFire::UpFire(int x, int yJumpToUse)
{
    pos.x = (float) x;
    pos.y = (float) Game::getGameState().gameHeight + 16;

    moveDirection = true;

    collisionOnlyWithPlayer = true;

    yJump = yJumpToUse + 16;
    jumpDistance = (float) yJumpToUse + 16;

    blockID = 32;

    srand((unsigned) time(NULL));
}

void UpFire::update()
{
    if (nextJumpFrameID <= 0)
    {
        if (moveDirection)
        {
            if (jumpDistance < 32)
            {
                pos.y -= 2;
                jumpDistance -= 2;
            }
            else if (jumpDistance < 2 * 32)
            {
                pos.y -= 4;
                jumpDistance -= 4;
            }
            else if (jumpDistance < 4 * 32)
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
            if (jumpDistance > yJump - 32)
            {
                pos.y += 2;
                jumpDistance -= 2;
            }
            else if (jumpDistance > yJump - 2 * 32)
            {
                pos.y += 4;
                jumpDistance -= 4;
            }
            else if (jumpDistance > yJump - 4 * 32)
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