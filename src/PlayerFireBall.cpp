#include "PlayerFireBall.h"
#include "Core.h"

PlayerFireBall::PlayerFireBall(int x, int y, bool moveDirectionToUse)
{
    pos.x = (float) x;
    pos.y = (float) y;

    moveDirection = moveDirectionToUse;

    killOtherUnits = true;

    minionSpawned = true;

    moveSpeed = 14;

    blockID = 62;

    jumpState = 2;

    hitBoxX = 16;
    hitBoxY = 16;
}

void PlayerFireBall::update()
{
    if (destroy)
    {
        if (destroyFrameID > 10)
        {
            blockID = 63;
        }
        else if (destroyFrameID > 5)
        {
            blockID = 64;
        }
        else if (destroyFrameID > 0)
        {
            blockID = 65;
        }
        else
        {
            minionState = -1;
        }
        --destroyFrameID;
    }
    else
    {
        if (jumpState == 0)
        {
            jumpState = 1;
            currentJumpSpeed = startJumpSpeed;
            jumpDistance = 34.0f;
            currentJumpDistance = 0;
        }
        else if (jumpState == 1)
        {
            updateYPos(-1);
            currentJumpDistance += 1;

            if (jumpDistance <= currentJumpDistance)
            {
                jumpState = 2;
            }
        }
        else
        {
            if (!CCore::getMap().checkCollisionBottom(
                    (int) pos.x, (int) pos.y + 2, hitBoxX, hitBoxY, true)
                && !onAnotherMinion)
            {
                updateYPos(1);

                jumpState = 2;

                if (pos.y >= Game::getGameState().gameHeight)
                {
                    minionState = -1;
                }
            }
            else
            {
                jumpState = 0;
                onAnotherMinion = false;
            }
        }

        updateXPos();
    }
}

void PlayerFireBall::draw(Renderer& renderer, CIMG* img)
{
    if (!destroy)
    {
        img->draw(renderer, screenX(), (int) pos.y, !moveDirection);
    }
    else
    {
        img->draw(renderer,
                  screenX() - (moveDirection ? 16 : 0),
                  (int) pos.y - 8,
                  !moveDirection);
    }
}

void PlayerFireBall::hitWall()
{
    auto& music = Game::getMusic();
    destroy = true;
    collisionOnlyWithPlayer = true;
    music.playChunk(music.cBLOCKHIT);
}

void PlayerFireBall::minionPhysics()
{
    if (!destroy)
    {
        Minion::minionPhysics();
    }
}

void PlayerFireBall::collisionWithPlayer(bool) {}

void PlayerFireBall::collisionWithAnotherUnit()
{
    destroy = true;
    collisionOnlyWithPlayer = true;
}

void PlayerFireBall::collisionEffect() {}

void PlayerFireBall::setMinionState(int) {}